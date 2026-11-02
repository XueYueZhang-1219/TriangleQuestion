# 实验五实验记录

## 1. 实验名称与目的

实验五：模板和vector容器的使用。理解模板把类型作为参数的含义，使用vector组织管理多个对象，实现增加、删除、遍历与清空，并比较存对象和存对象指针的区别。

## 2. 环境与已有基础

Windows；Visual Studio 18 Community；MSVC v145；x64；C++14。以实验四多态图形题库为基础，保留ShapeQuestion及五个派生类。参考最终成品题库中的vector指针存储和资源清理方式，仅提取本阶段功能。

## 3. 实验原理

vector是标准库的序列容器类模板。通过元素类型参数可得到不同的容器类型。本题使用vector<ShapeQuestion*>统一保存基类指针，借助实验四的虚函数机制调用实际图形的显示、面积和周长函数。

vector管理自身的元素和内部存储；原始指针元素所指向的动态对象由题库负责释放。delete和erase、clear承担不同职责，必须分别处理。

## 4. 设计及步骤

1. 在QuestionBank.h引入vector，将固定数组与questionCount替换为vector<ShapeQuestion*>；size返回实际题数。
2. addRandomQuestion依据随机类型new一个派生类对象，用push_back加入末尾。generateRandomQuestions先清空，再循环追加。
3. removeQuestion检查位置，用begin加偏移获得迭代器，先delete对象，再erase移除指针元素。
4. 显示和作答按下标访问，成绩统计和清理按begin/end遍历。成绩根据当前剩余题目重算。
5. clearQuestions逐个释放题目，再clear；析构函数调用同一清理函数。
6. VectorDemo.h用vector<SquareQuestion>与vector<ShapeQuestion*>实际比较，并通过emplace_back和短函数模板演示类型参数。
7. 多文件组织：声明、实现、main分开；模板定义置于头文件中。

## 5. 功能结果与操作

程序保留随机练习、答案判断、回看与成绩；菜单6追加，7删除当前指定位置，8清空，9比较两种存储。

对象演示的可复现结果：容器内两道正方形面积9与16，原正方形修改后面积81，清空后容器元素数0。指针演示中正方形和圆形经同一基类指针接口显示不同题面，设置正方形答案后容器能够显示同一对象的作答状态。

生成3题删除第2项后，原题目3变为当前第2项，但题号仍为3。追加后新编号为4。这个设计区分位置与身份，防止把题号误当下标。

实际编译和自动验证结果见VALIDATION.md。答辩时请自己运行并保留本人的操作截图；本文不虚构手动操作经历。

## 6. 实验思考一：vector里放对象与放指针有什么区别

存对象时，vector元素就是具体对象，本例push_back已有正方形得到独立副本，修改原对象不影响副本；erase与clear会析构对象元素，不应手动delete这些元素。

存指针时，vector元素是地址，复制地址不会复制所指对象。经同一地址访问的是同一个对象。erase和clear只移除指针元素，不会自动delete动态分配的题目。因此题库要先释放所指对象，再移除指针。

指针不一定都需要delete：只有本例由new创建且由题库负责的对象才由题库释放，不能delete指向局部对象的指针。本项目用明确的独占规则避免重复释放。

## 7. 实验思考二：基类与派生类能否放在同一vector下组织

一个vector的元素类型固定，但可以用vector<ShapeQuestion*>保存基类指针，不同元素指向不同派生类对象；配合虚函数实现多态。抽象基类ShapeQuestion不能按值实例化，因此不能用vector<ShapeQuestion>直接保存这些对象。即使基类非抽象，按基类值存放派生对象也会产生对象切片。

## 8. 重点认识

模板负责复用不同类型下的相似代码，多态负责统一接口下的不同行为。vector改善容量和增删管理，却不会自动解决原始指针所有权。begin指向首元素，end是末尾之后；删除或扩容后应注意迭代器失效。

## 9. 依据

- 本地实验指导书实验五“模板和vector容器的使用”，实验内容、步骤、要求与两道思考题。
- 原成品QuestionBank.h中的vector<Shape*>、push_back、clearQuestions与遍历；本次不采用其中的登录、文件流与排序。
- 本地实验四ShapeQuestion与QuestionBank代码。
- [Microsoft vector类参考](https://learn.microsoft.com/zh-cn/cpp/standard-library/vector-class)。
