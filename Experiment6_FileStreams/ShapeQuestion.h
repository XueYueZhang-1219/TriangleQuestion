#ifndef SHAPE_QUESTION_H
#define SHAPE_QUESTION_H

#include <iosfwd>
#include <memory>
#include <string>

// 图形题目基类：保存所有图形题目都有的共同数据和共同操作。
class ShapeQuestion
{
protected:
    int questionId;
    std::string shapeName;
    double userAreaAnswer;
    double userPerimeterAnswer;
    bool answered;

    ShapeQuestion();
    ShapeQuestion(int id, const std::string& name);

    void setBasicInformation(int id, const std::string& name);
    virtual void writeShape(std::ostream& output) const = 0;

public:
    // 通过基类指针删除派生类对象，需要虚析构函数,虚析构能让实际派生类的析构函数先执行
    virtual ~ShapeQuestion();

    int getQuestionId() const;
    std::string getShapeName() const;
    bool hasAnswered() const;
    bool isAreaAnswerCorrect() const;
    bool isPerimeterAnswerCorrect() const;

    void setUserAnswers(double areaAnswer, double perimeterAnswer);
    void displayAnswerResult() const;
    void writeAnswerResult(std::ostream& output) const;
    void save(std::ostream& output) const;
    static std::unique_ptr<ShapeQuestion> load(std::istream& input);
    std::unique_ptr<ShapeQuestion> copyForRetry() const;

    // 纯虚函数规定统一接口，由具体图形实现。
    virtual double calculateArea() const = 0;
    virtual double calculatePerimeter() const = 0;
    virtual void displayQuestion() const;
    virtual void writeQuestion(std::ostream& output) const = 0;
};

// 正方形“是一个”图形题目，因此使用公有继承。
class SquareQuestion : public ShapeQuestion
{
private:
    double side;//外部通过 setSides() 修改边长，函数会先检查三角形是否合法
    void writeShape(std::ostream& output) const override;

public:
    SquareQuestion();
    SquareQuestion(int id, double sideLength);
    ~SquareQuestion();

    bool setQuestion(int id, double sideLength);
    double getSide() const;
    virtual double calculateArea() const;
    virtual double calculatePerimeter() const;
    void writeQuestion(std::ostream& output) const override;
};

class RectangleQuestion : public ShapeQuestion
{
private:
    double length;
    double width;
    void writeShape(std::ostream& output) const override;

public:
    RectangleQuestion();
    RectangleQuestion(int id, double rectangleLength, double rectangleWidth);
    ~RectangleQuestion();

    bool setQuestion(int id, double rectangleLength, double rectangleWidth);
    double getLength() const;
    double getWidth() const;
    virtual double calculateArea() const;
    virtual double calculatePerimeter() const;
    void writeQuestion(std::ostream& output) const override;
};

class CircleQuestion : public ShapeQuestion
{
private:
    double radius;
    void writeShape(std::ostream& output) const override;

public:
    CircleQuestion();
    CircleQuestion(int id, double circleRadius);
    ~CircleQuestion();

    bool setQuestion(int id, double circleRadius);
    double getRadius() const;
    virtual double calculateArea() const;
    virtual double calculatePerimeter() const;
    void writeQuestion(std::ostream& output) const override;
};

class TriangleQuestion : public ShapeQuestion
{
private:
    double sideA;
    double sideB;
    double sideC;
    void writeShape(std::ostream& output) const override;

    bool isValid(double a, double b, double c) const;

public:
    TriangleQuestion();
    TriangleQuestion(int id, double a, double b, double c);
    ~TriangleQuestion();

    bool setQuestion(int id, double a, double b, double c);
    double getSideA() const;
    double getSideB() const;
    double getSideC() const;
    virtual double calculateArea() const;
    virtual double calculatePerimeter() const;
    void writeQuestion(std::ostream& output) const override;
};

class TrapezoidQuestion : public ShapeQuestion
{
private:
    double topBase;
    double bottomBase;
    double height;
    double leftSide;
    double rightSide;
    void writeShape(std::ostream& output) const override;

public:
    TrapezoidQuestion();
    TrapezoidQuestion(
        int id,
        double top,
        double bottom,
        double trapezoidHeight,
        double left,
        double right);
    ~TrapezoidQuestion();

    bool setQuestion(
        int id,
        double top,
        double bottom,
        double trapezoidHeight,
        double left,
        double right);
    virtual double calculateArea() const;
    virtual double calculatePerimeter() const;
    void writeQuestion(std::ostream& output) const override;
};

#endif
