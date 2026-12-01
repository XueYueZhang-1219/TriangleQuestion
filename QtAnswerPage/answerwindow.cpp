#include "answerwindow.h"
#include "ui_answerwindow.h"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace {
constexpr int practiceQuestionCount = 5;
}

AnswerWindow::AnswerWindow(QWidget* parent)
    : QWidget(parent), ui(new Ui::AnswerWindow)
{
    ui->setupUi(this);
    connect(ui->submitButton, &QPushButton::clicked, this, &AnswerWindow::submitAnswer);
    connect(ui->nextButton, &QPushButton::clicked, this, &AnswerWindow::nextQuestion);
    connect(ui->restartButton, &QPushButton::clicked, this, &AnswerWindow::startPractice);
    connect(ui->reviewButton, &QPushButton::clicked, this, &AnswerWindow::reviewNextWrong);
    connect(ui->areaInput, &QLineEdit::returnPressed, this, [this] {
        ui->perimeterInput->setFocus();
    });
    connect(ui->perimeterInput, &QLineEdit::returnPressed, ui->submitButton, &QPushButton::click);
    startPractice();
}

AnswerWindow::~AnswerWindow()
{
    delete ui;
}

void AnswerWindow::startPractice()
{
    bank.generateRandomQuestions(practiceQuestionCount);
    wrongQuestions = {};
    currentPosition = 1;

    ui->progressBar->setMaximum(bank.getQuestionCount());
    ui->progressBar->setValue(0);
    ui->summaryLabel->hide();
    ui->reviewButton->hide();
    ui->restartButton->hide();
    ui->answerFields->show();
    ui->submitButton->show();
    ui->nextButton->show();
    showQuestion();
}

void AnswerWindow::showQuestion()
{
    ui->progressLabel->setText(tr("第 %1 / %2 题")
        .arg(currentPosition).arg(bank.getQuestionCount()));
    showQuestionText(*bank.questionAt(currentPosition));
    ui->areaInput->clear();
    ui->perimeterInput->clear();
    ui->areaInput->setReadOnly(false);
    ui->perimeterInput->setReadOnly(false);
    ui->feedbackLabel->setText(tr("答案可保留两位小数。"));
    ui->submitButton->setEnabled(true);
    ui->nextButton->setEnabled(false);
    ui->nextButton->setText(currentPosition < bank.getQuestionCount()
        ? tr("下一题") : tr("查看成绩"));
    ui->areaInput->setFocus();
}

void AnswerWindow::submitAnswer()
{
    bool areaOK;
    bool perimeterOK;
    const double area = ui->areaInput->text().trimmed().toDouble(&areaOK);
    const double perimeter = ui->perimeterInput->text().trimmed().toDouble(&perimeterOK);
    if (!areaOK || !std::isfinite(area) || area < 0) {
        ui->feedbackLabel->setText(tr("请输入有效的非负面积，例如 12.50。"));
        ui->areaInput->setFocus();
        ui->areaInput->selectAll();
        return;
    }
    if (!perimeterOK || !std::isfinite(perimeter) || perimeter < 0) {
        ui->feedbackLabel->setText(tr("请输入有效的非负周长，例如 12.50。"));
        ui->perimeterInput->setFocus();
        ui->perimeterInput->selectAll();
        return;
    }

    bank.answerQuestion(currentPosition, area, perimeter);
    const ShapeQuestion& question = *bank.questionAt(currentPosition);
    if (!question.isAreaAnswerCorrect() || !question.isPerimeterAnswerCorrect()) {
        wrongQuestions.push(currentPosition);
    }

    showFeedback(question);
    ui->progressBar->setValue(currentPosition);
    ui->areaInput->setReadOnly(true);
    ui->perimeterInput->setReadOnly(true);
    ui->submitButton->setEnabled(false);
    ui->nextButton->setEnabled(true);
    ui->nextButton->setFocus();
}

void AnswerWindow::nextQuestion()
{
    if (currentPosition < bank.getQuestionCount()) {
        ++currentPosition;
        showQuestion();
        return;
    }
    showResults();
}

void AnswerWindow::showResults()
{
    const PracticeScore score = bank.calculateScore();
    const int totalParts = bank.getQuestionCount() * 2;
    const double points = score.correctParts * 100.0 / totalParts;

    ui->progressLabel->setText(tr("练习成绩"));
    ui->questionLabel->setText(tr("已完成本轮 %1 道题").arg(score.answeredCount));
    ui->summaryLabel->setText(tr("得分 %1 / 100  ·  答对 %2 / %3 小问  ·  错题 %4 道")
        .arg(points, 0, 'f', 0).arg(score.correctParts).arg(totalParts)
        .arg(static_cast<qulonglong>(wrongQuestions.size())));
    ui->summaryLabel->show();
    ui->feedbackLabel->setText(wrongQuestions.empty()
        ? tr("每个小问都答对了。")
        : tr("可按作答时间倒序回看错题。"));

    ui->answerFields->hide();
    ui->submitButton->hide();
    ui->nextButton->hide();
    ui->reviewButton->show();
    ui->restartButton->show();
    updateReviewButton();
    (wrongQuestions.empty() ? ui->restartButton : ui->reviewButton)->setFocus();
}

void AnswerWindow::reviewNextWrong()
{
    if (wrongQuestions.empty()) return;

    const int position = wrongQuestions.top();
    wrongQuestions.pop();
    const ShapeQuestion& question = *bank.questionAt(position);
    ui->progressLabel->setText(tr("错题回看  ·  第 %1 题").arg(position));
    showQuestionText(question);
    showFeedback(question);
    updateReviewButton();
    if (wrongQuestions.empty()) ui->restartButton->setFocus();
}

void AnswerWindow::showQuestionText(const ShapeQuestion& question)
{
    std::ostringstream text;
    text << std::setprecision(8);
    question.writeQuestion(text);
    ui->questionLabel->setText(QString::fromStdString(text.str()));
}

void AnswerWindow::showFeedback(const ShapeQuestion& question)
{
    std::ostringstream text;
    question.writeAnswerResult(text);
    ui->feedbackLabel->setText(QString::fromStdString(text.str()).trimmed());
}

void AnswerWindow::updateReviewButton()
{
    ui->reviewButton->setEnabled(!wrongQuestions.empty());
    ui->reviewButton->setText(wrongQuestions.empty()
        ? tr("已无待回看的错题")
        : tr("回看错题（剩余 %1）").arg(static_cast<qulonglong>(wrongQuestions.size())));
}
