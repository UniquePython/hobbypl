# Language Semantics Specification

## 1. Identity & Philosophy

- Statically typed.
- Compiled to a custom bytecode format, executed by a custom virtual machine (VM).
- Compilation pipeline: source → tokens → AST → type-checked AST → bytecode → VM execution.
- Memory management: automatic reference counting (RC).
- Cycle collection: not yet decided (deferred to composite/user-defined types phase).

## 2. Lexical Structure

- Source character set: ASCII only.
- Comments: single-line only, introduced by `#`, running to end of line. No block comments.
- Whitespace (spaces, tabs, newlines) is not significant; used only to separate tokens.
- Statements are terminated by `;`.
- Blocks are delimited by `{` and `}`.
- Control-flow statement bodies must always be delimited blocks (`{ }`); a single bare statement in place of a block is not permitted.
- Identifiers: `[a-zA-Z][a-zA-Z0-9]*`. Must start with a letter. No underscores permitted in identifiers.
- Identifiers are case-sensitive.
- Integer literals: decimal form only (e.g. `123`, `0`). No hexadecimal, binary, or octal forms. No digit-group separators.
- Boolean literals: `true`, `false`.
- v1 exclusions (deliberate): no floating-point type or literals; no character type or literals; no string/text type or literals. v1 has no built-in textual data type.

## 3. Core Type System (v1 base)

- Integer type: single fixed-width type `i32`, 32-bit signed. No other integer widths or unsigned variants in v1.
- Integer arithmetic overflow: checked. Any operation producing a result outside the `i32` range triggers a runtime error.
- Boolean type: `bool`, distinct type with exactly two values (`true`, `false`). No implicit conversion between `bool` and `i32`.
- Unit type: `unit`, a first-class type with exactly one value. The token `unit` denotes the type when used in type position and the value when used in expression position, disambiguated by grammatical position.
- v1 base types: `i32`, `bool`, `unit`.

## 4. Expressions

- Arithmetic operators (on `i32`, result `i32`): binary `+`, `-`, `*`, `/`, `%`; unary `-`.
- Integer division (`/`) truncates toward zero.
- Division by zero and modulo by zero are runtime errors.
- Equality operators `==`, `!=`: valid on two operands of the same type, where that type is `i32` or `bool`. Result is `bool`.
- Ordering operators `<`, `>`, `<=`, `>=`: valid only on `i32` operands. Result is `bool`.
- Logical operators (on `bool`, result `bool`): binary `&&`, `||` (both short-circuiting); unary `!`.
- No unary `+` operator.
- Parenthesized grouping `( expr )` is supported and binds tightest.
- Operator precedence, highest to lowest:
  1. Unary `-`, `!`
  2. `*`, `/`, `%`
  3. binary `+`, `-`
  4. `<`, `>`, `<=`, `>=`
  5. `==`, `!=`
  6. `&&`
  7. `||`
- All binary operators are left-associative.

## 5. Variable Bindings & Mutability

- Variable declaration form: `let` followed by a mandatory modifier, `const` (immutable) or `mut` (mutable). There is no bare `let` form.
- `let const`: binding may not be reassigned after initialization.
- `let mut`: binding may be reassigned after initialization.
- Type annotation is mandatory on every variable declaration.
- An initializer is mandatory on every variable declaration (no declaration without an initializer expression).
- `uninit` is a literal usable as the initializer expression for a declaration of any type; it denotes the absence of a real value.
- `uninit` has no runtime representation; it is a compile-time-only definite-assignment marker.
- Reading a variable that is not statically guaranteed to hold a real (non-`uninit`) value at that point in the program is a compile-time error.
- Full control-flow-sensitive definite-assignment analysis governs when a variable is considered definitely initialized; its rules are defined alongside control flow (see Statements & Control Flow).
- `uninit` may be used as the initializer for both `let mut` and `let const` declarations.
- Assignment (`x = expr`) is an expression, not merely a statement. It evaluates to `unit`.
- Assignment is right-associative and has lower precedence than all other operators.
- The left-hand side of assignment is restricted to a plain identifier in v1.
- Assigning to a `let const` binding is a compile-time error.
- Scoping is lexical and block-structured: each `{ }` block introduces a new scope; a binding declared within a block is visible only within that block and its nested blocks.
- Shadowing is allowed: a declaration may reuse the name of a binding visible in an enclosing scope, introducing a new distinct binding for the remainder of the inner scope.

