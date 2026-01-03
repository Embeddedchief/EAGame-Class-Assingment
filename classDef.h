#ifndef STUMPERXGAME_H
#define STUMPERXGAME_H

#include <string>
#include <vector>

// Forward declarations
class Player;
class Round;
class Scenario;
class DifficultyStrategy;

//Difficulty Interface

class DifficultyStrategy {
public:
    virtual ~DifficultyStrategy() = default;

    virtual int adjustTime(int baseTime) = 0;
    virtual int adjustScore(int baseScore) = 0;
    virtual int adjustComplexity(int baseComplexity) = 0;
};

// Concrete Difficulty Strategies
class EasyDifficulty : public DifficultyStrategy {
public:
    int adjustTime(int baseTime) override;
    int adjustScore(int baseScore) override;
    int adjustComplexity(int baseComplexity) override;
};

class MediumDifficulty : public DifficultyStrategy {
public:
    int adjustTime(int baseTime) override;
    int adjustScore(int baseScore) override;
    int adjustComplexity(int baseComplexity) override;
};

class HardDifficulty : public DifficultyStrategy {
public:
    int adjustTime(int baseTime) override;
    int adjustScore(int baseScore) override;
    int adjustComplexity(int baseComplexity) override;
};

/*
 * Scenario represents a decision-based challenge
 */
class Scenario {
private:
    std::string description;
    std::vector<std::string> options;
    int correctAnswerIndex;

public:
    Scenario(const std::string& desc,
             const std::vector<std::string>& opts,
             int correctIndex);

    void present() const;
    bool validateChoice(int choiceIndex) const;
};

/*
 * Challenge ties together scenario and difficulty logic
 */
class Challenge {
private:
    Scenario* scenario;
    DifficultyStrategy* difficultyStrategy;

public:
    Challenge(Scenario* scenario,
              DifficultyStrategy* strategy);

    void generateDecision();
    bool evaluateDecision(int playerChoice);
};

/*
 * Round controls timing and pacing
 */
class Round {
private:
    int duration;
    int roundNumber;
    std::vector<Challenge*> challenges;

public:
    Round(int duration, int roundNumber);

    void start();
    void end();
};

/*
 * Player tracks progression and skill growth
 */
class Player {
private:
    int xp;
    int skillRating;

public:
    Player();

    void gainXP(int amount);
    void updateSkill();
    int getSkillRating() const;
};

/*
 * Main game controller for StumperX
 */
class StumperXGame {
private:
    Player* player;
    std::vector<Round*> rounds;
    int currentRoundIndex;
    int totalScore;

public:
    StumperXGame(Player* player);

    void startGame();
    void nextRound();
    void endGame();
};

#endif // STUMPERXGAME_H
