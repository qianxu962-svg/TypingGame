#include <gtest/gtest.h>
#include <QSignalSpy>
#include "Games/SaveApple/Model/SaveAppleModel.h"

class SaveAppleModelTest : public ::testing::Test {
protected:
    void SetUp() override {
        model = new SaveAppleModel;
    }
    void TearDown() override {
        delete model;
    }
    SaveAppleModel* model;
};

TEST_F(SaveAppleModelTest, InitialState) {
    EXPECT_EQ(model->score(), 0);
    EXPECT_EQ(model->miss(), 0);
    EXPECT_EQ(model->level(), 1);
    EXPECT_FALSE(model->isGameOver());
}

TEST_F(SaveAppleModelTest, Level5Difficulty) {
    model->setLevel(5);
    model->applyStandardModeSettings();
    EXPECT_EQ(model->targetScore(), 30);
    EXPECT_EQ(model->maxMiss(), 7);
}

TEST_F(SaveAppleModelTest, Level10Difficulty) {
    model->setLevel(10);
    model->applyStandardModeSettings();
    EXPECT_EQ(model->targetScore(), 55);
    EXPECT_EQ(model->maxMiss(), 5);
}

TEST_F(SaveAppleModelTest, HitExistingApple) {
    model->startNewGame();
    model->addTestApple('A', 50, 10, 2.0);
    model->handleKeyPress('A');
    EXPECT_EQ(model->score(), 1);
}

TEST_F(SaveAppleModelTest, AppleMissed) {
    model->startNewGame();
    model->addTestApple('B', 50, 500, 10.0);
    model->updateFrame(0.1, 550, 20, 1024);
    EXPECT_EQ(model->miss(), 1);
}

TEST_F(SaveAppleModelTest, HitOneOfDuplicateLetters) {
    model->startNewGame();
    model->addTestApple('A', 100, 10, 2.0);
    model->addTestApple('A', 200, 20, 2.0);
    model->handleKeyPress('A');
    EXPECT_EQ(model->score(), 1);
    ASSERT_EQ(model->apples().size(), 1);
    EXPECT_EQ(model->apples().at(0).letter, 'A');
}

TEST_F(SaveAppleModelTest, IsGameOverWhenWin) {
    model->setLevel(1);
    model->applyStandardModeSettings();
    model->startNewGame();
    for (int i = 0; i < 10; ++i) {
        model->addTestApple(static_cast<QChar>('A' + i), 100 + i*20, 10, 2.0);
        model->handleKeyPress(static_cast<QChar>('A' + i));
    }
    model->updateFrame(0.016, 550, 20, 1024);
    EXPECT_TRUE(model->isGameOver());
}

TEST_F(SaveAppleModelTest, IsGameOverWhenLose) {
    model->setLevel(1);
    model->applyStandardModeSettings();
    model->startNewGame();
    for (int i = 0; i < 10; ++i) {
        model->addTestApple(static_cast<QChar>('A' + i), 512, 500, 10.0);
        model->updateFrame(0.1, 550, 20, 1024);
    }
    EXPECT_TRUE(model->isGameOver());
}

TEST_F(SaveAppleModelTest, WinSignalCarriesCorrectAccuracy) {
    QSignalSpy spy(model, &SaveAppleModel::gameFinished);
    model->setLevel(1);
    model->applyStandardModeSettings();
    model->startNewGame();

    for (int i = 0; i < 9; ++i) {
        model->addTestApple(static_cast<QChar>('A' + i), 100 + i*20, 10, 2.0);
        model->handleKeyPress(static_cast<QChar>('A' + i));
    }

    model->addTestApple('Z', 512, 500, 10.0);
    model->updateFrame(0.1, 550, 20, 1024);

    model->addTestApple('W', 200, 10, 2.0);
    model->handleKeyPress('W');

    model->updateFrame(0.016, 550, 20, 1024);

    ASSERT_EQ(spy.count(), 1);
    auto args = spy.takeFirst();
    EXPECT_TRUE(args.at(0).toBool());
    int accuracy = args.at(2).toInt();
    EXPECT_EQ(accuracy, 90);
}
