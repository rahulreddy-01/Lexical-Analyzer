# C Lexical Analyzer

## Overview
This is a C-based **Lexical Analyzer** (Tokenizer) that reads a C source file and breaks it down into a sequence of meaningful tokens (Keywords, Identifiers, Constants, Strings, and Operators). It also performs basic **syntax validation**, checking for unclosed comments, invalid identifiers, and mismatched braces/parentheses.

## Features
* **Token Identification:**
    * **Keywords:** Detects standard C keywords (e.g., `int`, `return`, `if`, `while`).
    * **Constants:** Validates Integer (Decimal, Hex, Octal, Binary), Float, Character, and String literals.
    * **Identifiers:** Validates naming conventions (e.g., cannot start with a number).
    * **Operators:** Identifies Arithmetic, Relational, Logical, Bitwise, and Assignment operators.
* **Error Detection:**
    * **Brace Matching:** Tracks and reports mismatched `{ }`, `( )`, and `[ ]`.
    * **Syntax Errors:** Reports missing terminating quotes for strings/chars and invalid numeric formats.
    * **Comment Handling:** Skips both single-line (`//`) and multi-line (`/* ... */`) comments, reporting errors for unterminated blocks.
* **Visual Output:** Uses ANSI color codes (Red for errors, Green/White for tokens) to make the output readable in the terminal.

## Prerequisites
* GCC Compiler (Linux/Windows/macOS)

## How to Compile
Run the following command to compile the source files:

```bash
gcc main.c lex_functions.c -o lex_analyzer
```
## Usage
Run the executable by passing a valid C source file as a command-line argument:
	./lex_analyzer <source_file.c>
Ex :-
	./lex_analyzer input_code.c
## Output Preview
Keyword                  : int
Identifier               : main
Symbol                   : (
Symbol                   : )
Symbol                   : {
Keyword                  : return
Integer Constant         : 0
Symbol                   : ;
Symbol                   : }
