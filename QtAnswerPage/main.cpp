#include "answerwindow.h"

#include <QApplication>

#include <cstdlib>
#include <ctime>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    AnswerWindow window;
    window.show();
    return app.exec();
}
