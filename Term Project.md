**Term Project: Design and Implement Your Own Turkish-Inspired Programming Language**

**Objective**

In this project, you will design a small programming language inspired by Turkish keywords and implement its **lexical analyzer** and **syntax analyzer** using **C or Java**.

The goal of this project is to help you understand:

- formal language definition,
- token design,
- lexical analysis,
- parsing,
- and the relationship between programming language design and implementation.

You are expected to build your project by **modifying and extending the sample code presented in Chapter 4 of the textbook**, rather than writing everything completely from scratch. The project description is based on the previously assigned term project, in which students were asked to modify the lexical analysis and parsing source code from Chapter 4 for their own language design.

**Required Base Material from the Textbook**

You must use the textbook examples in **Robert W. Sebesta, Concepts of Programming Languages, 10th Edition, Chapter 4: Lexical and Syntax Analysis** as the starting point for your implementation.

In particular, you are required to use as your base:

- the **lexical analysis code starting around page 172**, and
- the **recursive-descent parsing code starting around page 182**.

Chapter 4 contains:

- **Lexical Analysis** beginning on page 169, and
- **Recursive-Descent Parsing** beginning on page 181.

The recursive-descent parser example in the book explicitly shows parser functions such as expr() and explains how the parser works together with the lexical analyzer through the lex() function and the global token variable.

**Important Note**

You are **not allowed** to ignore these textbook examples and build an unrelated solution.\
Your project must clearly show that you:

1. started from the textbook code structure,
1. modified it for your own language,
1. extended it where necessary.

**Programming Language Requirement**

You must use **only one** of the following languages for implementation:

- **C**
- **Java**

Projects implemented in any other language will not be accepted.

**Group Size**

You must work in **groups of 3 or 4 students**.

**Project Description**

You will design a small programming language with **Turkish-inspired keywords** and implement a working lexical analyzer and syntax analyzer for it.

Your language does not need to be a full compiler. However, it must be consistent and able to process source files written in your designed language.

Your implementation must read sample source programs and determine whether they are lexically and syntactically valid.


**Minimum Language Features**

Your designed language must include at least the following:

1. **Variable declaration**
1. **Assignment statements**
1. **Arithmetic expressions**
1. **At least one conditional structure**
   1. such as if or if-else
1. **At least one loop structure**
   1. such as for or while
1. **Identifiers and integer literals**
1. **Turkish-inspired reserved keywords**
   1. Support for Turkish characters where appropriate, such as: ç, ğ, ı, ö, ş, ü

**What You Must Do Step by Step**

**Step 1: Study the Textbook Examples**

Carefully study the lexical analyzer example in Chapter 4 around page 172 and the recursive-descent parser example around page 182.

At this stage, you should understand:

- how tokens are recognized,
- how the lexer returns the next token,
- how parser functions call each other,
- how syntax checking is performed.

Do not begin coding before understanding the flow of these examples.

**Step 2: Decide the Design of Your Language**

Choose a name for your language and define its overall style.

You should decide:

- the Turkish-inspired keywords,
- the operators,
- the separators,
- the statement terminators,
- the structure of declarations,
- the syntax of conditions and loops.

Your language should be small, but internally consistent.

**Step 3: Define the Tokens**

Prepare the token categories for your language.

These may include: keyword tokens, identifier tokens, integer literal tokens, assignment operator, arithmetic operators, relational operators, parentheses, braces or block delimiters, semicolons or other separators.

You must also explain how your implementation distinguishes: keywords from identifiers, valid names from invalid names, Turkish-specific letters from unsupported characters.

**Step 4: Write the Grammar in BNF or EBNF**

Define your language grammar clearly in **BNF** or **EBNF**.

Your grammar must include rules for: program structure, declarations, assignment statements, expressions, conditional statements, loop statements.

Your implementation and your grammar must match each other.

**Step 5: Modify the Lexical Analyzer**

Using the textbook lexical analyzer code as your base, modify it for your own language.

At minimum, your modified lexical analyzer should:

- recognize your language’s keywords,
- recognize identifiers,
- recognize integer literals,
- recognize operators and separators,
- ignore white spaces,
- report lexical errors when needed.

