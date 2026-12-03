#ifndef VECTOR_DEMO_H
#define VECTOR_DEMO_H
#include "ShapeQuestion.h"
#include <iostream>
#include <vector>
// 简单函数模板；定义放在头文件，使调用处能看到并生成相应版本。
template <class T>
void displayVectorSize(const std::vector<T>& items)
{
    std::cout << "容器元素个数：" << items.size() << "\n";
}
inline void demonstrateVectorStorage()
{
    std::cout << "\n一、存对象：vector<SquareQuestion>\n";
    std::vector<SquareQuestion> objects;
    SquareQuestion square(101, 3);
    objects.push_back(square);    //把已经存在的 square 复制到容器末尾。
    objects.emplace_back(102, 4); // 把构造参数交给容器，在末尾直接构造对象
    square.setQuestion(101, 9);
    displayVectorSize(objects);   // T = SquareQuestion。
    for (std::vector<SquareQuestion>::const_iterator it = objects.begin();
         it != objects.end(); ++it)
        std::cout << "容器内正方形面积：" << it->calculateArea() << "\n";
    std::cout << "原square面积：" << square.calculateArea() << "\n";
    objects.clear(); // 自动析构对象元素，不需要手动delete。
    displayVectorSize(objects);
    std::cout << "\n二、存指针：vector<ShapeQuestion*>\n";
    std::vector<ShapeQuestion*> pointers;
    ShapeQuestion* p = new SquareQuestion(201, 3);
    pointers.push_back(p);//把地址复制一份放进容器
    pointers.emplace_back(new CircleQuestion(202, 2));
    // 这里emplace_back构造的是指针元素；图形对象仍由new创建。
    p->setUserAnswers(9, 12);//p 与容器中保存的指针指向同一个对象。通过 p 修改答案后，再通过容器访问，可以看到同一份答案状态。
    displayVectorSize(pointers);  // T = ShapeQuestion*。
    for (std::vector<ShapeQuestion*>::iterator it = pointers.begin();
         it != pointers.end(); ++it)
    {
        (*it)->displayQuestion();//*it 取出这一格里存的值。这个值的类型是 ShapeQuestion*;通过这个指针调用题目的显示函数。
        (*it)->displayAnswerResult();
        delete *it;
    }
    pointers.clear(); // p也已失效，不能再次使用或delete。
    displayVectorSize(pointers);
}
#endif
