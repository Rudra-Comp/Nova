# Nova
Custom interpreter language. First attempt at computer translator.

# About the Language
It is a similar copy to old version Python. 
It uses dynamic data typing by using data objects like :
NovaInt, NovaFloat, NovaList , etc.
Loops and conditionals work similarly.
Only the keyword for functions is changed from : def->func

# How to run
Pass the file to run straight to the Executable 'nova' inside the terminal
For example :
~/.../MyDir $ ./nova test.nova

If the executable is in another directory, run with its path:
~/.../OuterDir $ ./Relativepath/nova test.nova

# First commit 
* Made a Lexer/Tokenizer

test.c opens the file supplied and calls the lexer.
lexer breaks it into tokens like :
NAME, INTEGER, INDENT, B_OP, NL(New line), etc.

Moving from left to right and top to bottom

* Added debug function to print tokens
* Added a test.nova file to test the lexer on