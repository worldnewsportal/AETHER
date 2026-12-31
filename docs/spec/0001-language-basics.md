# AETHER Language Specification — Draft 0001

**Status:** Draft. This document is the source of truth for the initial language surface. Changes must be recorded in later numbered specifications.

## 1. Source files and encoding

- Source extension: `.ae`.
- Encoding: UTF-8.
- Newlines: LF or CRLF.
- Indentation: spaces only; a tab in leading indentation is a lexical error.
- The initial recommended indentation width is four spaces. A suite must use a consistent indentation level.

## 2. Lexical elements

Identifiers match `[A-Za-z_][A-Za-z0-9_]*`. Keywords are reserved:
`let`, `var`, `fn`, `return`, `if`, `else`, `while`, `for`, `in`, `true`, `false`, `and`, `or`, `not`, `class`, `struct`, `enum`, `import`, `as`, `pass`.

Integer and decimal floating-point literals are supported by the initial lexical grammar. Strings use double quotes and support escaped quote, backslash, newline, carriage return and tab. A hash begins a line comment.

Indentation is represented by INDENT and DEDENT tokens. Blank and comment-only lines do not change the indentation stack.

## 3. Initial syntax (illustrative grammar)

```ebnf
module       = { statement } ;
statement    = binding | function | conditional | while_loop
             | return_stmt | expression_stmt ;
binding      = ("let" | "var") identifier [":" type] "=" expression ;
function     = "fn" identifier "(" [parameters] ")" ["->" type] ":" suite ;
parameters   = parameter {"," parameter} ;
parameter    = identifier ":" type ;
conditional  = "if" expression ":" suite ["else" ":" suite] ;
while_loop   = "while" expression ":" suite ;
suite        = NEWLINE INDENT {statement} DEDENT ;
return_stmt  = "return" [expression] ;
```

This grammar is intentionally incomplete and will be expanded by versioned specifications.

## 4. Type-system direction

AETHER is designed as a statically typed language with local type inference. The initial primitive type set is planned to include `bool`, signed and unsigned fixed-width integers, `f32`, `f64`, `char`, `string`, and `void`. Exact conversion, overflow and inference rules require a later specification before implementation.

## 5. Execution model

The language semantics are independent of any host implementation language. The compiler pipeline is planned as source → tokens → AST → typed AST → AETHER IR → target code. The IR and bytecode formats will be specified independently of C++, JavaScript or any other host language.

## 6. Error behavior

Diagnostics must include file, line and column. Invalid indentation, unterminated strings and unknown characters are lexical errors. A compiler must not silently reinterpret invalid source.
