#include <QCoreApplication>
#include <QCommandLineParser>
#include <QTextStream>
#include "Games/SaveApple/Model/SaveAppleModel.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName("TypingGameConsoleTest");

    QCommandLineParser parser;
    parser.setApplicationDescription("Command-line test for SaveAppleModel");

    QCommandLineOption levelOption("level", "Game level (1-10)", "level", "1");
    QCommandLineOption modeOption("mode", "Mode: standard|custom", "mode", "standard");
    QCommandLineOption inputOption("input", "Comma-separated keys (A,B,..)", "input", "");
    parser.addOption(levelOption);
    parser.addOption(modeOption);
    parser.addOption(inputOption);
    parser.addHelpOption();
    parser.process(app);

    int level = parser.value(levelOption).toInt();
    QString mode = parser.value(modeOption);
    QStringList keys = parser.value(inputOption).split(",", Qt::SkipEmptyParts);

    SaveAppleModel model;
    QTextStream out(stdout);

    if (mode == "standard") {
        model.setLevel(level);
        model.applyStandardModeSettings();
    } else {
        model.applySettings(5, 5, 20, 10);
    }

    model.startNewGame();
    out << "Level: " << model.level()
        << " Target: " << model.targetScore()
        << " MaxMiss: " << model.maxMiss() << Qt::endl;

    for (const QString& key : keys) {
        if (key.isEmpty()) continue;
        QChar c = key.at(0).toUpper();
        model.handleKeyPress(c);
        model.updateFrame(0.016, 600, 20, 1024);

        out << "Key: " << c
            << " Score: " << model.score()
            << " Miss: " << model.miss() << Qt::endl;

        if (model.isGameOver()) {
            out << "Game Over!" << Qt::endl;
            break;
        }
    }

    return 0;
}