## 6. Statements & Control Flow

- Statement forms: variable declaration, expression statement, block, `if`/`else` expression statement, `when` statement, `while` expression statement, `break`/`continue` expression statements, (`return` deferred to Functions phase).
- Blocks are expressions. A block's value is the value of its final contained expression if that expression has no trailing `;`; otherwise (including an empty block) the block's value is `unit`. This rule applies uniformly to every block in the language (function bodies, `if`/`else` branches, loop bodies, bare blocks), with no positional exceptions.
- An expression used as a statement is followed by `;`, except optionally the final expression in a block, which if written without a trailing `;` becomes the block's tail/value.
- `if (cond) { ... } else { ... }` is an expression. `else` is always mandatory; there is no `if` form without `else`.
- Both branches of an `if`/`else` must produce the same type; that type is the type of the `if`/`else` expression. This rule is uniform regardless of where the `if`/`else` is used (including as a bare expression statement).
- `else if` chaining is supported directly (an `else` may be followed immediately by another `if` instead of a block).
- `when (cond) { body }` is a statement-only construct with no `else` form. Its body block is required to be `unit`-typed (compile-time error otherwise). `when` itself evaluates to `unit`.
- v1 has exactly one loop form: `while (cond) { body }`. No C-style `for` and no range/iterator-based `for` in v1.
- `while` is an expression (not statement-only), joining `if` in `primary expression`.
- `while`'s condition must be `bool`; no implicit conversion between `bool` and `i32`.
- `while`'s body must be a delimited block, per the general rule that control-flow statement bodies must always be blocks.
- `while`'s body block's type must be `unit`; the `while` expression itself is typed `unit`.
- `break` and `continue` are expressions (not statements), each legal only lexically within an enclosing `while`'s body (compile-time error otherwise).
- `break` and `continue` target the innermost lexically-enclosing `while` loop; v1 has no loop labels.
- `break` and `continue` carry no value.
- `break` and `continue` each have the internal type `never`.
- `never` is not a `type name` and cannot appear in a type annotation; it is produced only by `break` and `continue` expressions.
- Coercion rule: wherever two or more expressions' types are required to match (e.g. `if`/`else` branches), or an expression's type is required to equal a specific expected type (e.g. `while` body, `when` body), an expression of type `never` satisfies that requirement regardless of what the other type(s) involved are.

## 7. Functions

