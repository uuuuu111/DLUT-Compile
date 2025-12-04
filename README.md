### 编译原理课程实验 2

修改内容：

- main.java, Option.java OtherFilesGenC.java 增加了对输出语言为 c 的支持
- LexGenC.java, ParserGenC.java OtherFilesGenC.java 在 LexGenCpp.java, ParserGenCpp.java 的基础上修改，增加了对 c 语言的支持
- 修改了部分 javacc 的函数，使得能正确处理 c 语言解析器的生成。
- 对 Simple1.jj， Simple2.jj，Simple3.jj 进行了测试，并生成了对应的 c 语言代码存放在 clean_test 中。同时制作了测试案例，并进行了编译。

复现：

1. 进入项目根目录，执行 `mvn compile` 进行编译
2. 分别生成 Simple1.jj， Simple2.jj，Simple3.jj 的编译器：
   - `java -cp target/classes org.javacc.parser.Main -OUTPUT_LANGUAGE=c -OUTPUT_DIRECTORY=clean_test/Simple1 examples/SimpleExamples/Simple1.jj`
   - `java -cp target/classes org.javacc.parser.Main -OUTPUT_LANGUAGE=c -OUTPUT_DIRECTORY=clean_test/Simple2 examples/SimpleExamples/Simple2.jj`
   - `java -cp target/classes org.javacc.parser.Main -OUTPUT_LANGUAGE=c -OUTPUT_DIRECTORY=clean_test/Simple3 examples/SimpleExamples/Simple3.jj`
3. 在 clean_test/Simple1、clean_test/Simple2、clean_test/Simple3 下的 main.c 中写了用来测试编译器的测试代码。进入 clean_test/Simple1、clean_test/Simple2、clean_test/Simple3 目录，使用 build.bat 调用 gcc 进行编译。
4. 编译成功后，运行生成的 main.exe 文件进行测试。

our_test 中存放了本地编生成好的编译器以及编译完成的测试用例。
