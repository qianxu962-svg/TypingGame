#include "TypingGame.h"
#include <QtWidgets/QApplication>
#include <QMessageBox>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    try {
        TypingGame window;
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        qCritical() << "Exception:" << e.what();
        QMessageBox::critical(nullptr, "Fatal Error", e.what());
        return 1;
    } catch (...) {
        qCritical() << "Unknown exception";
        QMessageBox::critical(nullptr, "Fatal Error", "Unknown error occurred.");
        return 1;
    }
}
