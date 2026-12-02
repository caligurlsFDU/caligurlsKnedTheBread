#pragma once
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

// knedDialogue
// Holds all of Kned's lines and picks which one to show.
// One function per moment (CALI-156); never changes money, stars, or orders.
//
// Members:
//   reactionLines   - 5 groups: Perfect, Good, Okay, Bad, Terrible
//   briefingLines   - 1 line per shift (Shifts 1-5)
//   eventLines      - 1 line per event + Normal Day
//   idleThoughts    - random between-customer lines
//   gameOverLines   - used when the player loses before the last shift
//   allRatings      - every sandwich rating this game (for the ending)
//   lastLineUsed    - last line shown per group (no repeats)
//   usedThisShift   - idle thoughts already shown this shift
//   warnedStars, warnedMoney - true once that warning showed this shift
//
// Functions (each returns the line it showed, or "" if Kned stayed quiet):
//   newGame()                                  - clears ratings for a fresh run
//   sayReaction(rating)                        - Moment 1: after a sandwich
//   sayBriefing(shift)                         - Moment 2: start of each shift
//   sayEvent(eventName)                        - Moment 3: event announced
//   maybeIdleThought()                         - Moment 4: between customers
//   checkWarnings(rating, money, bill, money?) - Moment 5: running low
//   sayEnding(finishedAllShifts)               - Moment 6: game ends

class knedDialogue {
public:
    // Star ratings (0-5) that decide the ending. Placeholders until the team decides.
    static constexpr double HIGH_RATING = 4.0;
    static constexpr double MIDDLE_RATING = 2.5;
    static constexpr double LOW_STAR_WARNING = 1.5;

    knedDialogue();                        // random seed (normal game)
    explicit knedDialogue(unsigned seed);  // fixed seed (testing)

    void newGame();
    std::string sayReaction(double rating);
    std::string sayBriefing(int shift);
    std::string sayEvent(const std::string& eventName);
    std::string maybeIdleThought();
    std::string checkWarnings(double shiftRating, double money,
        double bill, bool checkMoney);
    std::string sayEnding(bool finishedAllShifts);

    double getOverallRating() const;           // average of all sandwiches
    std::vector<std::string> allLines() const; // used by the test

private:
    enum Tier { PERFECT, GOOD, OKAY, BAD, TERRIBLE };

    std::vector<std::string> reactionLines[5];
    std::vector<std::string> briefingLines;
    std::map<std::string, std::string> eventLines;
    std::vector<std::string> idleThoughts;
    std::vector<std::string> gameOverLines;
    std::string starWarning, moneyWarning;
    std::string highEnding, middleEnding, lowEnding;

    std::vector<double> allRatings;
    std::map<std::string, int> lastLineUsed;  // group name -> index
    std::set<int> usedThisShift;              // idle thought indexes
    bool warnedStars = false;
    bool warnedMoney = false;

    std::mt19937 rng;

    void loadLines();
    std::string pickLine(const std::vector<std::string>& group,
        const std::string& groupName);
    std::string show(const std::string& line);
};