#include "QuestionBank.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

// 普通辅助函数：只做控制台输入检查，不涉及模板或文件流。
void discardInputLine()
{
    char ch;
    while (std::cin.get(ch) && ch != '\n') {}
}
bool readInteger(const char* prompt, int minimum, int maximum, int& value)
{
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)
        {
            bool wholeLine = true;
            char ch;
            while (std::cin.get(ch) && ch != '\n')
                if (ch != ' ' && ch != '\t' && ch != '\r') wholeLine = false;
            if (wholeLine && value >= minimum && value <= maximum) return true;
        }
        else
        {
            if (std::cin.eof()) return false;
            std::cin.clear();
            discardInputLine();
        }
        if (std::cin.eof()) return false;
        std::cout << "请输入指定范围内的整数，每行只输入一个数字。\n";
    }
}
bool readAnswer(const char* prompt, double& value)
{
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)
        {
            bool wholeLine = true;
            char ch;
            while (std::cin.get(ch) && ch != '\n')
                if (ch != ' ' && ch != '\t' && ch != '\r') wholeLine = false;
            if (wholeLine && std::isfinite(value) && value >= 0) return true;
        }
        else
        {
            if (std::cin.eof()) return false;
            std::cin.clear();
            discardInputLine();
        }
        if (std::cin.eof()) return false;
        std::cout << "请输入一个不小于0的有限数字，例如6或12.50。\n";
    }
}
int main()
{
#ifdef _WIN32
    // 只处理Windows控制台中文显示，不参与多态设计。
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::srand(static_cast<unsigned int>(std::time(0)));
    QuestionBank bank("小学数学几何图形练习题库");
    std::cout << "========== 实验四 多态性与虚函数 ==========\n";
    std::cout << "练习五种图形的面积和周长，答案可以保留两位小数。\n";
    std::cout << "圆周率取3.14159，答案绝对误差小于0.01算正确。\n";
    while (true)
    {
        std::cout << "\n1.生成新练习（替换本次题目）\n2.开始或重新答题\n"
                  << "3.查看题目\n4.回看答案\n5.查看成绩\n0.退出\n";
        int choice;
        if (!readInteger("请选择0到5：", 0, 5, choice) || choice == 0) break;
        if (choice == 1)
        {
            int count;
            if (!readInteger("请输入题目数量（1到10）：", 1, 10, count)) break;
            bank.generateRandomQuestions(count);
            bank.displayAllQuestions();
        }
        else if (bank.getQuestionCount() == 0)
            std::cout << "请先选择1，生成练习题。\n";
        else if (choice == 2)
        {
            for (int i = 1; i <= bank.getQuestionCount(); i++)
            {
                bank.displayQuestion(i);
                double area, perimeter;
                if (!readAnswer("请输入面积答案：", area)) return 0;
                if (!readAnswer("请输入周长答案：", perimeter)) return 0;
                bank.answerQuestion(i, area, perimeter);
            }
            bank.displayAllResults();
            bank.displayScore();
        }
        else if (choice == 3) bank.displayAllQuestions();
        else if (choice == 4) bank.displayAllResults();
        else if (choice == 5) bank.displayScore();
    }
    // bank离开作用域，析构函数自动释放它拥有的题目对象。
    std::cout << "本次练习结束，再见！\n";
    return 0;
}
