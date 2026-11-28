# Limitations and Constraints

## Supported C Subset
- Only `int` and `char` are supported. No `float`/`double`.
- `long` (32-bit) is currently unsupported.
- Expressions: `+ - * / %`, comparisons `== != < > <= >=`, logical `&& ||`, bitwise `& | ^ ~`, shifts `<< >>`.
- Unary expressions: `+`, `-`, `!`, `~`, `++`, `--`, address-of (`&`), and dereference (`*`) on identifiers.
- Statements: `if/else`, `while`, `for`, `return`, compound blocks.
- Global and local variable declarations are supported.
- Functions: definitions and calls are supported; parameters are passed on the
  stack with an `IX` frame (see calling convention).
- Single-dimension arrays are supported for globals/locals, with array params
  decaying to pointers.
- Array and pointer indexing are supported (8-bit indices).
- String literals are supported for pointer/array initialization and indexing
  (e.g., `"hi"[0]`).

## Not Implemented Yet
- Preprocessor (`#include`, `#define`, macros).
- Multi-dimensional arrays and array initializers (non-string).
- Full C type system: `short`, `long`, floats, structs, unions, enums, typedefs.
- Pointer arithmetic via `+`/`-` (array-style indexing only).
- Ternary, switch, do/while.
- Type checking and semantic analysis.
- Optimizations.

## Memory and I/O
- Static memory pool is fixed (parser uses 0x1700 on target).
- Source input is streaming only (512-byte buffer). No full-file loads.
- File buffer is placed at 0xC300 (512 B).

Codegen checks that scalar locals and parameters fit the Z80 IX displacement
range, including both bytes of a word. Local arrays use 16-bit addressing.
The signed frame-size field can represent up to 32767 bytes. Available stack
space at runtime also depends on program size and active calls.

## Output
- Assembly output is Z80 and intended for Zealasm.
- The output uses `org 0x4000` and a minimal `crt0` stub.
- Program return values are expected in register `A` for 8-bit results and in
  `HL` for 16-bit results (including `int` and pointers). The ZOS exit code is
  8-bit, so `crt0` truncates `main`'s return value to the low byte (`L`) before
  calling `_exit`.

## Input safety bounds

The implemented literal model supports 16-bit decimal/octal/hexadecimal integers
and `u`/`U`, not floating-point or long suffixes. Numeric overflow and malformed
or unterminated tokens are errors. Embedded NUL string literals are unsupported
and rejected; the AST format cannot retain them.

AST depth (including program) is limited to 32; pointer depth to eight; decoded
strings to 95 bytes and identifiers to 31 bytes. Source parser recursion has its
own 32-call expression/unary/statement guard. A plain return can contain at most
28 left-associative binary terms; an unbraced `if`/`else if` ladder can have at
most 27 arms, with surrounding constructs reducing these limits. AST structure
is validated before use. Standalone codegen still requires semantic-validated
input; schema validation is not a substitute for language-level semantic checks.
See TESTING.md for sanitizer and target memory checks.
