#pragma once
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

// knedDialogue
// Holds all of Kned's lines and picks which one to show.
// Never changes money, stars, or orders.
//
// Members:
//   originLines     - intro story, typed out slowly at game start
//   tipLines        - Shift 1 tips, shown in order (one per customer)
//   reactionLines   - 5 groups: Perfect, Good, Okay, Bad, Terrible
//   briefingLines   - 2-4 lines per shift (Shifts 1-10): why it's harder now
//   eventLines      - 1 line per event + Normal Day
//   idleThoughts    - random between-customer lines
//   deathLines      - fail ending: The Great Molding takes Kned
//   highWinLines, winLines - success endings
//   winBanner, loseBanner  - end screens so the player knows they won or lost
//   allRatings      - every sandwich rating this game (for the ending)
//   lastLineUsed    - last line shown per group (no repeats)
//   usedThisShift   - idle thoughts already shown this shift
//   nextTip         - which tip comes next
//   warnedStars, warnedMoney - true once that warning showed this shift
//   textDelayMs     - typewriter speed for slow lines (0 = instant)
//                     (any key skips to the end of the passage)
//
// Functions (each returns the text it showed, or "" if Kned stayed quiet):
//   newGame()                                  - resets everything for a fresh run
//   sayOrigin()                                - game start: slow-typed origin story
//   sayTip(shift)                              - before each Shift 1 customer
//   sayReaction(rating)                        - after a sandwich is served
//   sayBriefing(shift)                         - start of each shift
//   sayEvent(eventName)                        - daily event announced
//   maybeIdleThought()                         - between customers
//   checkWarnings(rating, money, bill, money?) - running low
//   sayEnding(survivedAllShifts)               - win/lose screen, then fail = Kned dies,
//                                                success = he keeps the bakery
//   setTextDelay(ms)                           - change typewriter speed (tests use 0)

class knedDialogue {
public:
    // Average star rating (0-5) for the best ending. Placeholder until the team decides.
    static constexpr double HIGH_RATING = 4.0;
    static constexpr double LOW_STAR_WARNING = 1.5;

    knedDialogue();                        // random seed (normal game)
    explicit knedDialogue(unsigned seed);  // fixed seed (testing)

    void newGame();
    std::string sayOrigin();
    std::string sayTip(int shift);
    std::string sayReaction(double rating);
    std::string sayBriefing(int shift);
    std::string sayEvent(const std::string& eventName);
    std::string maybeIdleThought();
    std::string checkWarnings(double shiftRating, double money,
        double bill, bool checkMoney);
    std::string sayEnding(bool survivedAllShifts);

    void setTextDelay(int ms) { textDelayMs = ms; }
    double getOverallRating() const;           // average of all sandwiches
    std::vector<std::string> allLines() const; // used by the test

private:
    enum Tier { PERFECT, GOOD, OKAY, BAD, TERRIBLE };

    std::vector<std::string> originLines;
    std::vector<std::string> tipLines;
    std::vector<std::string> reactionLines[5];
    std::vector<std::vector<std::string>> briefingLines;
    std::map<std::string, std::string> eventLines;
    std::vector<std::string> idleThoughts;
    std::vector<std::string> deathLines, highWinLines, winLines;
    std::string winBanner, loseBanner;  // end screens: happy Kned / moldy Kned
    std::string starWarning, moneyWarning;

    std::vector<double> allRatings;
    std::map<std::string, int> lastLineUsed;  // group name -> index
    std::set<int> usedThisShift;              // idle thought indexes
    int nextTip = 0;
    bool warnedStars = false;
    bool warnedMoney = false;
    int textDelayMs = 35;

    std::mt19937 rng;

    void loadLines();
    std::string pickLine(const std::vector<std::string>& group,
        const std::string& groupName);
    std::string show(const std::string& line);
    std::string showAll(const std::vector<std::string>& lines);
    std::string slowPrintAll(const std::vector<std::string>& lines);
    bool skipPressed();
    void clearKeyBuffer();
};