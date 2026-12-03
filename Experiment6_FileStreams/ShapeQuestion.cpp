#include "ShapeQuestion.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

ShapeQuestion::ShapeQuestion()
    : questionId(0),
      shapeName("图形"),
      userAreaAnswer(0.0),
      userPerimeterAnswer(0.0),
      answered(false)
{
}

ShapeQuestion::ShapeQuestion(int id, const std::string& name)
    : questionId(id),
      shapeName(name),
      userAreaAnswer(0.0),
      userPerimeterAnswer(0.0),
      answered(false)
{
}

ShapeQuestion::~ShapeQuestion()
{
}

void ShapeQuestion::setBasicInformation(int id, const std::string& name)
{
    questionId = id;
    shapeName = name;
    userAreaAnswer = 0.0;
    userPerimeterAnswer = 0.0;
    answered = false;
}

int ShapeQuestion::getQuestionId() const
{
    return questionId;
}

std::string ShapeQuestion::getShapeName() const
{
    return shapeName;
}

bool ShapeQuestion::hasAnswered() const
{
    return answered;
}

bool ShapeQuestion::isAreaAnswerCorrect() const
{
    // 非虚函数内部调用虚函数，仍会选择实际图形的面积公式。
    const double error = 0.01;
    return answered && std::fabs(userAreaAnswer - calculateArea()) < error;
}

bool ShapeQuestion::isPerimeterAnswerCorrect() const
{
    const double error = 0.01;
    return answered && std::fabs(userPerimeterAnswer - calculatePerimeter()) < error;
}

void ShapeQuestion::setUserAnswers(double areaAnswer, double perimeterAnswer)
{
    userAreaAnswer = areaAnswer;
    userPerimeterAnswer = perimeterAnswer;
    answered = true;
}

void ShapeQuestion::displayQuestion() const
{
    writeQuestion(std::cout);//题库通过基类指针调用 displayQuestion()，基类显示函数再调用各图形实现的 writeQuestion()，多态
    std::cout << std::endl;
}

void ShapeQuestion::displayAnswerResult() const
{
    writeAnswerResult(std::cout);
}

void ShapeQuestion::writeAnswerResult(std::ostream& output) const
{
    output << std::fixed << std::setprecision(2);

    if (!answered)
    {
        output << "状态：尚未作答" << std::endl;
        return;
    }

    output << "面积：你的答案为 " << userAreaAnswer
           << "，正确答案为 " << calculateArea()
           << "，" << (isAreaAnswerCorrect() ? "回答正确" : "回答错误")
           << std::endl;
    output << "周长：你的答案为 " << userPerimeterAnswer
           << "，正确答案为 " << calculatePerimeter()
           << "，" << (isPerimeterAnswerCorrect() ? "回答正确" : "回答错误")
           << std::endl;
}

void ShapeQuestion::save(std::ostream& output) const
{
    output << questionId << ' ' << answered << ' '
           << userAreaAnswer << ' ' << userPerimeterAnswer << ' ';
    writeShape(output); // 写图形类型和尺寸，用于恢复对象；writeQuestion() 输出可读的题干。
    output << '\n';
}

std::unique_ptr<ShapeQuestion> ShapeQuestion::load(std::istream& input)
{
    int id;
    bool wasAnswered;
    double area, perimeter;
    std::string type;
    if (!(input >> id >> wasAnswered >> area >> perimeter >> type) || id < 1
        || !std::isfinite(area) || !std::isfinite(perimeter)
        || area < 0 || perimeter < 0)
        return nullptr;

    std::unique_ptr<ShapeQuestion> question;
    double a, b, c, d, e;
    if (type == "Square")
    {
        auto square = std::make_unique<SquareQuestion>();
        if (!(input >> a) || !square->setQuestion(id, a)) return nullptr;
        question = std::move(square);
    }
    else if (type == "Rectangle")
    {
        auto rectangle = std::make_unique<RectangleQuestion>();
        if (!(input >> a >> b) || !rectangle->setQuestion(id, a, b)) return nullptr;
        question = std::move(rectangle);
    }
    else if (type == "Circle")
    {
        auto circle = std::make_unique<CircleQuestion>();
        if (!(input >> a) || !circle->setQuestion(id, a)) return nullptr;
        question = std::move(circle);
    }
    else if (type == "Triangle")
    {
        auto triangle = std::make_unique<TriangleQuestion>();
        if (!(input >> a >> b >> c) || !triangle->setQuestion(id, a, b, c)) return nullptr;
        question = std::move(triangle);
    }
    else if (type == "Trapezoid")
    {
        auto trapezoid = std::make_unique<TrapezoidQuestion>();
        if (!(input >> a >> b >> c >> d >> e) || !trapezoid->setQuestion(id, a, b, c, d, e))
            return nullptr;
        question = std::move(trapezoid);
    }
    else
    {
        return nullptr;
    }

    if (wasAnswered) question->setUserAnswers(area, perimeter);
    return question;
}

