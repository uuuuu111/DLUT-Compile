@echo off

echo Compiling C files...

REM 
gcc -c -I. Simple3TokenManager.c -o Simple3TokenManager.o
gcc -c -I. CharStream.c -o CharStream.o
gcc -c -I. Token.c -o Token.o
gcc -c -I. Simple3Parser.c -o Simple3Parser.o
gcc -c -I. main.c -o main.o


REM 
gcc main.o Simple3Parser.o Simple3TokenManager.o CharStream.o Token.o -o main.exe

