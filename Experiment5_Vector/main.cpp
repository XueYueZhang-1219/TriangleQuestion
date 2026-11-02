#include "QuestionBank.h"
#include "VectorDemo.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

// 普通辅助函数：只做控制台输入检查，不涉及文件流。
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
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::srand(static_cast<unsigned int>(std::time(0)));
    QuestionBank bank("小学数学几何图形练习题库");
    std::cout << "========== 实验五 模板和vector容器 ==========\n";
    std::cout << "圆周率取3.14159，答案保留两位小数，绝对误差小于0.01算正确。\n";
    while (true)
    {
        std::cout << "\n1.生成新练习（替换全部题目）\n2.开始或重新答题\n"
                  << "3.查看题目\n4.回看答案\n5.查看成绩\n6.追加一道随机题\n"
                  << "7.删除指定位置题目\n8.清空题库\n9.对象与指针存储对比演示\n0.退出\n";
        int choice;
        if (!readInteger("请选择0到9：", 0, 9, choice) || choice == 0) break;
        if (choice == 1)
        {
            int count;
            // 1000只是单次输入保护，vector并没有10题的固定容量上限。
            if (!readInteger("本次生成数量（1到1000）：", 1, 1000, count)) break;
            bank.generateRandomQuestions(count);
            bank.displayAllQuestions();
        }
        else if (choice == 6)
        {
            bank.addRandomQuestion();
            bank.displayQuestion(bank.getQuestionCount());
            std::cout << "追加成功，当前共" << bank.getQuestionCount() << "道题。\n";
        }
        else if (choice == 8)
        {
            bank.clearQuestions();
            std::cout << "题库已清空。\n";
        }
        else if (choice == 9) demonstrateVectorStorage();
        else if (bank.getQuestionCount() == 0)
            std::cout << "请先生成或追加题目。\n";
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
        else if (choice == 7)
        {
            bank.displayAllQuestions();
            int position;
            if (!readInteger("删除当前第几项（按方括号中的位置）：", 1,
                             bank.getQuestionCount(), position)) break;
            bank.removeQuestion(position);
            std::cout << "删除成功。位置会前移，剩余题目编号保持不变。\n";
            bank.displayAllQuestions();
        }
    }
    std::cout << "本次练习结束，再见！\n";
    return 0;
}