You may extend the original code if your language requires additional token categories.

**Step 6: Modify the Recursive-Descent Parser**

Using the textbook recursive-descent parser structure as your base, modify it so that it parses your own grammar.

Your parser must:

- call the lexical analyzer when needed,
- check whether the input follows your grammar,
- print meaningful success or error messages,
- correctly process the structures required in this project.

You may create additional parsing functions depending on your grammar, for example:

- program(), statement(), declaration(), assign(), condition(), loop(), expr(), term(), factor()

**Step 7: Create a Symbol / Lookup Table**

Create a symbol table or lookup table for your language.

It should support the identifiers and keywords of your language, including Turkish-specific letters where required.

You should explain:

- what is stored in the table,
- when an entry is added,
- how keywords and identifiers are distinguished.

**Step 8: Draw State Diagrams**

Draw state diagrams for the important lexical structures of your language.

You must include at least:

- identifier recognition,
- integer literal recognition,
- one conditional structure,
- one loop structure.

These diagrams may be digital or neatly hand-drawn and scanned.

**Step 9: Prepare Sample Programs**

You must prepare **4 valid source code files** written in your language.

These should demonstrate the required features:

- **File 1:** variable declarations and assignments
- **File 2:** arithmetic expressions
- **File 3:** conditional statements
- **File 4:** loop structures

You may combine features, but all required structures must clearly appear across the four files.

**Step 10: Prepare One Invalid Program**

You must also prepare **1 invalid source code file**.

This file should contain a lexical or syntax error to show that your implementation can detect invalid input.

Your program should report the error in a meaningful way.

**Step 11: Test Your Implementation**

Run your lexical analyzer and parser on:

- all 4 valid files,
- and the 1 invalid file.

You must include outputs showing:

- successful processing of valid programs,
- correct error reporting for the invalid program.
-----
**Step 12: Write the Report**

Prepare a report explaining your language design and implementation process.

Your report must include the following sections:

1. **Title Page**
1. **Group Members**
1. **Introduction**
1. **Base Textbook Code Used**
1. **Overview of the Designed Language**
1. **Reserved Keywords and Tokens**
1. **BNF / EBNF Grammar**
1. **Lexical Analyzer Design**
1. **Syntax Analyzer Design**
1. **State Diagrams**
1. **Symbol Table / Lookup Table**
1. **Sample Programs**
1. **Test Results**
1. **Conclusion**

In the section titled **Base Textbook Code Used**, you must clearly explain: which textbook examples you used, what you kept, what you modified, what you added.

**Project Requirements Summary**

Your submission must include all of the following:

1. A programming language design with Turkish-inspired keywords
1. BNF or EBNF grammar
1. A modified lexical analyzer based on the textbook code
1. A modified recursive-descent parser based on the textbook code
1. A symbol / lookup table
1. State diagrams
1. Four valid sample source files
1. One invalid sample source file
1. A project report
1. Source code that compiles and runs in **C or Java**

**Submission Contents**

Submit a single compressed .zip file containing:

- source code files
- project report in PDF
- 4 valid sample source files
- 1 invalid sample source file
- README file
- any additional files needed for compilation and execution

**README File**

Your README file must include:

- project title
- group members and student IDs
- implementation language (**C or Java**)
- how to compile the project
- how to run the project
- which files are valid test files
- which file is the invalid test file

**Important Rules**

- Your code must compile successfully.
- If your code does not compile, the project cannot be properly graded.
- You must use **C or Java only**.
- You must use the **textbook code in Chapter 4 as your base**.
- Your project must clearly show modification and adaptation, not simple copying.
- Your language should be original, but your implementation process must follow the textbook foundation.
- Plagiarism between groups will be treated as academic misconduct.

**Due Date**

**Submission Deadline:** 01.06.2026

-----
**Final Note**

This project is intended to help you connect **programming language theory** with **actual implementation**. Therefore, you are expected not only to design a language, but also to show clearly how the textbook’s lexical analysis and recursive-descent parsing examples were transformed into a working analyzer for your own language.
