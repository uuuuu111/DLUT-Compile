@echo off

echo Compiling C files...

REM 
gcc -c -I. Simple2TokenManager.c -o Simple2TokenManager.o
gcc -c -I. CharStream.c -o CharStream.o
gcc -c -I. Token.c -o Token.o
gcc -c -I. Simple2Parser.c -o Simple2Parser.o
gcc -c -I. main.c -o main.o


REM 
gcc main.o Simple2Parser.o Simple2TokenManager.o CharStream.o Token.o -o main.exe

