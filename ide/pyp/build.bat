@echo off
echo Building parser and lexer...

flex lexer.l
if errorlevel 1 (
    echo Flex failed!
    pause
    exit /b 1
)

yacc -d parser.y
if errorlevel 1 (
    echo Bison failed!
    exit /b 1
)

@REM gcc parser.tab.c lex.yy.c interpreter.c semantics.c symboltable.c -o pyp.exe
gcc parser.tab.c lex.yy.c interpreter.c codegen.c error.c symboltable.c semantics.c -o pyp.exe
if errorlevel 1 (
    echo Compilation failed!
    exit /b 1
)

echo.
echo Build successful! Executable: pyp.exe
exit /b 1

flex lexer.l
bison -d parser.y
gcc parser.tab.c lex.yy.c interpreter.c codegen.c symboltable.c semantics.c -o pyp.exe
Write to John Napoleon Cortes


