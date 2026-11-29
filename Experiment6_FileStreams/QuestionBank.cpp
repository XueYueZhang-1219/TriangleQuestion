#include "QuestionBank.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
QuestionBank::QuestionBank()
    : bankName("小学数学几何图形题库"), nextQuestionId(1) {}
QuestionBank::QuestionBank(const std::string& name)
    : bankName(name), nextQuestionId(1) {}
QuestionBank::~QuestionBank() { clearQuestions(); }
int QuestionBank::getQuestionCount() const
{
    return static_cast<int>(questions.size());
}
void QuestionBank::clearQuestions()
{
    for (std::vector<ShapeQuestion*>::iterator it = questions.begin();
         it != questions.end(); ++it)
        delete *it; // 先释放题目；基类虚析构保证正确析构派生对象。
    questions.clear(); // 再清空指针元素，clear本身不会delete所指对象。
    nextQuestionId = 1;
}
void QuestionBank::addRandomQuestion()
{
    const int id = nextQuestionId;
    const int type = std::rand() % 5 + 1;
    ShapeQuestion* question = 0;
    if (type == 1)
    {
        const double side = std::rand() % 9 + 2;
        question = new SquareQuestion(id, side);
    }
    else if (type == 2)
    {
        const double length = std::rand() % 9 + 2;
        const double width = std::rand() % 9 + 2;
        question = new RectangleQuestion(id, length, width);
    }
    else if (type == 3)
    {
        const double radius = std::rand() % 10 + 1;
        question = new CircleQuestion(id, radius);
    }
    else if (type == 4)
    {
        const double a = std::rand() % 8 + 3;
        const double b = std::rand() % 8 + 3;
        question = new TriangleQuestion(id, a, b, std::sqrt(a * a + b * b));
    }
    else
    {
        const double top = std::rand() % 5 + 2;
        const double bottom = top + std::rand() % 5 + 2;
        const double height = std::rand() % 7 + 2;
        const double halfDifference = (bottom - top) / 2.0;
        const double leg = std::sqrt(halfDifference * halfDifference + height * height);
        question = new TrapezoidQuestion(id, top, bottom, height, leg, leg);
    }
    questions.push_back(question);
    nextQuestionId++;
}
void QuestionBank::generateRandomQuestions(int count)
{
    if (count < 1) return;
    clearQuestions();
    for (int i = 0; i < count; i++) addRandomQuestion();
}
bool QuestionBank::removeQuestion(int position)
{
    if (position < 1 || position > getQuestionCount()) return false;
    std::vector<ShapeQuestion*>::iterator it = questions.begin() + (position - 1);
    delete *it;
    questions.erase(it);
    // erase后原it及其后方迭代器失效，此处不再使用it。
    return true;
}
void QuestionBank::displayQuestion(int position) const
{
    if (position < 1 || position > getQuestionCount()) return;
    std::cout << std::defaultfloat << std::setprecision(8);
    std::cout << "[当前第" << position << "项] ";
    questions[position - 1]->displayQuestion();
}
void QuestionBank::displayAllQuestions() const
{
    std::cout << "\n题库：" << bankName << "，共" << questions.size() << "道题。\n";
    for (int i = 1; i <= getQuestionCount(); i++) displayQuestion(i);
}
bool QuestionBank::answerQuestion(int position, double area, double perimeter)
{
    if (position < 1 || position > getQuestionCount()) return false;
    questions[position - 1]->setUserAnswers(area, perimeter);
    return true;
}
void QuestionBank::displayAllResults() const
{
    std::cout << "\n========== 答题回看 ==========\n";
    for (int i = 0; i < getQuestionCount(); i++)
    {
        displayQuestion(i + 1);
        questions[i]->displayAnswerResult();
    }
}
void QuestionBank::displayScore() const
{
    if (questions.empty())
    {
        std::cout << "题库为空，请先生成或追加题目。\n";
        return;
    }
    int correctParts = 0;
    int answeredCount = 0;
    for (std::vector<ShapeQuestion*>::const_iterator it = questions.begin();
         it != questions.end(); ++it)
    {
        if ((*it)->hasAnswered()) answeredCount++;
        if ((*it)->isAreaAnswerCorrect()) correctParts++;
        if ((*it)->isPerimeterAnswerCorrect()) correctParts++;
    }
    const int count = getQuestionCount();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "已作答：" << answeredCount << " / " << count << "道题。\n";
    std::cout << "答对小问数：" << correctParts << " / " << count * 2 << "\n";
    std::cout << "本次得分：" << correctParts * 100.0 / (count * 2) << "分。\n";
    std::cout << "每题面积、周长各占一小问；未答按错误计入。\n";
}

int QuestionBank::getWrongQuestionCount() const
{
    int count = 0;
    for (const ShapeQuestion* question : questions)
    {
        if (question->hasAnswered()
            && (!question->isAreaAnswerCorrect() || !question->isPerimeterAnswerCorrect()))
            ++count;
    }
    return count;
}

void QuestionBank::displayWrongQuestions() const
{
    for (int i = 0; i < getQuestionCount(); ++i)
    {
        const ShapeQuestion* question = questions[i];
        if (question->hasAnswered()
            && (!question->isAreaAnswerCorrect() || !question->isPerimeterAnswerCorrect()))
        {
            displayQuestion(i + 1);
            question->displayAnswerResult();
        }
    }
}

void QuestionBank::save(std::ostream& output) const
{
    output << questions.size() << ' ' << nextQuestionId << '\n';
    // 保留足够的小数位，避免重启后改变临近误差界限的判题结果。
    output << std::defaultfloat << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const ShapeQuestion* question : questions) question->save(output);
}

bool QuestionBank::load(std::istream& input)
{
    int count;
    QuestionBank loaded;
    if (!(input >> count >> loaded.nextQuestionId)
        || count < 0 || loaded.nextQuestionId <= count)
        return false;

    int previousId = 0;
    for (int i = 0; i < count; ++i)
    {
        auto question = ShapeQuestion::load(input);
        if (!question || question->getQuestionId() <= previousId
            || question->getQuestionId() >= loaded.nextQuestionId)
            return false;
        previousId = question->getQuestionId();
        loaded.questions.push_back(question.get());
        question.release(); // 成功加入容器后，由题库统一释放。
    }

    questions.swap(loaded.questions);
    nextQuestionId = loaded.nextQuestionId;
    return true;
}
