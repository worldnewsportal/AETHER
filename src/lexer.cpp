#include "lexer.hpp"
#include <cctype>
#include <unordered_map>
#include <utility>

namespace aether {
namespace {
const std::unordered_map<std::string, TokenKind> keywords{
    {"let",TokenKind::Let},{"var",TokenKind::Var},{"fn",TokenKind::Fn},
    {"return",TokenKind::Return},{"trait",TokenKind::Trait},{"impl",TokenKind::Impl},{"if",TokenKind::If},{"else",TokenKind::Else},
    {"while",TokenKind::While},{"for",TokenKind::For},{"in",TokenKind::In},
    {"true",TokenKind::True},{"false",TokenKind::False},{"and",TokenKind::And},
    {"or",TokenKind::Or},{"not",TokenKind::Not},{"class",TokenKind::Class},
    {"struct",TokenKind::Struct},{"enum",TokenKind::Enum},{"import",TokenKind::Import},
    {"as",TokenKind::As},{"pass",TokenKind::Pass}
};
}
std::string_view token_name(TokenKind k) {
#define AETHER_TOKEN_CASE(x) case TokenKind::x: return #x
    switch(k) {
        AETHER_TOKEN_CASE(End); AETHER_TOKEN_CASE(Newline); AETHER_TOKEN_CASE(Indent);
        AETHER_TOKEN_CASE(Dedent); AETHER_TOKEN_CASE(Identifier); AETHER_TOKEN_CASE(Integer);
        AETHER_TOKEN_CASE(Float); AETHER_TOKEN_CASE(String); AETHER_TOKEN_CASE(Let);
        AETHER_TOKEN_CASE(Var); AETHER_TOKEN_CASE(Fn); AETHER_TOKEN_CASE(Trait); AETHER_TOKEN_CASE(Impl); AETHER_TOKEN_CASE(Return);
        AETHER_TOKEN_CASE(If); AETHER_TOKEN_CASE(Else); AETHER_TOKEN_CASE(While);
        AETHER_TOKEN_CASE(For); AETHER_TOKEN_CASE(In); AETHER_TOKEN_CASE(True);
        AETHER_TOKEN_CASE(False); AETHER_TOKEN_CASE(And); AETHER_TOKEN_CASE(Or);
        AETHER_TOKEN_CASE(Not); AETHER_TOKEN_CASE(Class); AETHER_TOKEN_CASE(Struct);
        AETHER_TOKEN_CASE(Enum); AETHER_TOKEN_CASE(Import); AETHER_TOKEN_CASE(As);
        AETHER_TOKEN_CASE(Pass); AETHER_TOKEN_CASE(Colon); AETHER_TOKEN_CASE(Comma);
        AETHER_TOKEN_CASE(Dot); AETHER_TOKEN_CASE(LeftParen); AETHER_TOKEN_CASE(RightParen);
        AETHER_TOKEN_CASE(LeftBracket); AETHER_TOKEN_CASE(RightBracket); AETHER_TOKEN_CASE(Plus);
        AETHER_TOKEN_CASE(Minus); AETHER_TOKEN_CASE(Star); AETHER_TOKEN_CASE(Slash);
        AETHER_TOKEN_CASE(Percent); AETHER_TOKEN_CASE(Equal); AETHER_TOKEN_CASE(EqualEqual);
        AETHER_TOKEN_CASE(BangEqual); AETHER_TOKEN_CASE(Less); AETHER_TOKEN_CASE(LessEqual);
        AETHER_TOKEN_CASE(Greater); AETHER_TOKEN_CASE(GreaterEqual); AETHER_TOKEN_CASE(Arrow);
    }
#undef AETHER_TOKEN_CASE
    return "Unknown";
}
Lexer::Lexer(std::string source): source_(std::move(source)) {}
char Lexer::peek(std::size_t n) const { return pos_+n < source_.size()?source_[pos_+n]:'\0'; }
char Lexer::advance() { char c=peek(); if(c=='\0') return c; ++pos_; if(c=='\n'){++line_;column_=1;at_line_start_=true;} else ++column_; return c; }
bool Lexer::match(char c) { if(peek()!=c) return false; advance(); return true; }
void Lexer::emit(TokenKind k,std::string s,SourceLocation p){result_.tokens.push_back({k,std::move(s),p});}
void Lexer::error(const SourceLocation& p,const std::string& m){result_.errors.push_back(std::to_string(p.line)+":"+std::to_string(p.column)+": "+m);}
void Lexer::scan_identifier(SourceLocation p){std::string s; while(std::isalnum(static_cast<unsigned char>(peek()))||peek()=='_') s+=advance(); auto it=keywords.find(s); emit(it==keywords.end()?TokenKind::Identifier:it->second,s,p);}
void Lexer::scan_number(SourceLocation p){std::string s; while(std::isdigit(static_cast<unsigned char>(peek()))) s+=advance(); bool f=false; if(peek()=='.'&&std::isdigit(static_cast<unsigned char>(peek(1)))){f=true;s+=advance();while(std::isdigit(static_cast<unsigned char>(peek())))s+=advance();} emit(f?TokenKind::Float:TokenKind::Integer,s,p);}
void Lexer::scan_string(SourceLocation p){std::string s; advance(); bool closed=false; while(peek()!='\0'&&peek()!='\n'){char c=advance();if(c=='"'){closed=true;break;}if(c=='\\'){char e=advance();switch(e){case 'n':s+='\n';break;case 'r':s+='\r';break;case 't':s+='\t';break;case '"':s+='"';break;case '\\':s+='\\';break;default:error(p,"unknown string escape");s+=e;break;}}else s+=c;}if(!closed)error(p,"unterminated string literal");else emit(TokenKind::String,s,p);}
void Lexer::scan_indentation(){std::size_t width=0;while(peek()==' '){advance();++width;}if(peek()=='\t'){error({pos_,line_,column_},"tabs are not allowed in indentation");while(peek()=='\t'||peek()==' ')advance();}if(peek()=='\n'||peek()=='#'||peek()=='\0')return;auto current=indents_.back();if(width>current){indents_.push_back(width);emit(TokenKind::Indent,"",{pos_,line_,column_});}else if(width<current){while(indents_.size()>1&&width<indents_.back()){indents_.pop_back();emit(TokenKind::Dedent,"",{pos_,line_,column_});}if(width!=indents_.back())error({pos_,line_,column_},"indentation does not match an outer level");}}
LexResult Lexer::scan(){
    while(peek()!='\0'){
        if(at_line_start_){at_line_start_=false;scan_indentation();if(peek()=='\n'||peek()=='#'||peek()=='\0'){while(peek()==' '||peek()=='\t')advance();if(peek()=='#')while(peek()!='\n'&&peek()!='\0')advance();if(peek()=='\n'){auto p=SourceLocation{pos_,line_,column_};advance();emit(TokenKind::Newline,"",p);}continue;}}
        char c=peek();if(c==' '||c=='\t'||c=='\r'){advance();continue;}
        if(c=='#'){while(peek()!='\n'&&peek()!='\0')advance();continue;}
        SourceLocation p{pos_,line_,column_};
        if(c=='\n'){advance();emit(TokenKind::Newline,"",p);continue;}
        if(std::isalpha(static_cast<unsigned char>(c))||c=='_'){scan_identifier(p);continue;}
        if(std::isdigit(static_cast<unsigned char>(c))){scan_number(p);continue;}
        if(c=='"'){scan_string(p);continue;}
        advance();
        switch(c){
        case ':':emit(TokenKind::Colon,":",p);break;case ',':emit(TokenKind::Comma,",",p);break;case '.':emit(TokenKind::Dot,".",p);break;
        case '(':emit(TokenKind::LeftParen,"(",p);break;case ')':emit(TokenKind::RightParen,")",p);break;
        case '[':emit(TokenKind::LeftBracket,"[",p);break;case ']':emit(TokenKind::RightBracket,"]",p);break;
        case '+':emit(TokenKind::Plus,"+",p);break;case '-':if(match('>'))emit(TokenKind::Arrow,"->",p);else emit(TokenKind::Minus,"-",p);break;
        case '*':emit(TokenKind::Star,"*",p);break;case '/':emit(TokenKind::Slash,"/",p);break;case '%':emit(TokenKind::Percent,"%",p);break;
        case '=':if(match('='))emit(TokenKind::EqualEqual,"==",p);else emit(TokenKind::Equal,"=",p);break;
        case '!':if(match('='))emit(TokenKind::BangEqual,"!=",p);else error(p,"expected '=' after '!'");break;
        case '<':if(match('='))emit(TokenKind::LessEqual,"<=",p);else emit(TokenKind::Less,"<",p);break;
        case '>':if(match('='))emit(TokenKind::GreaterEqual,">=",p);else emit(TokenKind::Greater,">",p);break;
        default:error(p,std::string("unexpected character '")+c+"'");break;
        }
    }
    while(indents_.size()>1){indents_.pop_back();emit(TokenKind::Dedent,"",{pos_,line_,column_});}
    emit(TokenKind::End,"",{pos_,line_,column_});return result_;
}
}
