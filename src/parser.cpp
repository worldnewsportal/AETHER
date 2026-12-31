#include "parser.hpp"
#include <sstream>
#include <utility>

namespace aether {
const char* node_name(NodeKind k) {
    switch(k) {
    case NodeKind::Module:return "Module"; case NodeKind::Block:return "Block";
    case NodeKind::LetDecl:return "Let"; case NodeKind::VarDecl:return "Var"; case NodeKind::AssignStmt:return "Assign";
    case NodeKind::Function:return "Function"; case NodeKind::StructDecl:return "Struct"; case NodeKind::FieldDecl:return "Field"; case NodeKind::TraitDecl:return "Trait"; case NodeKind::ImplDecl:return "Impl"; case NodeKind::PassStmt:return "Pass"; case NodeKind::TypeParameter:return "TypeParameter"; case NodeKind::TypeArgument:return "TypeArgument";
    case NodeKind::Parameter:return "Parameter"; case NodeKind::ReturnStmt:return "Return"; case NodeKind::IfStmt:return "If";
    case NodeKind::WhileStmt:return "While"; case NodeKind::ExprStmt:return "ExpressionStatement";
    case NodeKind::Identifier:return "Identifier"; case NodeKind::Integer:return "Integer"; case NodeKind::Float:return "Float";
    case NodeKind::String:return "String"; case NodeKind::Boolean:return "Boolean"; case NodeKind::UnaryExpr:return "Unary";
    case NodeKind::BinaryExpr:return "Binary"; case NodeKind::CallExpr:return "Call"; case NodeKind::MemberExpr:return "Member";
    }
    return "Unknown";
}
Parser::Parser(std::vector<Token> tokens):tokens_(std::move(tokens)){}
const Token& Parser::peek() const { return tokens_[current_ < tokens_.size()?current_:tokens_.size()-1]; }
const Token& Parser::previous() const { return tokens_[current_?current_-1:0]; }
bool Parser::check(TokenKind k) const { return peek().kind==k; }
bool Parser::match(TokenKind k) { if(!check(k))return false; advance();return true; }
const Token& Parser::advance(){if(!check(TokenKind::End))++current_;return previous();}
const Token& Parser::consume(TokenKind k,const std::string& m){if(check(k))return advance();errors_.push_back(std::to_string(peek().location.line)+":"+std::to_string(peek().location.column)+": "+m);return peek();}
void Parser::synchronize(){while(!check(TokenKind::End)){if(previous().kind==TokenKind::Newline)return;switch(peek().kind){case TokenKind::Let:case TokenKind::Var:case TokenKind::Fn:case TokenKind::Trait:case TokenKind::Impl:case TokenKind::Struct:case TokenKind::If:case TokenKind::While:case TokenKind::Return:return;default:advance();}}}
ParseResult Parser::parse(){
    auto root=std::make_unique<Node>(NodeKind::Module,"",peek().location);
    while(!check(TokenKind::End)){if(match(TokenKind::Newline))continue;auto s=statement();if(s)root->children.push_back(std::move(s));else synchronize();}
    return {std::move(root),std::move(errors_)};
}
std::unique_ptr<Node> Parser::statement(){return declaration();}
std::unique_ptr<Node> Parser::declaration(){
    if(match(TokenKind::Struct))return struct_decl();
    if(match(TokenKind::Trait))return trait_decl();
    if(match(TokenKind::Impl))return impl_decl();
    if(match(TokenKind::Pass)){auto n=std::make_unique<Node>(NodeKind::PassStmt,"",previous().location);match(TokenKind::Newline);return n;}
    if(match(TokenKind::Fn))return function_decl();
    if(match(TokenKind::Let))return binding_decl(false);
    if(match(TokenKind::Var))return binding_decl(true);
    if(match(TokenKind::If))return if_stmt();
    if(match(TokenKind::While))return while_stmt();
    if(match(TokenKind::Return))return return_stmt();
    if(check(TokenKind::Identifier)&&current_+1<tokens_.size()&&tokens_[current_+1].kind==TokenKind::Equal){
        const auto name=advance();advance();auto n=std::make_unique<Node>(NodeKind::AssignStmt,name.lexeme,name.location);
        n->children.push_back(expression());if(!match(TokenKind::Newline)&&!check(TokenKind::Dedent)&&!check(TokenKind::End))consume(TokenKind::Newline,"expected end of assignment");return n;
    }
    auto e=expression();auto n=std::make_unique<Node>(NodeKind::ExprStmt,"",e->location);n->children.push_back(std::move(e));
    if(!match(TokenKind::Newline)&&!check(TokenKind::Dedent)&&!check(TokenKind::End))consume(TokenKind::Newline,"expected end of statement");return n;
}
std::string Parser::type_name(){
    auto base=consume(TokenKind::Identifier,"expected type name").lexeme;
    if(match(TokenKind::Less)){
        base+="<";bool first=true;
        do{if(!first)base+=", ";base+=type_name();first=false;}while(match(TokenKind::Comma));
        consume(TokenKind::Greater,"expected '>' after generic type arguments");base+=">";
    }
    return base;
}
std::unique_ptr<Node> Parser::binding_decl(bool mut){
    auto name=consume(TokenKind::Identifier,"expected binding name");auto n=std::make_unique<Node>(mut?NodeKind::VarDecl:NodeKind::LetDecl,name.lexeme,name.location);
    if(match(TokenKind::Colon))n->value+=":"+type_name();
    consume(TokenKind::Equal,"expected '=' in binding");n->children.push_back(expression());
    if(!match(TokenKind::Newline)&&!check(TokenKind::Dedent)&&!check(TokenKind::End))consume(TokenKind::Newline,"expected end of binding");return n;
}
std::unique_ptr<Node> Parser::struct_decl(){
    const auto name=consume(TokenKind::Identifier,"expected struct name");
    auto declaration=std::make_unique<Node>(NodeKind::StructDecl,name.lexeme,name.location);
    if(match(TokenKind::Less)){
        do{
            const auto parameter=consume(TokenKind::Identifier,"expected generic type parameter");
            declaration->children.push_back(std::make_unique<Node>(NodeKind::TypeParameter,parameter.lexeme,parameter.location));
        }while(match(TokenKind::Comma));
        consume(TokenKind::Greater,"expected '>' after struct type parameters");
    }
    consume(TokenKind::Colon,"expected ':' after struct name");
    consume(TokenKind::Newline,"expected newline before struct fields");
    consume(TokenKind::Indent,"expected an indented struct body");
    while(!check(TokenKind::Dedent)&&!check(TokenKind::End)){
        if(match(TokenKind::Newline))continue;
        const auto field_name=consume(TokenKind::Identifier,"expected field name");
        consume(TokenKind::Colon,"expected ':' after field name");
        auto field=std::make_unique<Node>(NodeKind::FieldDecl,field_name.lexeme+":"+type_name(),field_name.location);
        declaration->children.push_back(std::move(field));
        if(!match(TokenKind::Newline)&&!check(TokenKind::Dedent)&&!check(TokenKind::End))
            consume(TokenKind::Newline,"expected end of struct field");
    }
    consume(TokenKind::Dedent,"expected end of struct body");
    return declaration;
}
std::unique_ptr<Node> Parser::trait_decl(){
    const auto name=consume(TokenKind::Identifier,"expected trait name");
    auto declaration=std::make_unique<Node>(NodeKind::TraitDecl,name.lexeme,name.location);
    consume(TokenKind::Colon,"expected ':' after trait name");
    declaration->children.push_back(suite());
    return declaration;
}
std::unique_ptr<Node> Parser::impl_decl(){
    const auto trait=consume(TokenKind::Identifier,"expected trait name after 'impl'");
    consume(TokenKind::For,"expected 'for' after trait name");
    const auto target=type_name();
    auto declaration=std::make_unique<Node>(NodeKind::ImplDecl,trait.lexeme+" for "+target,trait.location);
    consume(TokenKind::Colon,"expected ':' after implementation target");
    declaration->children.push_back(suite());
    return declaration;
}
std::unique_ptr<Node> Parser::function_decl(){
    auto name=consume(TokenKind::Identifier,"expected function name");auto fn=std::make_unique<Node>(NodeKind::Function,name.lexeme,name.location);
    if(match(TokenKind::Less)){
        do{
            auto p=consume(TokenKind::Identifier,"expected generic type parameter");
            std::string parameter=p.lexeme;
            if(match(TokenKind::Colon)){
                parameter+=":";
                do{
                    const auto bound=consume(TokenKind::Identifier,"expected trait name after ':'");
                    if(parameter.back()!=':')parameter+="+";
                    parameter+=bound.lexeme;
                }while(match(TokenKind::Plus));
            }
            fn->children.push_back(std::make_unique<Node>(NodeKind::TypeParameter,std::move(parameter),p.location));
        }while(match(TokenKind::Comma));
        consume(TokenKind::Greater,"expected '>' after generic type parameters");
    }
    consume(TokenKind::LeftParen,"expected '(' after function name");
    if(!check(TokenKind::RightParen))do{
        auto p=consume(TokenKind::Identifier,"expected parameter name");auto param=std::make_unique<Node>(NodeKind::Parameter,p.lexeme,p.location);
        consume(TokenKind::Colon,"expected ':' after parameter");param->value+=":"+type_name();fn->children.push_back(std::move(param));
    }while(match(TokenKind::Comma));
    consume(TokenKind::RightParen,"expected ')' after parameters");
    if(match(TokenKind::Arrow))fn->value+="->"+type_name();
    consume(TokenKind::Colon,"expected ':' before function body");fn->children.push_back(suite());return fn;
}
std::unique_ptr<Node> Parser::suite(){
    consume(TokenKind::Newline,"expected newline before indented suite");consume(TokenKind::Indent,"expected an indented block");
    auto block=std::make_unique<Node>(NodeKind::Block,"",peek().location);
    while(!check(TokenKind::Dedent)&&!check(TokenKind::End)){if(match(TokenKind::Newline))continue;auto s=statement();if(s)block->children.push_back(std::move(s));else synchronize();}
    consume(TokenKind::Dedent,"expected end of indented block");return block;
}
std::unique_ptr<Node> Parser::if_stmt(){auto n=std::make_unique<Node>(NodeKind::IfStmt,"",previous().location);n->children.push_back(expression());consume(TokenKind::Colon,"expected ':' after condition");n->children.push_back(suite());if(match(TokenKind::Else)){consume(TokenKind::Colon,"expected ':' after else");n->children.push_back(suite());}return n;}
std::unique_ptr<Node> Parser::while_stmt(){auto n=std::make_unique<Node>(NodeKind::WhileStmt,"",previous().location);n->children.push_back(expression());consume(TokenKind::Colon,"expected ':' after while condition");n->children.push_back(suite());return n;}
std::unique_ptr<Node> Parser::return_stmt(){auto n=std::make_unique<Node>(NodeKind::ReturnStmt,"",previous().location);if(!check(TokenKind::Newline)&&!check(TokenKind::Dedent)&&!check(TokenKind::End))n->children.push_back(expression());match(TokenKind::Newline);return n;}
int Parser::precedence(TokenKind k) const {
    switch(k){case TokenKind::Or:return 1;case TokenKind::And:return 2;case TokenKind::EqualEqual:case TokenKind::BangEqual:return 3;
    case TokenKind::Less:case TokenKind::LessEqual:case TokenKind::Greater:case TokenKind::GreaterEqual:return 4;
    case TokenKind::Plus:case TokenKind::Minus:return 5;case TokenKind::Star:case TokenKind::Slash:case TokenKind::Percent:return 6;default:return 0;}
}
std::unique_ptr<Node> Parser::expression(){return parse_precedence(1);}
bool Parser::explicit_generic_call_ahead() const {
    if(!check(TokenKind::Less) || current_==0 || tokens_[current_-1].kind!=TokenKind::Identifier)return false;
    int depth=0;
    for(std::size_t i=current_;i<tokens_.size();++i){
        if(tokens_[i].kind==TokenKind::Less)++depth;
        else if(tokens_[i].kind==TokenKind::Greater){
            --depth;
            if(depth==0)return i+1<tokens_.size()&&tokens_[i+1].kind==TokenKind::LeftParen;
            if(depth<0)return false;
        } else if(tokens_[i].kind==TokenKind::End||tokens_[i].kind==TokenKind::Newline)return false;
    }
    return false;
}
std::unique_ptr<Node> Parser::parse_precedence(int min){
    auto left=unary();
    while(true){
        if(match(TokenKind::Dot)){
            const auto member=consume(TokenKind::Identifier,"expected member name after '.'");
            auto access=std::make_unique<Node>(NodeKind::MemberExpr,member.lexeme,member.location);
            access->children.push_back(std::move(left));
            left=std::move(access);
            continue;
        }
        if(check(TokenKind::LeftParen)){
            advance();
            auto call=std::make_unique<Node>(NodeKind::CallExpr,"",left->location);
            call->children.push_back(std::move(left));
            if(!check(TokenKind::RightParen))do{call->children.push_back(expression());}while(match(TokenKind::Comma));
            consume(TokenKind::RightParen,"expected ')' after call arguments");
            left=std::move(call);
            continue;
        }
        if(explicit_generic_call_ahead()){
            const auto location=left->location;
            advance();
            std::vector<std::unique_ptr<Node>> type_arguments;
            do{
                const auto type_location=peek().location;
                type_arguments.push_back(std::make_unique<Node>(NodeKind::TypeArgument,type_name(),type_location));
            }while(match(TokenKind::Comma));
            consume(TokenKind::Greater,"expected '>' after explicit generic type arguments");
            consume(TokenKind::LeftParen,"expected '(' after explicit generic type arguments");
            auto call=std::make_unique<Node>(NodeKind::CallExpr,"",location);
            call->children.push_back(std::move(left));
            for(auto& type_argument:type_arguments)call->children.push_back(std::move(type_argument));
            if(!check(TokenKind::RightParen))do{call->children.push_back(expression());}while(match(TokenKind::Comma));
            consume(TokenKind::RightParen,"expected ')' after call arguments");
            left=std::move(call);
            continue;
        }
        if(precedence(peek().kind)<min)break;
        auto op=advance();
        auto right=parse_precedence(precedence(op.kind)+1);
        left=make_binary(std::move(left),op,std::move(right));
    }
    return left;
}
std::unique_ptr<Node> Parser::make_binary(std::unique_ptr<Node> l,const Token& op,std::unique_ptr<Node> r){auto n=std::make_unique<Node>(NodeKind::BinaryExpr,op.lexeme,op.location);n->children.push_back(std::move(l));n->children.push_back(std::move(r));return n;}
std::unique_ptr<Node> Parser::unary(){if(match(TokenKind::Minus)||match(TokenKind::Not)){auto op=previous();auto n=std::make_unique<Node>(NodeKind::UnaryExpr,op.lexeme,op.location);n->children.push_back(unary());return n;}return primary();}
std::unique_ptr<Node> Parser::primary(){
    auto t=advance();switch(t.kind){
    case TokenKind::Identifier:return std::make_unique<Node>(NodeKind::Identifier,t.lexeme,t.location);
    case TokenKind::Integer:return std::make_unique<Node>(NodeKind::Integer,t.lexeme,t.location);
    case TokenKind::Float:return std::make_unique<Node>(NodeKind::Float,t.lexeme,t.location);
    case TokenKind::String:return std::make_unique<Node>(NodeKind::String,t.lexeme,t.location);
    case TokenKind::True:case TokenKind::False:return std::make_unique<Node>(NodeKind::Boolean,t.lexeme,t.location);
    case TokenKind::LeftParen:{auto e=expression();consume(TokenKind::RightParen,"expected ')' after expression");return e;}
    default:errors_.push_back(std::to_string(t.location.line)+":"+std::to_string(t.location.column)+": expected expression");return std::make_unique<Node>(NodeKind::Identifier,"<error>",t.location);
    }}
std::string dump_ast(const Node& n,int depth){std::ostringstream out;out<<std::string(static_cast<std::size_t>(depth)*2,' ')<<node_name(n.kind);if(!n.value.empty())out<<" ["<<n.value<<"]";out<<" @"<<n.location.line<<":"<<n.location.column<<"\n";for(const auto& c:n.children)out<<dump_ast(*c,depth+1);return out.str();}
}
