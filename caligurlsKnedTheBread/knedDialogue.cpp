#include "knedDialogue.h"
#include <cctype>
#include <iostream>

// ---------- Setup ----------

knedDialogue::knedDialogue() : rng(std::random_device{}()) {
    loadLines();
}

knedDialogue::knedDialogue(unsigned seed) : rng(seed) {
    loadLines();
}

// All of Kned's lines, copied from the Lore & Personality Bible.
// To add a line, just add another string to the right list.
void knedDialogue::loadLines() {
    reactionLines[PERFECT] = {
        "Five crumbs! FIVE! Frame it. Actually, don't, they'll eat it.",
        "That's the most beautiful thing I've seen since my own reflection.",
        "Nana Rye would weep. Happy tears. Probably.",
        "Somewhere, Clarice just felt a chill.",
        "This is why I rose from the oven.",
        "We rise!"
    };
    reactionLines[GOOD] = {
        "Solid. Not legendary, but solid.",
        "Four crumbs. The customer won't notice. I noticed.",
        "Close! That tomato was a little... enthusiastic.",
        "Good work. Don't let it go to your head. That's my job.",
        "Respectable. Nana would nod. Once."
    };
    reactionLines[OKAY] = {
        "It's... a sandwich. Technically.",
        "Three crumbs. We'll call it a learning experience.",
        "Did you read the ticket, or just vibe it?",
        "Read the ticket twice. Then once more, for me.",
        "The customer paid. That's... something."
    };
    reactionLines[BAD] = {
        "That is NOT what they ordered. That is a crime.",
        "I'm not mad. I'm just... crumbling inside.",
        "Two crumbs. And I'm being generous.",
        "Clarice is laughing at us right now. I can hear it.",
        "Who taught you sandwiches? A toaster?"
    };
    reactionLines[TERRIBLE] = {
        "WHAT. IS. THAT.",
        "I've seen better sandwiches in the trash. I live near the trash.",
        "Zero crumbs. I'm calling the dough fund for therapy.",
        "That customer is never coming back. I wouldn't either.",
        "I'm going stale just looking at it."
    };

    briefingLines = {
        "Big day! My charm, your hands. We rise!",
        "No guide today. Clarice took the menu board. Work from memory.",
        "She's got a neon sign. A NEON SIGN. We need perfect sandwiches.",
        "There's a green spot on the back shelf. Not on me. Yet.",
        "This is it. Everything we've baked comes down to tonight."
    };

    // Keys match the event names in eventManager::buildEventList()
    // (all capitals). sayEvent() capitalizes whatever it's given,
    // so "Black Friday" and "BLACK FRIDAY" both work.
    eventLines["BOGO"] =
        "Two sandwiches, one price! I drew the sign. Don't answer.";
    eventLines["MEAT MOUNTAIN"] =
        "The eaters are here. Pile it high. Higher. I want clouds.";
    eventLines["DRUNK DAY"] =
        "Happy 4th! Orders will be gibberish. Also, fireworks scare me.";
    eventLines["HEALTH INSPECTOR"] =
        "The Inspector. Act natural. I'll be a normal, non-talking loaf.";
    eventLines["BAZAAR BILLS"] =
        "Tariffs?! On FLOUR? That's basically a tax on my family.";
    eventLines["BLACK FRIDAY"] =
        "(tiny megaphone) DOUBLE CUSTOMERS. HALF PAY. KEEP UP!";
    eventLines["NORMAL DAY"] =
        "A normal day. Too normal. I'm watching the toaster.";

    idleThoughts = {
        "Do you think croutons dream? I think they dream of soup.",
        "Gerald the pickle jar looks sad today. Say something nice.",
        "Roses are red, rye bread is brown, I'm the finest loaf in town.",
        "If I sit very still, customers think I'm decor. Best trick.",
        "One day I will bake the moon. Mark my words.",
        "Fun fact: I'm 3% sourdough starter and 97% confidence."
    };

    starWarning = "Our stars are dropping. I can feel myself going stale.";
    moneyWarning = "The dough fund is looking flat. Real flat.";

    highEnding = "Best bakery in town! Clarice who? ...Fine, I'll send a muffin.";
    middleEnding = "No crowds. No mold. In bread years, that's a dynasty.";
    lowEnding = "We made it... barely. Is it getting fuzzy in here?";

    gameOverLines = {
        "My bakery... closed. Wake me when someone needs croutons.",
        "You tried. I tried. The sandwiches did not.",
        "Clarice is buying my oven. The Great Molding is coming for me."
    };
}

// ---------- The six moments ----------

// Call at the start of every run (so a restarted game starts fresh).
void knedDialogue::newGame() {
    allRatings.clear();
    usedThisShift.clear();
    warnedStars = false;
    warnedMoney = false;
}

