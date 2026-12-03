#include "UserProfile.h"
#include "VectorDemo.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

// 普通辅助函数：只做控制台输入检查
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
        if (std::cin >> value) // 从控制台读取面积或周长。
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
bool runUser(const UserStore& store, const std::string& username, UserProfile& profile)
{
    QuestionBank& bank = profile.getQuestionBank();
    std::cout << "\n当前用户：" << username << '\n';
    std::cout << "圆周率取3.14159，答案保留两位小数，绝对误差小于0.01算正确。\n";
    while (true)
    {
        std::cout << "\n1.生成新练习（替换全部题目）\n2.开始或重新答题\n"
                  << "3.查看题目\n4.回看答案\n5.查看成绩\n6.追加一道随机题\n"
                  << "7.删除指定位置题目\n8.清空当前题库\n9.对象与指针存储对比演示\n"
                  << "10.查看练习历史\n11.查看错题集或重做错题\n12.注销并切换用户\n0.退出程序\n";
        int choice;
        if (!readInteger("请选择0到12：", 0, 12, choice) || choice == 0) return false;
        if (choice == 12) return true;

        bool changed = false;
        if (choice == 1)
        {
            int count;
            if (!readInteger("本次生成数量（1到1000）：", 1, 1000, count)) return false;
            bank.generateRandomQuestions(count);
            bank.displayAllQuestions();
            changed = true;
        }
        else if (choice == 6)
        {
            bank.addRandomQuestion();
            bank.displayQuestion(bank.getQuestionCount());
            std::cout << "追加成功，当前共" << bank.getQuestionCount() << "道题。\n";
            changed = true;
        }
        else if (choice == 8)
        {
            bank.clearQuestions();
            std::cout << "题库已清空。\n";
            changed = true;
        }
        else if (choice == 9) demonstrateVectorStorage();
        else if (choice == 10)
        {
            // 菜单 3 展示当前题库。菜单 10 通过练习序号回看以前完成的记录。
            profile.displayHistory();
            if (profile.getHistoryCount() == 0) continue;

            int position;
            if (!readInteger("输入练习序号查看详情（0返回）：", 0,
                             profile.getHistoryCount(), position)) return false;
            profile.displayRecord(position);
        }
        else if (choice == 11)
        {
            if (!profile.displayWrongQuestions()) continue;

            int recordPosition;
            if (!readInteger("输入错题所在的练习序号（0返回）：", 0,
                             profile.getHistoryCount(), recordPosition)) return false;
            if (recordPosition == 0) continue;
            const QuestionBank* record = profile.getPracticeQuestions(recordPosition);
            if (!record || record->getWrongQuestionCount() == 0)
            {
                std::cout << "这次练习没有错题。\n";
                continue;
            }

            int questionPosition;
            if (!readInteger("输入错题位置（按方括号中的第几项，0返回）：", 0,
                             record->getQuestionCount(), questionPosition)) return false;
            if (questionPosition == 0) continue;
            auto retry = record->createWrongQuestionPractice(questionPosition);
            if (!retry)
            {
                std::cout << "这个位置没有可重做的错题，请按错题集中的位置选择。\n";
                continue;
            }

            // 重练答案只写入复制出的题目，再作为新的历史记录保存。
            std::cout << "\n========== 错题重练 ==========\n";
            retry->displayQuestion(1);
            double area, perimeter;
            if (!readAnswer("请输入面积答案：", area)) return false;
            if (!readAnswer("请输入周长答案：", perimeter)) return false;
            retry->answerQuestion(1, area, perimeter);
            if (!profile.recordPractice(*retry))
            {
                std::cout << "无法生成错题重练记录。\n";
                continue;
            }
            retry->displayAllResults();
            retry->displayScore();
            changed = true;
        }
        else if (bank.getQuestionCount() == 0)
            std::cout << "请先生成或追加题目。\n";
        else if (choice == 2)
        {
            for (int i = 1; i <= bank.getQuestionCount(); i++)
            {
                bank.displayQuestion(i);
                double area, perimeter;
                if (!readAnswer("请输入面积答案：", area)) return false;
                if (!readAnswer("请输入周长答案：", perimeter)) return false;
                bank.answerQuestion(i, area, perimeter); // 整轮答题遍历当前题库的每一道题。
            }
            if (!profile.recordPractice())
            {
                std::cout << "无法生成练习记录。已返回用户菜单，可重新进入上次保存的档案。\n";
                return true;
            }
            changed = true;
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
                             bank.getQuestionCount(), position)) return false;
            bank.removeQuestion(position);
            std::cout << "删除成功。位置会前移，剩余题目编号保持不变。\n";
            bank.displayAllQuestions();
            changed = true;
        }

        if (changed && !store.saveUser(username, profile))
        {
            std::cout << "本次更改保存失败。已返回用户菜单，可重新进入上次保存的档案。\n";
            return true;
        }
        if (choice == 2 && changed) std::cout << "本次练习已保存到个人历史。\n";
        if (choice == 11 && changed) std::cout << "错题重练已保存到个人历史。\n";
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::srand(static_cast<unsigned int>(std::time(nullptr))); // 为随机生成题目设置种子。
    std::cout << "========== 实验六 输入、输出流 ==========\n";

    UserStore store;
    if (!store.open())
    {
        std::cerr << "无法打开本地练习档案目录。请关闭其他正在运行的实验六窗口后重试。\n";
        return 1;
    }

    while (true)
    {
        std::cout << "\n1.创建用户档案\n2.进入已有档案\n0.退出程序\n";
        int choice;
        if (!readInteger("请选择0到2：", 0, 2, choice) || choice == 0) break;

        std::string username;
        std::cout << "请输入用户名（1到24位小写英文字母、数字或下划线）：";
        if (!std::getline(std::cin, username)) break;
        if (!UserStore::isValidUsername(username))
        {
            std::cout << "用户名格式不正确，请重新选择。\n";
            continue;
        }

        std::unique_ptr<UserProfile> profile;
        if (choice == 1)
        {
            profile = std::make_unique<UserProfile>();
            const auto result = store.createUser(username, *profile);
            if (result != UserStore::CreateResult::Created)
            {
                std::cout << (result == UserStore::CreateResult::AlreadyExists
                    ? "该用户名已有档案，请选2进入。\n"
                    : "无法写入用户档案，请检查档案目录权限。\n");
                continue;
            }
        }
        else
        {
            profile = store.loadUser(username);//先读档案
            if (!profile)
            {
                std::cout << "档案不存在或无法读取，请确认用户名及档案文件。\n";
                continue;
            }
        }
        if (!runUser(store, username, *profile)) break;
    }
    std::cout << "本次练习结束，再见！\n";
    return 0;
}
