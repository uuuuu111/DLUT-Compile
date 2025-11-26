### 编译原理课程实验 2

修改内容：

- main.java, Option.java 增加了对输出语言为 c 的支持
- LexGenC.java, ParserGenC.java 在 LexGenCpp.java, ParserGenCpp.java 的基础上修改，增加了对 c 语言的支持
- 修改了部分 javacc 的函数，使得能正确处理 c 语言解析器的生成。
- 对 Simple1.jj， Simple2.jj，Simple3.jj 进行了测试，并生成了对应的 c 语言代码存放在 out_test 中。同时制作了测试案例，并进行了编译。
