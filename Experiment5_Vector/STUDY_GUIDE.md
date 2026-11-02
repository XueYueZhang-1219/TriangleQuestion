# 实验五：从零理解模板与vector

阅读顺序：先读第1—4节，再运行菜单9，最后对着QuestionBank.cpp解释增删清空。不要只背术语，要能解释每行代码管理的是什么。

## 1. 这一次究竟学什么

模板（template）：把类型也当作参数，让相同结构的代码适用于不同类型。普通函数的参数可以是3、4这类数值；模板的参数可以是int、SquareQuestion这类类型。

容器（container）：组织和管理多个元素的工具。vector是标准库提供的类模板，特点是按顺序保存同一种类型的元素，数量可以动态变化。它不是无限容量，仍受可用内存等条件限制。

`std::vector<int>`是由vector类模板指定int类型后得到的具体类型；`std::vector<int> numbers;`中的numbers才是一个容器对象。`#include <vector>`引入声明；`std::`表示标准库命名空间；尖括号给出元素类型。

本实验的主容器是：

```cpp
std::vector<ShapeQuestion*> questions;
```

读作：“名叫questions的vector对象，里面每个元素都是ShapeQuestion指针。”容器中的元素类型始终相同。不同的是这些指针所指向的实际对象，可以是正方形、圆形等。

## 2. 实验一到五怎样一步一步长出来

| 实验 | 要解决的问题 | 你已有代码的实际做法 | 一句话理解 |
| --- | --- | --- | --- |
| 一：类与对象 | 如何表示一道三角形题 | TriangleQuestion封装三边与计算行为 | 先做出一种题 |
| 二：组合与依赖 | 如何管理多道三角形题 | QuestionBank包含固定对象数组；引用参数使用题目对象 | 把题放进题库 |
| 三：继承与派生 | 如何复用五种图形的共同数据和操作 | ShapeQuestion基类；五个派生类；题库分类型保存固定数组 | 提取共同点，保留各自尺寸 |
| 四：多态与虚函数 | 如何用统一接口处理不同图形 | 抽象基类、纯虚函数、ShapeQuestion*固定数组 | 同一调用执行不同图形行为 |
| 五：模板与vector | 如何灵活增删题目 | vector<ShapeQuestion*>代替固定指针数组 | 让管理题目的容器按需要变化 |

实验五没有替换实验四的多态。模板解决“可复用的容器代码”，多态解决“统一处理不同图形行为”。两者配合使用。

## 3. 与实验四逐行比较

实验四QuestionBank.h：

```cpp
static const int MAX_QUESTIONS = 10;
ShapeQuestion* questions[MAX_QUESTIONS];
int questionCount;
```

实验五：

```cpp
std::vector<ShapeQuestion*> questions;
int nextQuestionId;
```

删除固定上限和人工维护的数量。当前数量直接取`questions.size()`。`nextQuestionId`只分配新编号，不表示当前数量；删除题目不会让已有题目改编号。

实验四构造函数要把10个指针初始化为0；实验五默认构造的vector就是空的，不用手动填0。

实验四新增：`questions[i] = new SquareQuestion(...);`并增加questionCount；实验五先创建对象，再`questions.push_back(question);`，容器自动增加一个元素。

图形类ShapeQuestion.h/.cpp沿用实验四。变化集中在题库和菜单，方便你说明“为什么改、改在哪里”。

## 4. 增加一道题：对象、指针、容器分三步

```cpp
ShapeQuestion* question = new SquareQuestion(1, 3);
questions.push_back(question);
```

第一行：在动态存储区创建一个边长3的正方形对象，返回地址，保存到基类指针question。基类指针可以指向公有派生类对象。

第二行：把这个地址复制到vector末尾。容器没有复制整个正方形对象，也没有重新创建一个正方形。局部指针变量离开函数后，题目对象仍存在，题库中的指针仍能找到它。

`questions[0]->calculateArea()`先取出第一个指针，再通过虚函数调用实际正方形的面积公式，得到9。这就是实验四已经学过的动态多态。

追加不清空旧题，因此旧题的答案保留。生成新练习则先清空，再反复调用追加函数。

## 5. 迭代器：怎样走遍容器

迭代器是定位容器元素并在元素间移动的工具，可以先把它想成书签；它不等于题目对象本身。

```cpp
std::vector<ShapeQuestion*>::iterator it = questions.begin();
```

