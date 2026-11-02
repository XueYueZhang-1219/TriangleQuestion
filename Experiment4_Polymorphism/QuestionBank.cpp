#include "QuestionBank.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

QuestionBank::QuestionBank() : bankName("小学数学几何图形题库"), questionCount(0)
{
    for (int i = 0; i < MAX_QUESTIONS; i++) questions[i] = 0;
}
QuestionBank::QuestionBank(const std::string& name) : bankName(name), questionCount(0)
{
    for (int i = 0; i < MAX_QUESTIONS; i++) questions[i] = 0;
}
QuestionBank::~QuestionBank()
{
    clearQuestions();
}
void QuestionBank::clearQuestions()
{
    for (int i = 0; i < questionCount; i++)
    {
        // 元素分别由new产生，必须逐个delete；不能delete[] questions。
        delete questions[i];
        questions[i] = 0;
    }
    questionCount = 0;
}
int QuestionBank::getQuestionCount() const
{
    return questionCount;
}
void QuestionBank::generateRandomQuestions(int count)
{
    if (count < 1 || count > MAX_QUESTIONS) return;
    clearQuestions();
    for (int i = 0; i < count; i++)
    {
        const int questionId = i + 1;
        const int type = std::rand() % 5 + 1;

        if (type == 1)
        {
            const double side = std::rand() % 9 + 2;
            questions[i] = new SquareQuestion(questionId, side);
        }
        else if (type == 2)
        {
            const double length = std::rand() % 9 + 2;
            const double width = std::rand() % 9 + 2;
            questions[i] = new RectangleQuestion(questionId, length, width);
        }
        else if (type == 3)
        {
            const double radius = std::rand() % 10 + 1;
            questions[i] = new CircleQuestion(questionId, radius);
        }
        else if (type == 4)
        {
            const double sideA = std::rand() % 8 + 3;
            const double sideB = std::rand() % 8 + 3;
            const double sideC = std::sqrt(sideA * sideA + sideB * sideB);
            questions[i] = new TriangleQuestion(
                questionId,
                sideA,
                sideB,
                sideC);
        }
        else
        {
            const double top = std::rand() % 5 + 2;
            const double bottom = top + std::rand() % 5 + 2;
            const double height = std::rand() % 7 + 2;
            const double halfDifference = (bottom - top) / 2.0;
            const double leg = std::sqrt(
                halfDifference * halfDifference + height * height);

            questions[i] = new TrapezoidQuestion(
                questionId,
                top,
                bottom,
                height,
                leg,
                leg);
        }
        questionCount++;
    }
}

void QuestionBank::displayQuestion(int number) const
{
    if (number < 1 || number > questionCount) return;
    // 尺寸保留更多位，避免仅凭已四舍五入的尺寸计算产生较大误差。
    std::cout << std::defaultfloat << std::setprecision(8);
    questions[number - 1]->displayQuestion();
}
void QuestionBank::displayAllQuestions() const
{
    std::cout << "\n题库名称：" << bankName << "，共 " << questionCount << " 道题。\n";
    for (int i = 1; i <= questionCount; i++) displayQuestion(i);
}
bool QuestionBank::answerQuestion(int number, double area, double perimeter)
{
    if (number < 1 || number > questionCount) return false;
    questions[number - 1]->setUserAnswers(area, perimeter);
    return true;
}
void QuestionBank::displayAllResults() const
{
    std::cout << "\n========== 答题回看 ==========\n";
    for (int i = 0; i < questionCount; i++)
    {
        displayQuestion(i + 1);
        questions[i]->displayAnswerResult();
        std::cout << std::endl;
    }
}
void QuestionBank::displayScore() const
{
    if (questionCount == 0)
    {
        std::cout << "题库还没有题目，请先生成练习题。\n";
        return;
    }
    int correctParts = 0;
    int answeredCount = 0;
    for (int i = 0; i < questionCount; i++)
    {
        if (questions[i]->hasAnswered()) answeredCount++;
        if (questions[i]->isAreaAnswerCorrect()) correctParts++;
        if (questions[i]->isPerimeterAnswerCorrect()) correctParts++;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "已作答：" << answeredCount << " / " << questionCount << " 道题。\n";
    std::cout << "答对小问数：" << correctParts << " / " << questionCount * 2 << std::endl;
    std::cout << "本次得分：" << correctParts * 100.0 / (questionCount * 2) << " 分。\n";
    std::cout << "每题面积、周长各算一个小问，未作答的小问计0分。\n";
}
