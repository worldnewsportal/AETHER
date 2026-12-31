#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
namespace {
void require(bool ok,const char* message){if(!ok){std::cerr<<"FAIL: "<<message<<'\n';std::exit(1);}}
aether::SemanticResult check(std::string source){auto lexed=aether::Lexer(std::move(source)).scan();require(lexed.errors.empty(),"source lexes");auto parsed=aether::Parser(std::move(lexed.tokens)).parse();require(parsed.errors.empty(),"source parses");return aether::SemanticAnalyzer{}.analyze(*parsed.module);}
bool contains(const std::vector<std::string>& errors,const std::string& needle){for(const auto& e:errors)if(e.find(needle)!=std::string::npos)return true;return false;}
}
int main(){
 auto valid=check("fn main():\n    var count: i64 = 1\n    count = count + 1\n    let fixed: i64 = 4\n    print(count)\n");
 require(valid.errors.empty(),"mutable variable assignment is accepted");
 auto immutable=check("fn main():\n    let fixed: i64 = 4\n    fixed = 5\n");
 require(contains(immutable.errors,"immutable binding: fixed"),"let binding cannot be reassigned");
 auto unknown=check("fn main():\n    missing = 3\n");
 require(contains(unknown.errors,"unknown name: missing"),"unknown assignment target is rejected");
 auto mismatch=check("fn main():\n    var count: i64 = 1\n    count = 2.5\n");
 require(contains(mismatch.errors,"assignment type mismatch"),"assignment type mismatch is rejected");
 auto top_level_return=check("return\n");
 require(contains(top_level_return.errors,"return is only valid inside a function"),"return outside a function is rejected");
 auto generic=check("fn identity<T>(value: T) -> T:\n    let copy: T = value\n    return copy\nfn main():\n    let number: i64 = identity(42)\n    let word: string = identity(\"aether\")\n");
 require(generic.errors.empty(),"generic function infers independent type arguments at call sites");
 auto nested=check("struct Box<T>:\n    value: T\nfn unwrap<T>(value: Box<T>) -> i64:\n    return 1\nfn main():\n    let item: i64 = unwrap(1)\n");
 require(contains(nested.errors,"argument type mismatch"),"nested generic application mismatch is rejected");
 auto repeated=check("fn same<T>(a: T, b: T) -> T:\n    return a\nfn main():\n    let result = same(1, 2.0)\n");
 require(contains(repeated.errors,"argument type mismatch"),"one generic parameter cannot infer conflicting types");
 auto explicit_ok=check("fn identity<T>(value: T) -> T:\n    return value\nfn main():\n    let n: i64 = identity<i64>(42)\n");
 require(explicit_ok.errors.empty(),"explicit generic type argument is accepted");
 auto explicit_bad=check("fn identity<T>(value: T) -> T:\n    return value\nfn main():\n    identity<string>(42)\n");
 require(contains(explicit_bad.errors,"argument type mismatch"),"explicit generic type conflicts with argument type");
 auto declared_struct=check("struct Box<T>:\n    value: T\nfn accept(box: Box<i64>):\n    return\nfn main():\n    return\n");
 require(declared_struct.errors.empty(),"declared generic struct type is accepted with matching arity");
 auto constructed_struct=check("struct Box<T>:\n    value: T\nfn main():\n    let box: Box<i64> = Box(42)\n    let value: i64 = box.value\n");
 require(constructed_struct.errors.empty(),"generic struct constructor infers type arguments and field access resolves its type");
 auto explicit_construct=check("struct Box<T>:\n    value: T\nfn main():\n    let box: Box<i64> = Box<i64>(42)\n    let value: i64 = box.value\n");
 require(explicit_construct.errors.empty(),"generic struct constructor accepts explicit type arguments");
 auto wrong_construct=check("struct Box<T>:\n    value: T\nfn main():\n    let box = Box<i64>(\"wrong\")\n");
 require(contains(wrong_construct.errors,"constructor field 'value' expects i64, got string"),"generic struct constructor validates field value types");
 auto missing_field=check("struct Box<T>:\n    value: T\nfn main():\n    let box = Box(42)\n    let missing = box.other\n");
 require(contains(missing_field.errors,"has no field 'other'"),"unknown struct fields are rejected");
 auto plain_struct=check("struct Point:\n    x: i64\nfn main():\n    let point: Point = Point(7)\n    let x: i64 = point.x\n");
 require(plain_struct.errors.empty(),"non-generic struct construction and field access work");
 auto pair_struct=check("struct Pair<A, B>:\n    left: A\n    right: B\nfn main():\n    let pair = Pair(7, \"seven\")\n    let number: i64 = pair.left\n    let word: string = pair.right\n    let explicit: Pair<i64, string> = Pair<i64, string>(8, \"eight\")\n");
 require(pair_struct.errors.empty(),"multi-parameter generic structs infer and substitute each field type");
 auto nested_struct=check("struct Box<T>:\n    value: T\nstruct Nested<T>:\n    item: Box<T>\nfn main():\n    let nested = Nested(Box(42))\n    let result: i64 = nested.item.value\n");
 require(nested_struct.errors.empty(),"nested generic constructors and chained member access resolve recursively");
 auto repeated_struct=check("struct Duo<T>:\n    left: T\n    right: T\nfn main():\n    let bad = Duo(1, 2.0)\n");
 require(contains(repeated_struct.errors,"constructor field 'right' expects i64, got f64"),"struct constructor enforces repeated generic field consistency");
 auto forward_types=check("struct Outer:\n    inner: Inner\nstruct Inner:\n    value: i64\nfn accept(value: Outer):\n    return\n");
 require(forward_types.errors.empty(),"struct types can refer to declarations that appear later");
 auto unknown_type=check("fn accept(value: Missing):\n    return\n");
 require(contains(unknown_type.errors,"unknown type 'Missing'"),"unknown named types are rejected");
 auto unknown_constructor=check("fn accept(value: Box<i64>):\n    return\n");
 require(contains(unknown_constructor.errors,"unknown type constructor 'Box'"),"undeclared generic type constructors are rejected");
 auto wrong_struct_arity=check("struct Box<T>:\n    value: T\nfn accept(value: Box<i64, string>):\n    return\n");
 require(contains(wrong_struct_arity.errors,"expects 1 type argument(s), got 2"),"generic struct type arity is enforced");
 auto bad_field=check("struct Broken<T>:\n    value: Missing\n");
 require(contains(bad_field.errors,"unknown type 'Missing'"),"struct field types are validated");
 auto duplicate_field=check("struct Pair<T>:\n    value: T\n    value: T\n");
 require(contains(duplicate_field.errors,"duplicate field 'value'"),"duplicate struct fields are rejected");

 auto explicit_arity=check("fn pair<A, B>(a: A, b: B) -> A:\n    return a\nfn main():\n    pair<i64>(1, 2)\n");
 require(contains(explicit_arity.errors,"expects 2 explicit type arguments"),"explicit generic type argument arity is checked");
 auto nongeneric=check("fn one(value: i64) -> i64:\n    return value\nfn main():\n    one<i64>(1)\n");
 require(contains(nongeneric.errors,"is not generic"),"non-generic functions reject explicit type arguments");
 auto trait_ok=check("trait Numeric:\n    pass\nimpl Numeric for i64:\n    pass\nimpl Numeric for f64:\n    pass\nfn identity<T: Numeric>(value: T) -> T:\n    return value\nfn relay<U: Numeric>(value: U) -> U:\n    return identity(value)\nfn main():\n    let number: i64 = relay(42)\n");
 require(trait_ok.errors.empty(),"trait implementations satisfy generic bounds and bounds propagate through generic calls");
 auto trait_reject=check("trait Numeric:\n    pass\nimpl Numeric for i64:\n    pass\nfn identity<T: Numeric>(value: T) -> T:\n    return value\nfn main():\n    identity(\"not numeric\")\n");
 require(contains(trait_reject.errors,"does not implement trait 'Numeric'"),"generic calls reject types without required trait implementations");
 auto unknown_bound=check("fn identity<T: Missing>(value: T) -> T:\n    return value\n");
 require(contains(unknown_bound.errors,"unknown trait bound 'Missing'"),"unknown generic trait bounds are rejected");
 auto multiple_bounds=check("trait Numeric:\n    pass\ntrait Copy:\n    pass\nimpl Numeric for i64:\n    pass\nimpl Copy for i64:\n    pass\nfn identity<T: Numeric + Copy>(value: T) -> T:\n    return value\nfn main():\n    let number: i64 = identity(1)\n");
 require(multiple_bounds.errors.empty(),"all declared generic trait bounds are checked");
 auto missing_bound=check("trait Numeric:\n    pass\ntrait Copy:\n    pass\nimpl Numeric for i64:\n    pass\nfn identity<T: Numeric + Copy>(value: T) -> T:\n    return value\nfn main():\n    identity(1)\n");
 require(contains(missing_bound.errors,"does not implement trait 'Copy'"),"each missing trait bound is diagnosed independently");
 auto duplicate_impl=check("trait Numeric:\n    pass\nimpl Numeric for i64:\n    pass\nimpl Numeric for i64:\n    pass\n");
 require(contains(duplicate_impl.errors,"duplicate implementation of trait 'Numeric'"),"duplicate trait implementations are rejected");
 auto uninferred=check("fn make<T>() -> T:\n    return 1\nfn main():\n    make()\n");
 require(contains(uninferred.errors,"cannot infer generic type parameter"),"uninferred generic parameters are diagnosed");
 std::cout<<"AETHER semantic tests: OK\n";return 0;
}