`begin()`定位第一个元素；空容器的begin与end相等。`end()`是最后一个元素之后的位置，不能解引用，不是最后一个元素。

```cpp
for (std::vector<ShapeQuestion*>::iterator it = questions.begin();
     it != questions.end(); ++it)
{
    (*it)->displayQuestion();
}
```

`it`是迭代器；`*it`是元素，也就是ShapeQuestion*指针；`(*it)->displayQuestion()`是让该指针指向的图形显示题目。`++it`定位下一个元素。

只读成员函数使用const_iterator，表示不能通过它修改容器内的指针元素。但它并不把所指对象自动变成const对象；本项目只读遍历调用的是const成员函数。

## 6. 删除题目：为什么delete与erase都要写

```cpp
bool QuestionBank::removeQuestion(int position)
{
    if (position < 1 || position > getQuestionCount()) return false;
    std::vector<ShapeQuestion*>::iterator it = questions.begin() + (position - 1);
    delete *it;
    questions.erase(it);
    return true;
}
```

逐行讲：先检查位置合法。用户说第1项，对应容器下标0，所以减1。`delete *it`销毁实际题目，`erase(it)`移除保存地址的那个容器元素，后面元素自动前移。

如果只erase，地址丢失而题目仍占内存，形成内存泄漏。如果只delete，容器还留着失效地址，后续访问或再次删除会出错。因此先delete，再erase，之后不要再用旧it。

`erase`返回被删位置之后元素的新迭代器；删除末尾时返回end。本函数不继续遍历，所以不用接收返回值。如果在循环中按条件删除，应该用`it = questions.erase(it)`接续，不能拿失效it继续++。

练习：生成3题，删除当前第2项。剩下“当前第1项：题目1”“当前第2项：题目3”。再追加，新题编号是4。菜单删除按当前位置，不按题号查找。

## 7. 清空与析构

```cpp
for (std::vector<ShapeQuestion*>::iterator it = questions.begin();
     it != questions.end(); ++it)
    delete *it;
questions.clear();
```

循环释放所有动态题目，clear移除所有指针元素。执行后size为0，但clear通常保留vector已申请的容量，不保证把容器的缓冲区立刻归还。QuestionBank对象最终析构时，vector成员会析构并释放其内部存储。

基类析构函数必须是virtual，因为实际销毁对象时使用的是ShapeQuestion*。否则通过基类指针删除派生对象会导致未定义行为。

main中bank是局部对象。退出main或输入结束导致return时，bank析构，调用clearQuestions，最后vector成员自动析构。反复清空空题库是安全的。

题库不允许拷贝，沿用实验四的私有拷贝构造和赋值声明。否则两个vector复制出相同的地址，两个题库析构时可能重复delete。这不是vector故障，是拥有原始指针资源时必须考虑的所有权问题。

## 8. 存对象和存对象指针：运行菜单9亲眼观察

| 比较项 | vector<SquareQuestion> | vector<ShapeQuestion*> |
| --- | --- | --- |
| 元素是什么 | 正方形对象 | 图形对象的地址 |
| push_back已有对象/指针 | 复制已有对象（本例） | 复制地址 |
| 原square改边长 | 容器副本不跟着改 | 经同一地址修改对象，各访问路径看到同一对象 |
| 调用方式 | objects[i].calculateArea() | pointers[i]->calculateArea() |
| 能组织五种图形吗 | 本类型只存正方形 | 基类指针可指向五种派生对象 |
| clear做什么 | 析构对象元素 | 移除指针元素，不delete所指对象 |
| 本例资源管理 | 不手动delete容器中的对象 | 先delete所有new对象，再clear |

菜单9的第一部分：先把边长3的square复制进容器，再用emplace_back直接构造边长4的对象。原square随后改成边长9。容器输出面积9、16，原对象面积81，证明副本独立。

第二部分：容器存new正方形和new圆形的地址。通过原指针设置正方形答案，再通过容器指针显示，能够看到同一对象的答案状态；圆形仍未答。最后逐个delete再clear。

不能写`vector<ShapeQuestion>`，因为ShapeQuestion含纯虚函数，是抽象类，不能建立这种对象元素。即使基类不是抽象类，把派生对象按值存入基类容器也会切掉派生部分，称为对象切片，不能保留所需的派生类多态行为。

## 9. push_back与emplace_back怎么解释

