#include "semantic.hpp"
#include <algorithm>
#include <utility>
#include <unordered_set>

namespace aether {
namespace {
std::string annotation(const std::string& value) { const auto p=value.find(':');return p==std::string::npos?std::string{}:value.substr(p+1); }
std::string function_result(const std::string& value) { const auto p=value.find("->");return p==std::string::npos?"void":value.substr(p+2); }
std::string function_name(const std::string& value) { return value.substr(0,value.find("->")); }
std::string trim_type(std::string value);
std::string generic_parameter_name(const std::string& value) {
    return value.substr(0,value.find(':'));
}
std::vector<std::string> generic_parameter_traits(const std::string& value) {
    std::vector<std::string> result;
    const auto colon=value.find(':');
    if(colon==std::string::npos)return result;
    std::size_t start=colon+1;
    while(start<value.size()){
        const auto separator=value.find('+',start);
        result.push_back(trim_type(value.substr(start,separator==std::string::npos?std::string::npos:separator-start)));
        if(separator==std::string::npos)break;
        start=separator+1;
    }
    return result;
}
std::string trim_type(std::string value) {
    const auto first=value.find_first_not_of(" \\t\\r\\n");
    if(first==std::string::npos)return {};
    const auto last=value.find_last_not_of(" \\t\\r\\n");
    return value.substr(first,last-first+1);
}
std::vector<std::string> generic_arguments(const std::string& type) {
    std::vector<std::string> result;const auto open=type.find('<');if(open==std::string::npos||type.empty()||type.back()!='>')return result;
    std::size_t start=open+1;int depth=0;
    for(std::size_t i=start;i<type.size()-1;++i){if(type[i]=='<')++depth;else if(type[i]=='>')--depth;else if(type[i]==','&&depth==0){result.push_back(trim_type(type.substr(start,i-start)));start=i+1;}}
    result.push_back(trim_type(type.substr(start,type.size()-1-start)));return result;
}
std::string generic_constructor(const std::string& type) { const auto p=type.find('<');return p==std::string::npos?std::string{}:type.substr(0,p); }
std::string substitute(const std::string& type,const std::unordered_map<std::string,std::string>& values) {
    if(const auto it=values.find(type);it!=values.end())return it->second;
    const auto ctor=generic_constructor(type);if(ctor.empty())return type;
    const auto args=generic_arguments(type);std::string out=ctor+"<";
    for(std::size_t i=0;i<args.size();++i){if(i)out+=", ";out+=substitute(args[i],values);}return out+">";
}
bool unify(const std::string& pattern,const std::string& actual,const std::vector<std::string>& generic,
           std::unordered_map<std::string,std::string>& inferred) {
    if(std::find(generic.begin(),generic.end(),pattern)!=generic.end()){
        const auto it=inferred.find(pattern);if(it==inferred.end()){inferred.emplace(pattern,actual);return true;}return it->second==actual;
    }
    const auto pc=generic_constructor(pattern);const auto ac=generic_constructor(actual);
    if(!pc.empty()||!ac.empty()){
        if(pc!=ac)return false;const auto pa=generic_arguments(pattern);const auto aa=generic_arguments(actual);if(pa.size()!=aa.size())return false;
        for(std::size_t i=0;i<pa.size();++i)if(!unify(pa[i],aa[i],generic,inferred))return false;return true;
    }
    return pattern==actual;
}
}
void SemanticAnalyzer::error(const Node& n,const std::string& m){errors_.push_back(std::to_string(n.location.line)+":"+std::to_string(n.location.column)+": "+m);}
void SemanticAnalyzer::push_scope(){scopes_.emplace_back();}
void SemanticAnalyzer::pop_scope(){if(!scopes_.empty())scopes_.pop_back();}
bool SemanticAnalyzer::define(const std::string& name,Symbol symbol,const Node& n){if(scopes_.empty())push_scope();auto& scope=scopes_.back();if(scope.contains(name)){error(n,"duplicate declaration of '"+name+"' in this scope");return false;}scope.emplace(name,std::move(symbol));return true;}
const SemanticAnalyzer::Symbol* SemanticAnalyzer::lookup(const std::string& name) const {for(auto it=scopes_.rbegin();it!=scopes_.rend();++it){auto found=it->find(name);if(found!=it->end())return &found->second;}return nullptr;}
void SemanticAnalyzer::validate_type(const std::string& type,const std::vector<std::string>& generic_parameters,const Node& node){
    for(const auto& parameter:generic_parameters)if(generic_parameter_name(parameter)==type)return;
    const auto constructor=generic_constructor(type);
    if(constructor.empty()){
        if(type=="i64"||type=="f64"||type=="bool"||type=="string"||type=="void")return;
        const auto found=type_constructors_.find(type);
        if(found!=type_constructors_.end()){
            if(!found->second.generic_parameters.empty())error(node,"type '"+type+"' requires "+std::to_string(found->second.generic_parameters.size())+" type argument(s)");
            return;
        }
        error(node,"unknown type '"+type+"'");
        return;
    }
    const auto found=type_constructors_.find(constructor);
    if(found==type_constructors_.end()){
        error(node,"unknown type constructor '"+constructor+"'");
        return;
    }
    const auto arguments=generic_arguments(type);
    if(arguments.size()!=found->second.generic_parameters.size()){
        error(node,"type '"+constructor+"' expects "+std::to_string(found->second.generic_parameters.size())+" type argument(s), got "+std::to_string(arguments.size()));
        return;
    }
    for(const auto& argument:arguments)validate_type(argument,generic_parameters,node);
}
void SemanticAnalyzer::predeclare_types(const Node& module){
    // Register all type constructors before validating fields to allow forward and recursive references.
    for(const auto& child:module.children)if(child->kind==NodeKind::StructDecl){
        TypeConstructorInfo info;
        for(const auto& member:child->children)if(member->kind==NodeKind::TypeParameter){
            if(std::find(info.generic_parameters.begin(),info.generic_parameters.end(),member->value)!=info.generic_parameters.end())
                error(*member,"duplicate generic type parameter '"+member->value+"'");
            else info.generic_parameters.push_back(member->value);
        }
        if(type_constructors_.contains(child->value))error(*child,"duplicate type declaration '"+child->value+"'");
        else type_constructors_.emplace(child->value,std::move(info));
    }
    std::unordered_set<std::string> processed;
    for(const auto& child:module.children)if(child->kind==NodeKind::StructDecl){
        if(!processed.insert(child->value).second)continue;
        auto& info=type_constructors_.at(child->value);
        std::unordered_set<std::string> field_names;
        for(const auto& member:child->children)if(member->kind==NodeKind::FieldDecl){
            const auto separator=member->value.find(':');
            const auto field_name=member->value.substr(0,separator);
            const auto field_type=annotation(member->value);
            if(!field_names.insert(field_name).second)error(*member,"duplicate field '"+field_name+"' in struct '"+child->value+"'");
            validate_type(field_type,info.generic_parameters,*member);
            info.fields.emplace_back(field_name,field_type);
        }
    }
}
void SemanticAnalyzer::predeclare_traits(const Node& module){
    for(const auto& child:module.children)if(child->kind==NodeKind::TraitDecl){
        if(!traits_.insert(child->value).second)error(*child,"duplicate trait declaration '"+child->value+"'");
    }
}
void SemanticAnalyzer::predeclare_impls(const Node& module){
    for(const auto& child:module.children)if(child->kind==NodeKind::ImplDecl){
        const auto separator=child->value.find(" for ");
        if(separator==std::string::npos){error(*child,"malformed trait implementation declaration");continue;}
        const auto trait=child->value.substr(0,separator);
        const auto target=child->value.substr(separator+5);
        if(!traits_.contains(trait)){error(*child,"unknown trait '"+trait+"'");continue;}
        validate_type(target,{},*child);
        const auto key=trait+"|"+target;
        if(!trait_implementations_.insert(key).second)error(*child,"duplicate implementation of trait '"+trait+"' for '"+target+"'");
    }
}
void SemanticAnalyzer::predeclare_functions(const Node& module){
    for(const auto& child:module.children)if(child->kind==NodeKind::Function){
        FunctionInfo info;info.result=function_result(child->value);
        for(const auto& c:child->children){
            if(c->kind==NodeKind::TypeParameter){
                const auto parameter=generic_parameter_name(c->value);
                if(std::find(info.generic_parameters.begin(),info.generic_parameters.end(),parameter)!=info.generic_parameters.end()){
                    error(*c,"duplicate generic type parameter '"+parameter+"'");
                    continue;
                }
                info.generic_parameters.push_back(parameter);
                for(const auto& trait:generic_parameter_traits(c->value)){
                    if(!traits_.contains(trait))error(*c,"unknown trait bound '"+trait+"'");
                    else info.constraints[parameter].push_back(trait);
                }
            }else if(c->kind==NodeKind::Parameter)info.parameters.push_back(annotation(c->value));
        }
        for(const auto& c:child->children)if(c->kind==NodeKind::Parameter)validate_type(annotation(c->value),info.generic_parameters,*c);
        validate_type(info.result,info.generic_parameters,*child);
        if(functions_.contains(function_name(child->value)))error(*child,"duplicate function declaration");else functions_.emplace(function_name(child->value),std::move(info));
    }
}
std::string SemanticAnalyzer::expression_type(const Node& n){
    switch(n.kind){
    case NodeKind::Integer:return "i64";case NodeKind::Float:return "f64";case NodeKind::String:return "string";case NodeKind::Boolean:return "bool";
    case NodeKind::Identifier:{if(const auto* s=lookup(n.value))return s->type;error(n,"unknown name '"+n.value+"'");return "<error>";}
    case NodeKind::UnaryExpr:{const auto t=expression_type(*n.children[0]);if(n.value=="not"){if(t!="bool"&&t!="<error>")error(n,"'not' requires bool, got "+t);return "bool";}if(t!="i64"&&t!="f64"&&t!="<error>")error(n,"unary '-' requires a numeric value, got "+t);return t;}
    case NodeKind::BinaryExpr:{const auto a=expression_type(*n.children[0]);const auto b=expression_type(*n.children[1]);if(a=="<error>"||b=="<error>")return "<error>";if(n.value=="and"||n.value=="or"){if(a!="bool"||b!="bool")error(n,"boolean operator requires bool operands");return "bool";}if(n.value=="=="||n.value=="!="||n.value=="<"||n.value=="<="||n.value==">"||n.value==">="){if(a!=b)error(n,"comparison operands have different types: "+a+" and "+b);return "bool";}if(a!=b||(a!="i64"&&a!="f64")){error(n,"arithmetic operands must have the same numeric type");return "<error>";}return a;}
    case NodeKind::MemberExpr:{
        if(n.children.empty())return "<error>";
        const auto base_type=expression_type(*n.children[0]);
        if(base_type=="<error>")return "<error>";
        auto constructor=generic_constructor(base_type);
        if(constructor.empty()&&type_constructors_.contains(base_type))constructor=base_type;
        if(constructor.empty()){error(n,"type '"+base_type+"' has no fields");return "<error>";}
        const auto type=type_constructors_.find(constructor);
        if(type==type_constructors_.end()){error(n,"type '"+constructor+"' has no declared fields");return "<error>";}
        const auto type_arguments=generic_arguments(base_type);
        if(type_arguments.size()!=type->second.generic_parameters.size()){error(n,"cannot resolve fields for malformed type '"+base_type+"'");return "<error>";}
        std::unordered_map<std::string,std::string> substitutions;
        for(std::size_t i=0;i<type_arguments.size();++i)substitutions.emplace(type->second.generic_parameters[i],type_arguments[i]);
        for(const auto& field:type->second.fields)if(field.first==n.value)return substitute(field.second,substitutions);
        error(n,"type '"+base_type+"' has no field '"+n.value+"'");
        return "<error>";
    }
    case NodeKind::CallExpr:{
        if(n.children.empty())return "<error>";const auto& callee=*n.children[0];if(callee.kind!=NodeKind::Identifier){error(n,"only named functions can be called in this language version");return "<error>";}
        const std::string name=callee.value;
        if(name=="print"){
            for(std::size_t i=1;i<n.children.size();++i){
                if(n.children[i]->kind==NodeKind::TypeArgument)error(*n.children[i],"builtin 'print' does not accept explicit type arguments");
                else (void)expression_type(*n.children[i]);
            }
            return "void";
        }
        std::vector<const Node*> explicit_types;
        std::vector<const Node*> arguments;
        for(std::size_t i=1;i<n.children.size();++i){
            if(n.children[i]->kind==NodeKind::TypeArgument)explicit_types.push_back(n.children[i].get());
            else arguments.push_back(n.children[i].get());
        }
        if(const auto type=type_constructors_.find(name);type!=type_constructors_.end()){
            const auto& info=type->second;
            std::unordered_map<std::string,std::string> inferred;
            if(!explicit_types.empty()){
                if(explicit_types.size()!=info.generic_parameters.size())
                    error(n,"type constructor '"+name+"' expects "+std::to_string(info.generic_parameters.size())+" explicit type argument(s), got "+std::to_string(explicit_types.size()));
                else for(std::size_t i=0;i<explicit_types.size();++i){
                    std::vector<std::string> active_generics;
                    for(const auto& [parameter,value]:current_substitutions_){(void)value;active_generics.push_back(parameter);}
                    validate_type(explicit_types[i]->value,active_generics,*explicit_types[i]);
                    inferred.emplace(info.generic_parameters[i],explicit_types[i]->value);
                }
            }
            if(arguments.size()!=info.fields.size())
                error(n,"constructor '"+name+"' expects "+std::to_string(info.fields.size())+" field value(s), got "+std::to_string(arguments.size()));
            for(std::size_t i=0;i<arguments.size();++i){
                const auto actual=expression_type(*arguments[i]);
                if(i<info.fields.size()&&actual!="<error>"&&
                   !unify(info.fields[i].second,actual,info.generic_parameters,inferred))
                    error(*arguments[i],"constructor field '"+info.fields[i].first+"' expects "+substitute(info.fields[i].second,inferred)+", got "+actual);
            }
            std::string result=name;
            if(!info.generic_parameters.empty()){
                result+="<";
                for(std::size_t i=0;i<info.generic_parameters.size();++i){
                    if(i)result+=", ";
                    const auto found=inferred.find(info.generic_parameters[i]);
                    if(found==inferred.end()){
                        error(n,"cannot infer generic type parameter '"+info.generic_parameters[i]+"' for constructor '"+name+"'");
                        return "<error>";
                    }
                    result+=found->second;
                }
                result+=">";
            }
            return result;
        }
        auto f=functions_.find(name);if(f==functions_.end()){error(n,"unknown function '"+name+"'");return "<error>";}
        const auto count=arguments.size();
        if(count!=f->second.parameters.size())error(n,"function '"+name+"' expects "+std::to_string(f->second.parameters.size())+" arguments, got "+std::to_string(count));
        std::unordered_map<std::string,std::string> inferred;
        if(!explicit_types.empty()){
            if(f->second.generic_parameters.empty())error(n,"function '"+name+"' is not generic and does not accept explicit type arguments");
            else if(explicit_types.size()!=f->second.generic_parameters.size())
                error(n,"function '"+name+"' expects "+std::to_string(f->second.generic_parameters.size())+" explicit type arguments, got "+std::to_string(explicit_types.size()));
            else for(std::size_t i=0;i<explicit_types.size();++i){
                std::vector<std::string> active_generics;
                for(const auto& [parameter, value]:current_substitutions_){(void)value;active_generics.push_back(parameter);}
                validate_type(explicit_types[i]->value,active_generics,*explicit_types[i]);
                inferred.emplace(f->second.generic_parameters[i],explicit_types[i]->value);
            }
        }
        for(std::size_t i=0;i<count;++i){
            const auto actual=expression_type(*arguments[i]);
            if(i<f->second.parameters.size()&&actual!="<error>"&&!unify(f->second.parameters[i],actual,f->second.generic_parameters,inferred))
                error(*arguments[i],"argument type mismatch: expected "+substitute(f->second.parameters[i],inferred)+", got "+actual);
        }
        for(const auto& parameter:f->second.generic_parameters)if(!inferred.contains(parameter))error(n,"cannot infer generic type parameter '"+parameter+"' for function '"+name+"'");
        for(const auto& [parameter, required_traits]:f->second.constraints){
            const auto actual=inferred.find(parameter);
            if(actual==inferred.end())continue;
            for(const auto& trait:required_traits){
                bool implemented=trait_implementations_.contains(trait+"|"+actual->second);
                if(!implemented){
                    const auto outer=current_generic_constraints_.find(actual->second);
                    if(outer!=current_generic_constraints_.end())
                        implemented=std::find(outer->second.begin(),outer->second.end(),trait)!=outer->second.end();
                }
                if(!implemented)error(n,"type '"+actual->second+"' does not implement trait '"+trait+"' required by type parameter '"+parameter+"'");
            }
        }
        return substitute(f->second.result,inferred);
    }
    default:error(n,"node is not a valid expression");return "<error>";
    }
}
void SemanticAnalyzer::statement(const Node& n){
    switch(n.kind){
    case NodeKind::Module:case NodeKind::Block:push_scope();for(const auto& c:n.children)statement(*c);pop_scope();break;
    case NodeKind::StructDecl:break;
    case NodeKind::TraitDecl:case NodeKind::ImplDecl:case NodeKind::PassStmt:break;
    case NodeKind::LetDecl:case NodeKind::VarDecl:{auto inferred=expression_type(*n.children[0]);auto declared=annotation(n.value);if(!declared.empty()){std::vector<std::string> active_generics;for(const auto& [parameter, value]:current_substitutions_){(void)value;active_generics.push_back(parameter);}validate_type(declared,active_generics,n);if(declared!=inferred&&inferred!="<error>")error(n,"initializer type mismatch: declared "+declared+", inferred "+inferred);}define(n.value.substr(0,n.value.find(':')),{declared.empty()?inferred:declared,n.kind==NodeKind::VarDecl},n);break;}
    case NodeKind::AssignStmt:{const auto* symbol=lookup(n.value);const auto actual=expression_type(*n.children[0]);if(symbol==nullptr)error(n,"cannot assign to unknown name: "+n.value);else{if(!symbol->mutable_binding)error(n,"cannot assign to immutable binding: "+n.value);if(actual!="<error>"&&actual!=symbol->type)error(n,"assignment type mismatch: expected "+symbol->type+", got "+actual);}break;}
    case NodeKind::Function:{
        const auto old_return=current_return_;const auto old_substitutions=current_substitutions_;const auto old_constraints=current_generic_constraints_;current_return_=function_result(n.value);current_substitutions_.clear();current_generic_constraints_.clear();const bool was_inside=inside_function_;inside_function_=true;push_scope();
        for(const auto& c:n.children)if(c->kind==NodeKind::TypeParameter){
            const auto parameter=generic_parameter_name(c->value);
            if(current_substitutions_.contains(parameter))error(*c,"duplicate generic type parameter '"+parameter+"'");
            else{
                current_substitutions_[parameter]=parameter;
                current_generic_constraints_[parameter]=generic_parameter_traits(c->value);
            }
        }
        for(const auto& c:n.children)if(c->kind==NodeKind::Parameter){const auto p=annotation(c->value);define(c->value.substr(0,c->value.find(':')),{p,false},*c);}
        for(const auto& c:n.children)if(c->kind==NodeKind::Block)statement(*c);
        pop_scope();current_return_=old_return;current_substitutions_=old_substitutions;current_generic_constraints_=old_constraints;inside_function_=was_inside;break;
    }
    case NodeKind::ReturnStmt:{if(!inside_function_){error(n,"return is only valid inside a function");break;}const auto actual=n.children.empty()?"void":expression_type(*n.children[0]);if(actual!=current_return_&&actual!="<error>")error(n,"return type mismatch: expected "+current_return_+", got "+actual);break;}
    case NodeKind::IfStmt:case NodeKind::WhileStmt:{auto condition=expression_type(*n.children[0]);if(condition!="bool"&&condition!="<error>")error(*n.children[0],"condition must have type bool");for(std::size_t i=1;i<n.children.size();++i)statement(*n.children[i]);break;}
    case NodeKind::ExprStmt:(void)expression_type(*n.children[0]);break;
    default:error(n,"unsupported statement node");break;
    }
}
SemanticResult SemanticAnalyzer::analyze(const Node& module){scopes_.clear();functions_.clear();type_constructors_.clear();traits_.clear();trait_implementations_.clear();errors_.clear();current_return_="void";inside_function_=false;current_substitutions_.clear();current_generic_constraints_.clear();push_scope();define("print",{"<builtin>",false},module);predeclare_types(module);predeclare_traits(module);predeclare_impls(module);predeclare_functions(module);for(const auto& child:module.children)statement(*child);pop_scope();return {std::move(errors_)};}
}