std::unique_ptr<ShapeQuestion> ShapeQuestion::copyForRetry() const
{
    // 用同一套读写函数复制图形类型和尺寸，再把新对象设为尚未作答。
    std::stringstream data;
    data.precision(std::numeric_limits<double>::max_digits10);
    save(data);
    auto copy = load(data);
    if (copy) copy->setBasicInformation(questionId, shapeName);
    return copy;
}

void SquareQuestion::writeShape(std::ostream& output) const
{
    output << "Square " << side;
}

void RectangleQuestion::writeShape(std::ostream& output) const
{
    output << "Rectangle " << length << ' ' << width;
}

void CircleQuestion::writeShape(std::ostream& output) const
{
    output << "Circle " << radius;
}

void TriangleQuestion::writeShape(std::ostream& output) const
{
    output << "Triangle " << sideA << ' ' << sideB << ' ' << sideC;
}

void TrapezoidQuestion::writeShape(std::ostream& output) const
{
    output << "Trapezoid " << topBase << ' ' << bottomBase << ' '
           << height << ' ' << leftSide << ' ' << rightSide;
}

SquareQuestion::SquareQuestion()
    : ShapeQuestion(0, "正方形"), side(1.0)
{
}

SquareQuestion::SquareQuestion(int id, double sideLength)
    : ShapeQuestion(id, "正方形"), side(1.0)
{
    setQuestion(id, sideLength);
}

SquareQuestion::~SquareQuestion()
{
}

bool SquareQuestion::setQuestion(int id, double sideLength)
{
    if (sideLength <= 0)
    {
        return false;
    }

    setBasicInformation(id, "正方形");
    side = sideLength;
    return true;
}

double SquareQuestion::getSide() const
{
    return side;
}

double SquareQuestion::calculateArea() const//执行正方形面积公式
{
    return side * side;
}

double SquareQuestion::calculatePerimeter() const
{
    return 4.0 * side;
}

void SquareQuestion::writeQuestion(std::ostream& output) const
{
    output << "题目" << questionId << "：正方形边长为 " << side
           << "，请计算面积和周长。";
}

RectangleQuestion::RectangleQuestion()
    : ShapeQuestion(0, "长方形"), length(1.0), width(1.0)
{
}

RectangleQuestion::RectangleQuestion(
    int id,
    double rectangleLength,
    double rectangleWidth)
    : ShapeQuestion(id, "长方形"), length(1.0), width(1.0)
{
    setQuestion(id, rectangleLength, rectangleWidth);
}

RectangleQuestion::~RectangleQuestion()
{
}

bool RectangleQuestion::setQuestion(
    int id,
    double rectangleLength,
    double rectangleWidth)
{
    if (rectangleLength <= 0 || rectangleWidth <= 0)
    {
        return false;
    }

    setBasicInformation(id, "长方形");
    length = rectangleLength;
    width = rectangleWidth;
    return true;
}

double RectangleQuestion::getLength() const
{
    return length;
}

double RectangleQuestion::getWidth() const
{
    return width;
}

double RectangleQuestion::calculateArea() const
{
    return length * width;
}

double RectangleQuestion::calculatePerimeter() const
{
    return 2.0 * (length + width);
}

void RectangleQuestion::writeQuestion(std::ostream& output) const
{
    output << "题目" << questionId << "：长方形长为 " << length
           << "，宽为 " << width << "，请计算面积和周长。";
}

CircleQuestion::CircleQuestion()
    : ShapeQuestion(0, "圆形"), radius(1.0)
{
}

CircleQuestion::CircleQuestion(int id, double circleRadius)
    : ShapeQuestion(id, "圆形"), radius(1.0)
{
    setQuestion(id, circleRadius);
}

CircleQuestion::~CircleQuestion()
{
}

