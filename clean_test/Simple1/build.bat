@echo off

echo Compiling C files...

REM 
gcc -c -I. Simple1TokenManager.c -o Simple1TokenManager.o
gcc -c -I. CharStream.c -o CharStream.o
gcc -c -I. Token.c -o Token.o
gcc -c -I. Simple1Parser.c -o Simple1Parser.o
gcc -c -I. main.c -o main.o


REM 
gcc main.o Simple1Parser.o Simple1TokenManager.o CharStream.o Token.o -o main.exe