- Function declaration form: `fn` name `(` parameter list `)` `:` return type, followed by a block expression body.
- A return type annotation is mandatory on every function declaration; there is no omittable/defaulted-to-`unit` shorthand.
- Each parameter requires a mandatory mutability modifier (`const` or `mut`), identical in form to variable declarations: no asymmetry between parameter declarations and `let` declarations.
- `mut` on a parameter permits reassigning that parameter within the function body; `const` forbids it.
- Zero-parameter functions are permitted (empty parameter list).
- A trailing comma after the last parameter in a parameter list is permitted.
- Function declarations are top-level only in v1; nested function declarations (inside another function's body or any block) are not permitted. Whether nesting is ever permitted, and its closure/capture semantics if so, is an open question deferred to the Modules/program structure phase.
- The function body is a plain block expression; no separate function-body grammar construct.
- A function's result is produced either by its body block's tail expression (no trailing `;`) or by a `return` expression; the body block's tail-expression type (or `unit`, if the block has no tail expression) must match the function's declared return type, via the same type-matching rule used for `while`/`when` bodies (see Statements & Control Flow), with the expected type being the function's declared return type rather than `unit`.
- `return` is an expression (not a statement), structurally parallel to `break`/`continue`: legal only lexically within an enclosing function body (compile-time error otherwise), and of internal type `never`, subject to the same coercion rule (see Statements & Control Flow).
- Unlike `break`/`continue`, `return` is value-carrying: `return expr` is mandatory in form (an operand is required; there is no bare `return;`), and `expr`'s type must match the enclosing function's declared return type. A `unit`-returning function must write `return unit;` explicitly; there is no shorthand.
- `return expr`'s own expression type is `never` (it never itself evaluates to `expr`'s value in place; control transfers out of the function), while `expr`'s value is what is propagated out as the function's result.
- A function call is an expression: `identifier ( argument list )`, joining `primary expression`.
- A trailing comma after the last argument in an argument list is permitted.
- The number of arguments in a call must exactly match the called function's declared parameter count; there are no variadic functions and no default parameter values.
- Each argument's type must match the corresponding parameter's declared type positionally (subject to the general `never`-coercion rule).
- All parameters are passed by reference, both `const` and `mut` alike: a parameter is an alias to the caller-side storage supplied as its argument, not a copy.
- A `const` parameter is a non-reassignable (read-only) alias: the callee cannot write through it, consistent with `const`'s existing meaning for `let` bindings.
- A `mut` parameter is a reassignable alias: the callee may write through it, and such a write is visible to the caller after the call returns (i.e. mutation through a `mut` parameter aliases and mutates the caller's original storage).
- Because every parameter aliases caller-side storage, the argument expression supplied for every parameter (`const` or `mut` alike) must be a plain identifier naming an existing, already-declared variable; arbitrary non-identifier expressions (literals, computed expressions, call results, etc.) are not permitted as arguments.
- Passing the same identifier as the argument for more than one `mut` parameter in the same call is permitted (no aliasing-collision check in v1); any resulting aliasing hazard is the programmer's responsibility.
- Top-level function declarations are all mutually visible to each other regardless of textual declaration order. Direct recursion and mutual recursion are both permitted without forward declarations.

## 8. Composite Types

- v1 exclusion (deliberate): no composite types of any kind. No arrays, no slices, no structs/records, no tuples.
- v1 base types (`i32`, `bool`, `unit`) remain the complete set of types in v1; there is no mechanism for defining new types.
## 9. User-Defined Types

- v1 exclusion (deliberate): no user-defined types of any kind (no struct/enum/class declarations, no methods, no type aliases). This follows directly from the absence of composite types: there is nothing to define new types out of, and no aggregate to attach behavior to.

## 10. Modules / Program Structure

- v1 is single-file only: a program is exactly one source file. There is no multi-file compilation story, no `import`/`module`/`use` syntax, and no namespacing.
- A program's top level is a sequence of zero or more function declarations; function declarations are the only top-level item kind in v1.
- Function declarations are top-level only in v1, permanently: a `function declaration` is never a `statement`, and nested function declarations (inside another function's body or any block) are not permitted. (Closes the open question from Functions.)
- A program must contain exactly one function named `main`, with signature `fn main(): unit { ... }` (zero parameters, return type `unit`). A program missing a `main` function is a compile-time error.
- `main` is the designated entry point: program execution begins by calling `main`.

## 11. Error Handling Model

- v1 has no recoverable error-handling mechanism: no sum/`Result`-like type, no exceptions, no `try`/`catch`, no panic-with-handler concept. This follows from the absence of composite/user-defined/generic types.
- Every runtime error (integer overflow, division by zero, modulo by zero) is an unconditional, unrecoverable program-terminating trap. Operational behavior of the trap beyond "execution halts" is unspecified in v1.
- A real recoverable-error model (likely `Result`-based) is deferred until composite and/or generic types exist, post-v1.

## 12. Standard Library Surface (v1)

- v1 exclusion (deliberate): no standard library, no I/O of any kind (no print, no read, nothing). The language has no built-in means of producing or consuming output.
- A v1 program's observable behavior (if any) is entirely external to the language — a matter of VM/tooling inspection, not something expressible within the language itself. This is out of scope for this specification.
