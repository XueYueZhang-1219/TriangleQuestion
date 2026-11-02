#ifndef QUESTION_BANK_H
#define QUESTION_BANK_H
#include "ShapeQuestion.h"
#include <string>

class QuestionBank
{
private:
    static const int MAX_QUESTIONS = 10;
    std::string bankName;
    // 固定指针数组：指针类型一致，实际指向的图形可以不同。
    ShapeQuestion* questions[MAX_QUESTIONS];
    int questionCount;

    // 独占题目对象，禁止默认浅拷贝造成重复delete。
    // 私有声明而不定义，属于实验一涉及的资源管理补充。
    QuestionBank(const QuestionBank&);
    QuestionBank& operator=(const QuestionBank&);
public:
    QuestionBank();
    QuestionBank(const std::string& name);
    ~QuestionBank();
    int getQuestionCount() const;
    void clearQuestions();
    void generateRandomQuestions(int count);
    void displayQuestion(int questionNumber) const;
    void displayAllQuestions() const;
    bool answerQuestion(int questionNumber, double area, double perimeter);
    void displayAllResults() const;
    void displayScore() const;
};
#endif