bool CircleQuestion::setQuestion(int id, double circleRadius)
{
    if (circleRadius <= 0)
    {
        return false;
    }

    setBasicInformation(id, "圆形");
    radius = circleRadius;
    return true;
}

double CircleQuestion::getRadius() const
{
    return radius;
}

double CircleQuestion::calculateArea() const//执行圆形面积公式
{
    const double pi = 3.14159;
    return pi * radius * radius;
}

double CircleQuestion::calculatePerimeter() const
{
    const double pi = 3.14159;
    return 2.0 * pi * radius;
}

void CircleQuestion::writeQuestion(std::ostream& output) const
{
    output << "题目" << questionId << "：圆的半径为 " << radius
           << "，请计算面积和周长。圆周率取3.14159。";
}

TriangleQuestion::TriangleQuestion()
    : ShapeQuestion(0, "三角形"), sideA(3.0), sideB(4.0), sideC(5.0)
{
}

TriangleQuestion::TriangleQuestion(int id, double a, double b, double c)
    : ShapeQuestion(id, "三角形"), sideA(3.0), sideB(4.0), sideC(5.0)
{
    setQuestion(id, a, b, c);
}

TriangleQuestion::~TriangleQuestion()
{
}

bool TriangleQuestion::isValid(double a, double b, double c) const
{
    return a > 0 && b > 0 && c > 0
        && a + b > c
        && a + c > b
        && b + c > a;
}

bool TriangleQuestion::setQuestion(int id, double a, double b, double c)
{
    if (!isValid(a, b, c))
    {
        return false;
    }

    setBasicInformation(id, "三角形");
    sideA = a;
    sideB = b;
    sideC = c;
    return true;
}

double TriangleQuestion::getSideA() const
{
    return sideA;
}

double TriangleQuestion::getSideB() const
{
    return sideB;
}

double TriangleQuestion::getSideC() const
{
    return sideC;
}

double TriangleQuestion::calculateArea() const
{
    const double halfPerimeter = calculatePerimeter() / 2.0;
    return std::sqrt(
        halfPerimeter
        * (halfPerimeter - sideA)
        * (halfPerimeter - sideB)
        * (halfPerimeter - sideC));
}

double TriangleQuestion::calculatePerimeter() const
{
    return sideA + sideB + sideC;
}

void TriangleQuestion::writeQuestion(std::ostream& output) const
{
    output << "题目" << questionId << "：三角形三边为 "
           << sideA << "、" << sideB << "、" << sideC
           << "，请计算面积和周长。";
}

TrapezoidQuestion::TrapezoidQuestion()
    : ShapeQuestion(0, "梯形"),
      topBase(2.0),
      bottomBase(4.0),
      height(3.0),
      leftSide(std::sqrt(10.0)),
      rightSide(std::sqrt(10.0))
{
}

TrapezoidQuestion::TrapezoidQuestion(
    int id,
    double top,
    double bottom,
    double trapezoidHeight,
    double left,
    double right)
    : ShapeQuestion(id, "梯形"),
      topBase(2.0),
      bottomBase(4.0),
      height(3.0),
      leftSide(std::sqrt(10.0)),
      rightSide(std::sqrt(10.0))
{
    setQuestion(id, top, bottom, trapezoidHeight, left, right);
}

TrapezoidQuestion::~TrapezoidQuestion()
{
}

bool TrapezoidQuestion::setQuestion(
    int id,
    double top,
    double bottom,
    double trapezoidHeight,
    double left,
    double right)
{
    if (top <= 0 || bottom <= 0 || trapezoidHeight <= 0
        || left <= 0 || right <= 0)
    {
        return false;
    }

    setBasicInformation(id, "梯形");
    topBase = top;
    bottomBase = bottom;
    height = trapezoidHeight;
    leftSide = left;
    rightSide = right;
    return true;
}

double TrapezoidQuestion::calculateArea() const
{
    return (topBase + bottomBase) * height / 2.0;
}

double TrapezoidQuestion::calculatePerimeter() const
{
    return topBase + bottomBase + leftSide + rightSide;
}

void TrapezoidQuestion::writeQuestion(std::ostream& output) const
{
    output << "题目" << questionId << "：梯形上底为 " << topBase
           << "，下底为 " << bottomBase << "，高为 " << height
           << "，两腰分别为 " << leftSide << "、" << rightSide
           << "，请计算面积和周长。";
}