// Moment 1: after a sandwich is served.
// rating = the 0-5 star rating Game::serveCustomer() returns
// (it comes from Sandwich::orderStars, in steps of 0.5).
std::string knedDialogue::sayReaction(double rating) {
    allRatings.push_back(rating);  // remembered for the ending

    Tier tier;
    if (rating >= 5.0)       tier = PERFECT;
    else if (rating >= 4.0)  tier = GOOD;
    else if (rating >= 2.5)  tier = OKAY;
    else if (rating > 0.0)   tier = BAD;
    else                     tier = TERRIBLE;

    std::string groupName = "reaction" + std::to_string(tier);
    return show(pickLine(reactionLines[tier], groupName));
}

// Moment 2: start of each shift (shift is 1-5).
// Also resets the "once per shift" rules for idle thoughts and warnings.
std::string knedDialogue::sayBriefing(int shift) {
    usedThisShift.clear();
    warnedStars = false;
    warnedMoney = false;

    if (shift < 1 || shift >(int)briefingLines.size()) return "";
    return show(briefingLines[shift - 1]);
}

// Moment 3: daily event announced. Call this BEFORE the event's rule text.
std::string knedDialogue::sayEvent(const std::string& eventName) {
    std::string key = eventName;
    for (char& c : key) c = (char)std::toupper((unsigned char)c);

    auto found = eventLines.find(key);
    if (found == eventLines.end()) return "";  // unknown event: stay quiet
    return show(found->second);
}

// Moment 4: between customers. 1-in-3 chance, no repeats in a shift.
std::string knedDialogue::maybeIdleThought() {
    std::uniform_int_distribution<int> roll(1, 3);
    if (roll(rng) != 1) return "";

    // Collect the thoughts not used yet this shift.
    std::vector<int> unused;
    for (int i = 0; i < (int)idleThoughts.size(); i++) {
        if (usedThisShift.count(i) == 0) unused.push_back(i);
    }
    if (unused.empty()) return "";

    std::uniform_int_distribution<int> pick(0, (int)unused.size() - 1);
    int chosen = unused[pick(rng)];
    usedThisShift.insert(chosen);
    return show(idleThoughts[chosen]);
}

// Moment 5: call after each serve.
// shiftRating = the shift's average star rating so far
// checkMoney  = only true once the shift is far enough along that being
//               short on the bill actually means trouble
// Each warning shows at most once per shift.
std::string knedDialogue::checkWarnings(double shiftRating, double money,
    double bill, bool checkMoney) {
    std::string said;
    if (shiftRating <= LOW_STAR_WARNING && !warnedStars) {
        said += show(starWarning);
        warnedStars = true;
    }
    if (checkMoney && money < bill && !warnedMoney) {
        said += show(moneyWarning);
        warnedMoney = true;
    }
    return said;
}

// Moment 6: game ends.
// The ending uses the average of every sandwich served this game.
std::string knedDialogue::sayEnding(bool finishedAllShifts) {
    if (!finishedAllShifts) return show(pickLine(gameOverLines, "gameOver"));

    double overall = getOverallRating();
    if (overall >= HIGH_RATING)   return show(highEnding);
    if (overall >= MIDDLE_RATING) return show(middleEnding);
    return show(lowEnding);
}

double knedDialogue::getOverallRating() const {
    if (allRatings.empty()) return 0.0;
    double total = 0;
    for (double r : allRatings) total += r;
    return total / allRatings.size();
}

// ---------- Helpers ----------

// Picks a random line, but never the same one as last time in this group.
std::string knedDialogue::pickLine(const std::vector<std::string>& group,
    const std::string& groupName) {
    if (group.empty()) return "";
    if (group.size() == 1) return group[0];

    std::uniform_int_distribution<int> pick(0, (int)group.size() - 1);
    int last = lastLineUsed.count(groupName) ? lastLineUsed[groupName] : -1;
    int i;
    do {
        i = pick(rng);
    } while (i == last);

    lastLineUsed[groupName] = i;
    return group[i];
}

// Prints the line with Kned's name in front.
std::string knedDialogue::show(const std::string& line) {
    if (line.empty()) return "";
    std::cout << "Kned: \"" << line << "\"\n";
    return line;
}

std::vector<std::string> knedDialogue::allLines() const {
    std::vector<std::string> all;
    for (const auto& group : reactionLines)
        all.insert(all.end(), group.begin(), group.end());
    all.insert(all.end(), briefingLines.begin(), briefingLines.end());
    for (const auto& entry : eventLines) all.push_back(entry.second);
    all.insert(all.end(), idleThoughts.begin(), idleThoughts.end());
    all.insert(all.end(), gameOverLines.begin(), gameOverLines.end());
    all.push_back(starWarning);
    all.push_back(moneyWarning);
    all.push_back(highEnding);
    all.push_back(middleEnding);
    all.push_back(lowEnding);
    return all;
}