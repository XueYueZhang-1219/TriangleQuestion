# 实验四 多态性与虚函数 实验说明

## 一 实验概述

实验类型为综合型实验，学时4，题目为简单几何图形题库系统。目的是理解多态，设计虚函数，掌握基类指针或引用调用虚函数的机制，并正确管理动态创建的派生类对象。本项目在实验三基础上完成，不引入实验五和实验六的功能。

## 二 实验原理

类描述一类对象的属性和操作；对象是具体实例。公有继承描述“是一种”的关系，使正方形题、圆形题等拥有共同的图形题基础。虚函数允许程序通过共同接口调用实际对象的对应实现，因此同样的面积计算请求可以使用不同公式。

纯虚函数在声明末尾使用`= 0`，规定具体类应当提供什么操作。拥有尚未实现的纯虚接口的类是抽象类，不能直接创建完整对象，但可以声明指向它的指针或引用。基类的析构函数声明为virtual，保证通过基类指针delete派生类对象时正确执行析构链。

题库通过固定基类指针数组拥有不同图形题对象，不再维护五组对象数组和额外的类型、位置数组。组合关系由对象的所有权和生命周期决定，而不只取决于成员是否是对象本身。

## 三 实验内容与需求分析

1. 键盘输入1到10道练习题。
2. 随机生成正方形、长方形、圆形、三角形、梯形及其尺寸。
3. 输入各题面积和周长。
4. 计算正确答案，判断每个小问，汇总百分制成绩。
5. 提供题目查看、答题回看、成绩查看与退出菜单。

## 四 类设计

| 类 | 数据和职责 |
| --- | --- |
| ShapeQuestion | 题号、名称、用户答案、作答状态；共享判题，规定三个纯虚接口 |
| SquareQuestion | 边长；面积a*a，周长4*a |
| RectangleQuestion | 长宽；面积长*宽，周长2*(长+宽) |
| CircleQuestion | 半径；面积pi*r*r，周长2*pi*r，pi=3.14159 |
| TriangleQuestion | 三边；海伦公式计算面积，三边和为周长 |
| TrapezoidQuestion | 上下底、高、两腰；面积(上底+下底)*高/2，周长四边和 |
| QuestionBank | 名称、固定基类指针数组、数量；拥有并管理题目对象 |

## 五 按指导书步骤实现

### 第一步 声明需要变化的函数

在实验三，派生类的displayQuestion只是隐藏基类同名函数，不能通过普通基类指针自动选择派生类实现。实验四在ShapeQuestion中增加：

```cpp
virtual double calculateArea() const = 0;
virtual double calculatePerimeter() const = 0;
virtual void displayQuestion() const = 0;
virtual ~ShapeQuestion();
```

面积、周长和具体题面随图形变化，适合成为纯虚接口。图形题基类没有统一的具体公式，因此本项目不提供假定公式。

### 第二步 定义各派生类实现

例如，SquareQuestion实现面积和周长；其他图形实现各自公式。末尾const与基类保持一致。派生类中的virtual可以省略，本工程保留以帮助识别虚函数；未加入override等额外语法要求。

```cpp
double SquareQuestion::calculateArea() const
{
    return side * side;
}
```

ShapeQuestion保留普通成员函数setUserAnswers、isAreaAnswerCorrect和displayAnswerResult等。判断面积答案时调用calculateArea，实际对象决定采用的公式。旧的correctArea、correctPerimeter缓存字段及setCorrectAnswers删除，避免缓存与尺寸不一致。

### 第三步 通过基类指针调用

```cpp
ShapeQuestion* questions[10];
questions[0] = new SquareQuestion(1, 5);
questions[1] = new CircleQuestion(2, 2);
questions[0]->displayQuestion();
questions[1]->displayQuestion();
delete questions[0];
delete questions[1];
```

这是原理片段，实际题库在生成函数中创建对象，在clearQuestions和析构函数中统一释放。new创建实际对象并返回地址，基类指针保留多态。显示、计分、回看不再按图形类型逐项分支。创建阶段仍需判断要创建哪一种对象。

## 六 运行与验证

本机工具链为Visual Studio 18 Community、MSVC v145。运行时选择Debug或Release、x64。详细验证结果见VALIDATION.md。运行截图请在本机生成、作答、回看后自行截取，不能将未运行的示意图当成结果。

成绩计算：答对小问数 / (题目数 * 2) * 100。例：5道题有10个小问，答对8个得80分。未作答计0分；重新作答覆盖原答案；重新生成替换全部题目。

输入检查拒绝越界数量、字母、带多余字符的输入、负答案和非有限数。读取结束时退出，已创建的题目由题库析构释放。

## 七 实验思考

**为什么抽象类能统一接口？** 基类规定所有图形题都有面积、周长和题面操作。题库只需要认识这些操作，具体公式由派生类完成。如果某个具体派生类没有完成所有纯虚接口，它仍是抽象类，不能创建实例。

**为什么使用基类指针或引用？** 它们允许同一种静态类型关联不同动态类型的对象，保留完整派生对象。直接调用具体派生对象的虚函数也合法；本实验使用基类指针或引用，是为了体现统一接口和动态绑定。

**虚函数表是什么？** 常见实现为多态对象保存隐藏的虚表指针，表中有相应虚函数入口，调用时按实际对象找到相应实现。这是常见编译器实现方式，不是C++标准规定必须使用的固定内存布局；作为扩展理解即可。

## 八 结论

实验四在保留实验三业务功能的基础上，用抽象基类、纯虚函数和固定基类指针数组统一管理多种图形题，减少显示、判题和回看中的类型判断。new/delete与虚析构函数配合完成对象生命周期管理。

参考材料：本地JK240110实验指导书实验四；同仓库Experiment 1、Experiment 2、Experiment 3；用户指定最终成品中的Shape.h与QuestionBank.h。语言规则核对：[Microsoft虚函数说明](https://learn.microsoft.com/en-us/cpp/cpp/virtual-functions)、[Microsoft析构函数说明](https://learn.microsoft.com/en-us/cpp/cpp/destructors-cpp)。
