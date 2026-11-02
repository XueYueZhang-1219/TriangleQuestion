# 实验五 模板和vector容器的使用

## 实验依据与范围

依据本地《JK240110-面向对象程序设计（C++）-刘畅-实验指导书（001）》实验五及已有实验四完成。从小学数学练习系统最终成品的`vector<Shape*>`题库、push_back、遍历、清空设计中反向提取本阶段功能，沿用自己实验四的类名和多文件结构。增补指导书要求的erase删除，以及菜单9中的emplace_back与对象/指针对比。

保留五种图形、随机出题、面积与周长作答、判题、回看、成绩统计。新增追加一道题、删除当前指定位置、清空题库、模板与两种存储对比。仅运用截至实验五的知识，不加入文件存取、用户登录、排序算法、lambda或智能指针。

## 运行

双击本目录`Experiment5_Vector.sln`，选Debug、x64，生成解决方案，Ctrl+F5运行。本机Visual Studio 18 Community、v145，工程使用C++14、UTF-8。其他电脑若只有VS2022，可将平台工具集改为已安装的v143。

菜单1的1—1000仅是一次输入的保护范围，不是vector固定容量。菜单6可继续追加。主容器的实际容量仍受内存等限制。

## 指导书步骤对应

| 步骤 | 实现位置 | 功能 |
| --- | --- | --- |
| 定义vector并给类型参数 | QuestionBank.h | vector<ShapeQuestion*> |
| 设计增加、删除成员函数 | QuestionBank.cpp | addRandomQuestion、removeQuestion |
| 遍历元素并发挥功能 | displayAllQuestions、displayScore | 显示、答题、计分、多态调用 |
| 清空并回收资源 | clearQuestions及析构函数 | 先逐个delete，再clear |

| 指导书列举的函数 | 代码中的实际应用 |
| --- | --- |
| push_back | 题库追加；演示存已有对象的副本 |
| emplace_back | VectorDemo.h直接构造正方形对象；存入圆形指针 |
| size | 当前题数和泛型数量显示 |
| begin / end | 清理及计分遍历；定位删除位置 |
| erase | 删除指定位置的指针元素 |
| clear | 清空两种演示容器及主题库 |

## 文件

- ShapeQuestion.h/.cpp：实验四的抽象图形基类及五个派生类，原样沿用。
- QuestionBank.h/.cpp：vector题库的增加、删除、清空、练习和成绩。
- VectorDemo.h：短函数模板及对象/指针实际比较，菜单9调用。
- main.cpp：输入检查和菜单。
- STUDY_GUIDE.md：从定义开始的讲解、实验一到五对比、代码解释、答辩提问。
- LAB5_REPORT.md：按指导书组织的实验记录与思考答案。
- VISUAL_STUDIO_GITHUB.md：Visual Studio编译和上传步骤。
- VALIDATION.md：实际验证结果。

新增题有单调递增编号，删除按“当前第几项”操作。题号不是vector下标，删除后题号不改，位置前移。生成全新练习或清空时重置编号。

工程允许空题库，不对空容器解引用或除以0。题库独占new对象且禁止拷贝，避免浅拷贝后的重复释放。这里只实现正常可用内存下的教学流程，不扩展内存分配失败的异常恢复机制。
