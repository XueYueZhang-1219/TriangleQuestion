#ifndef QUESTION_BANK_H
#define QUESTION_BANK_H
#include "ShapeQuestion.h"
#include <string>
#include <vector>
class QuestionBank
{
private:
    std::string bankName;
    // 相同的基类指针类型，可以指向不同派生类对象。
    std::vector<ShapeQuestion*> questions;
    int nextQuestionId;
    // 本题库独占对象，禁止浅拷贝，以免两个题库重复delete同一对象。
    QuestionBank(const QuestionBank&);
    QuestionBank& operator=(const QuestionBank&);
public:
    QuestionBank();
    QuestionBank(const std::string& name);
    ~QuestionBank();
    int getQuestionCount() const;
    void clearQuestions();
    void generateRandomQuestions(int count);
    void addRandomQuestion();
    bool removeQuestion(int position);
    void displayQuestion(int position) const;
    void displayAllQuestions() const;
    bool answerQuestion(int position, double area, double perimeter);
    void displayAllResults() const;
    void displayScore() const;
    int getWrongQuestionCount() const;
    void displayWrongQuestions() const;
    void save(std::ostream& output) const;
    bool load(std::istream& input);
};
#endif
