#ifndef ANSWERWINDOW_H
#define ANSWERWINDOW_H

#include "QuestionBank.h"

#include <QWidget>

#include <stack>

namespace Ui {
class AnswerWindow;
}

class AnswerWindow : public QWidget
{
    Q_OBJECT

public:
    explicit AnswerWindow(QWidget* parent = nullptr);
    ~AnswerWindow() override;

private:
    void startPractice();
    void submitAnswer();
    void nextQuestion();
    void reviewNextWrong();
    void showQuestion();
    void showResults();
    void showQuestionText(const ShapeQuestion& question);
    void showFeedback(const ShapeQuestion& question);
    void updateReviewButton();

    Ui::AnswerWindow* ui;
    QuestionBank bank;
    int currentPosition = 1;
    std::stack<int> wrongQuestions;
};

#endif