```cpp
SquareQuestion square(101, 3);
objects.push_back(square);
objects.emplace_back(102, 4);
```

push_back这行把现有square复制进容器；emplace_back这行用题号和边长调用构造函数，在容器中直接构造正方形对象。两者均能追加元素。emplace_back自C++11可用，本工程采用C++14。

```cpp
pointers.emplace_back(new CircleQuestion(202, 2));
```

这一行的容器元素是指针；CircleQuestion仍由new创建，emplace_back只在容器末尾构造指针元素。不能说它自动替你管理了圆形对象，也不能笼统说emplace_back永远更快。

## 10. 本实验怎样体现模板

第一处：标准库类模板vector。指定`SquareQuestion`和`ShapeQuestion*`会得到不同的容器类型，编译器按类型生成对应代码。

第二处：VectorDemo.h中的简单函数模板：

```cpp
template <class T>
void displayVectorSize(const std::vector<T>& items)
{
    std::cout << "容器元素个数：" << items.size() << "\n";
}
```

T是类型占位符。调用`displayVectorSize(objects)`时推导为SquareQuestion；调用`displayVectorSize(pointers)`时推导为ShapeQuestion*。`const &`表示只读引用，避免复制整个容器。

模板的类型选择在编译时完成；通过虚函数选择实际图形行为则发生在运行时。指导书没有要求重写一个完整容器模板，所以只加这个短小的模板函数帮助理解，不另建复杂泛型题库。

## 11. 老师可能问什么

1. 为什么不用实验四的数组？固定数组要预先定容量并手动维护数量；vector能够增删，size直接提供实际数量，erase负责移动后续元素。
2. vector能同时装不同类型吗？一个vector的元素类型固定。本实验所有元素都是ShapeQuestion*，只是所指对象类型不同。
3. end指向什么？最后一个元素之后的位置，不能解引用。
4. delete后为何还erase？一个销毁题目对象，一个移除保存地址的容器元素。
5. clear后题目会自动释放吗？存对象时对象元素会析构；存原始指针时不会自动delete所指对象。
6. 为什么是虚析构？保证通过基类指针销毁派生对象时正确析构。
7. vector扩容会影响什么？指向容器元素的迭代器、引用、指针可能失效；本例new在容器外创建的图形对象地址不会仅因容器扩容而改变。不要把“指针元素的位置”和“所指图形的位置”混淆。
8. 删除后成绩如何计算？遍历当前剩余题目重新统计，分母为当前题数乘2，追加未答题也计入分母。
9. size与capacity一样吗？size是当前元素数；capacity是当前存储最多可容纳而无需重新分配的元素数。创建空vector不会预先生成10道题。
10. 实验五有没有用实验六的知识？没有文件流和存盘功能；cin/cout是之前已经使用的控制台交互。退出后本次练习不会保存。

## 12. 推荐答辩开场（理解后用自己的话说）

“我的项目是小学数学图形练习题库。实验一封装三角形，实验二组织多道题，实验三通过继承增加多种图形，实验四用基类指针和虚函数统一调用。实验五在这些基础上，用vector<ShapeQuestion*>替代固定指针数组，提供追加、删除、遍历和清空。容器统一保存基类指针，多态仍由虚函数实现。因为我存的是new创建对象的原始指针，所以删除时先delete再erase，清空时先逐个delete再clear。另有菜单9，用实际输出比较存对象与存指针，并演示一个简单函数模板。”

## 13. 上机演示与断点

1. 先选9：观察9、16、81，以及两种容器清空后的数量0。
2. 选1生成12题：证明已超出实验四的10题数组上限。
3. 选6追加：数量13。
4. 选7删除第2项：数量12，位置移动，题号保留。
5. 选1重新生成2题，选2作答，再看4和5。
6. 选8清空，再选5，显示提示而不会除以0。
7. 选6重新追加，再选0，触发析构清理。

修复本机调试组件并启用PDB后（见VISUAL_STUDIO_GITHUB.md），可以用F9在push_back、delete *it、erase、clear处设断点，F10逐过程，观察questions.size()与nextQuestionId。当前交付配置用于Ctrl+F5运行，不承诺直接支持源码断点。

学习资料：[Microsoft vector文档](https://learn.microsoft.com/zh-cn/cpp/standard-library/vector-class)。指导书使用“end指向末尾元素”的表述，编码时应准确理解为末尾之后的位置。

