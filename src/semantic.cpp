#include "semantic.hpp"
#include <algorithm>
#include <utility>

namespace aether {
namespace {
std::string annotation(const std::string& value) {
    const auto p=value.find(':');
    return p==std::string::npos?std::string{}:value.substr(p+1);
}
std::string function_result(const std::string& value) {
    const auto p=value.find("->");
    return p==std::string::npos?"void":value.substr(p+2);
}
}
void SemanticAnalyzer::error(const Node& n,const std::string& m) {
    errors_.push_back(std::to_string(n.location.line)+":"+std::to_string(n.location.column)+": "+m);
}
void SemanticAnalyzer::push_scope(){scopes_.emplace_back();}
void SemanticAnalyzer::pop_scope(){if(!scopes_.empty())scopes_.pop_back();}
bool SemanticAnalyzer::define(const std::string& name,Symbol symbol,const Node& n) {
    if(scopes_.empty())push_scope();
    auto& scope=scopes_.back();
    if(scope.contains(name)){error(n,"duplicate declaration of '"+name+"' in this scope");return false;}
    scope.emplace(name,std::move(symbol));return true;
}
const SemanticAnalyzer::Symbol* SemanticAnalyzer::lookup(const std::string& name) const {
    for(auto it=scopes_.rbegin();it!=scopes_.rend();++it){auto found=it->find(name);if(found!=it->end())return &found->second;}
    return nullptr;
}
void SemanticAnalyzer::predeclare_functions(const Node& module) {
    for(const auto& child:module.children)if(child->kind==NodeKind::Function){
        FunctionInfo info;info.result=function_result(child->value);
        for(const auto& p:child->children)if(p->kind==NodeKind::Parameter)info.parameters.push_back(annotation(p->value));
        if(functions_.contains(child->value.substr(0,child->value.find("->"))))error(*child,"duplicate function declaration");
        else functions_.emplace(child->value.substr(0,child->value.find("->")),std::move(info));
    }
}
std::string SemanticAnalyzer::expression_type(const Node& n) {
    switch(n.kind){
    case NodeKind::Integer:return "i64";
    case NodeKind::Float:return "f64";
    case NodeKind::String:return "string";
    case NodeKind::Boolean:return "bool";
    case NodeKind::Identifier:{
        if(const auto* s=lookup(n.value))return s->type;
        error(n,"unknown name '"+n.value+"'");return "<error>";
    }
    case NodeKind::UnaryExpr:{
        const auto t=expression_type(*n.children[0]);
        if(n.value=="not"){if(t!="bool"&&t!="<error>")error(n,"'not' requires bool, got "+t);return "bool";}
        if(t!="i64"&&t!="f64"&&t!="<error>")error(n,"unary '-' requires a numeric value, got "+t);
        return t;
    }
    case NodeKind::BinaryExpr:{
        const auto a=expression_type(*n.children[0]);const auto b=expression_type(*n.children[1]);
        if(a=="<error>"||b=="<error>")return "<error>";
        if(n.value=="and"||n.value=="or"){
            if(a!="bool"||b!="bool")error(n,"boolean operator requires bool operands");
            return "bool";
        }
        if(n.value=="=="||n.value=="!="||n.value=="<"||n.value=="<="||n.value==">"||n.value==">="){
            if(a!=b)error(n,"comparison operands have different types: "+a+" and "+b);
            return "bool";
        }
        if(a!=b||(a!="i64"&&a!="f64")){error(n,"arithmetic operands must have the same numeric type");return "<error>";}
        return a;
    }
    case NodeKind::CallExpr:{
        if(n.children.empty())return "<error>";
        const auto& callee=*n.children[0];
        if(callee.kind!=NodeKind::Identifier){error(n,"only named functions can be called in this language version");return "<error>";}
        const std::string name=callee.value;
        if(name=="print"){
            for(std::size_t i=1;i<n.children.size();++i)(void)expression_type(*n.children[i]);
            return "void";
        }
        auto f=functions_.find(name);
        if(f==functions_.end()){error(n,"unknown function '"+name+"'");return "<error>";}
        const auto count=n.children.size()-1;
        if(count!=f->second.parameters.size())error(n,"function '"+name+"' expects "+std::to_string(f->second.parameters.size())+" arguments, got "+std::to_string(count));
        for(std::size_t i=0;i<count;++i){
            auto actual=expression_type(*n.children[i+1]);
            if(i<f->second.parameters.size()&&actual!=f->second.parameters[i]&&actual!="<error>")
                error(*n.children[i+1],"argument type mismatch: expected "+f->second.parameters[i]+", got "+actual);
        }
        return f->second.result;
    }
    default:error(n,"node is not a valid expression");return "<error>";
    }
}
void SemanticAnalyzer::statement(const Node& n) {
    switch(n.kind){
    case NodeKind::Module:case NodeKind::Block:
        push_scope();for(const auto& c:n.children)statement(*c);pop_scope();break;
    case NodeKind::LetDecl:case NodeKind::VarDecl:{
        auto inferred=expression_type(*n.children[0]);auto declared=annotation(n.value);
        if(!declared.empty()&&declared!=inferred&&inferred!="<error>")error(n,"initializer type mismatch: declared "+declared+", inferred "+inferred);
        define(n.value.substr(0,n.value.find(':')),{declared.empty()?inferred:declared,n.kind==NodeKind::VarDecl},n);break;
    }
    case NodeKind::AssignStmt:{
        const auto* symbol=lookup(n.value);
        const auto actual=expression_type(*n.children[0]);
        if(symbol==nullptr) error(n,"cannot assign to unknown name: "+n.value);
        else {
            if(!symbol->mutable_binding) error(n,"cannot assign to immutable binding: "+n.value);
            if(actual!="<error>"&&actual!=symbol->type) error(n,"assignment type mismatch: expected "+symbol->type+", got "+actual);
        }
        break;
    }
    case NodeKind::Function:{
        const auto name=n.value.substr(0,n.value.find("->"));
        auto old=current_return_;current_return_=function_result(n.value);const bool was_inside_function=inside_function_;inside_function_=true;push_scope();
        for(const auto& c:n.children)if(c->kind==NodeKind::Parameter)define(c->value.substr(0,c->value.find(':')),{annotation(c->value),false},*c);
        for(const auto& c:n.children)if(c->kind==NodeKind::Block)statement(*c);
        pop_scope();current_return_=old;inside_function_=was_inside_function;(void)name;break;
    }
    case NodeKind::ReturnStmt:{
        if(!inside_function_){error(n,"return is only valid inside a function");break;}
        const auto actual=n.children.empty()?"void":expression_type(*n.children[0]);
        if(actual!=current_return_&&actual!="<error>")error(n,"return type mismatch: expected "+current_return_+", got "+actual);
        break;
    }
    case NodeKind::IfStmt:case NodeKind::WhileStmt:{
        auto condition=expression_type(*n.children[0]);if(condition!="bool"&&condition!="<error>")error(*n.children[0],"condition must have type bool");
        for(std::size_t i=1;i<n.children.size();++i)statement(*n.children[i]);break;
    }
    case NodeKind::ExprStmt:(void)expression_type(*n.children[0]);break;
    default:error(n,"unsupported statement node");break;
    }
}
SemanticResult SemanticAnalyzer::analyze(const Node& module){
    scopes_.clear();functions_.clear();errors_.clear();current_return_="void";inside_function_=false;
    push_scope();
    define("print",{"<builtin>",false},module);
    predeclare_functions(module);
    for(const auto& child:module.children)statement(*child);
    pop_scope();
    return {std::move(errors_)};
}
}
