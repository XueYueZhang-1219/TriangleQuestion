#ifndef QUESTION_BANK_H
#define QUESTION_BANK_H
#include "ShapeQuestion.h"
#include <string>
#include <vector>

struct PracticeScore
{
    int answeredCount = 0;
    int correctParts = 0;
};

class QuestionBank
{
private:
    std::string bankName;
    // 相同的基类指针类型，可以指向不同派生类对象。
    std::vector<ShapeQuestion*> questions;//questions容器：按顺序保存当前题目对象的地址，questions 容器中的每个元素都是图形基类指针。
    int nextQuestionId;//nextQuestionId：记录下一道新题使用什么编号。
    // 本题库独占对象，禁止浅拷贝，以免两个题库重复delete同一对象。
    QuestionBank(const QuestionBank&);
    QuestionBank& operator=(const QuestionBank&);
public:
    QuestionBank();
    QuestionBank(const std::string& name);
    ~QuestionBank();
    int getQuestionCount() const;
    const ShapeQuestion* questionAt(int position) const;
    void clearQuestions();
    void generateRandomQuestions(int count);
    void addRandomQuestion();
    bool removeQuestion(int position);
    void displayQuestion(int position) const;
    void displayAllQuestions() const;
    bool answerQuestion(int position, double area, double perimeter);
    void displayAllResults() const;
    PracticeScore calculateScore() const;
    void displayScore() const;
    int getWrongQuestionCount() const;
    void displayWrongQuestions() const;
    std::unique_ptr<QuestionBank> createWrongQuestionPractice(int position) const;
    void save(std::ostream& output) const;
    bool load(std::istream& input);
};
#endif
