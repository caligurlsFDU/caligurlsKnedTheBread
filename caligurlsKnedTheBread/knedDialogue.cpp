#include "knedDialogue.h"
#include <cctype>
#include <chrono>
#include <iostream>
#include <thread>

// Windows-only key check (_kbhit / _getch). The game already uses
// system("cls"), so it runs on Windows. The #ifdef lets the test build
// elsewhere; there, the skip just never triggers.
#ifdef _WIN32
#include <conio.h>
#endif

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
    originLines = {
        "A storm. A bolt of lightning. An oven that baked a little too well.",
        "By morning, a loaf of sourdough had opinions. He called himself Kned.",
        "Old Nana Rye left him her bakery. Kned was ready to rise.",
        "There was just one problem: Croissant Clarice.",
        "The snootiest pastry in town runs the fancy cafe across the street.",
        "She also owns Kned's building, and she wants it for her cafe.",
        "She gave him ten nights to pay his own bills... or lose it all.",
        "Kned can't hold a knife. That's where you come in."
    };

    tipLines = {
        "Orders use code words. Figure out what they really mean.",
        "Pick ingredients by number. Press 11 when you're done.",
        "Learn the names. I don't trust Clarice around that menu board.",
        "Under 15 seconds earns a Quick bonus. Over 30 costs you."
    };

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

    // Two lines per shift (Shifts 1-10). Each one explains why this shift
    // is harder. Shifts 1-7 match the new bill utilities::generateCosts adds;
    // 8-10 have no new bill, so the pressure comes from the story instead.
    briefingLines = {
        { "Clarice gave us ten nights to prove my bakery pays its bills.",
          "Tonight's easy: one bill, and I'll walk you through it. We rise!" },
        { "Clarice took the menu board last night. Says it's 'building property.'",
          "And I can't point at ingredients for you. No arms, remember?",
          "So I'm done hand-holding you. Type the names yourself.",
          "Oh, and she turned the water on. That's a new bill." },
        { "Word's out about my bakery. Clarice noticed. Electricity's on now.",
          "More bills, same crumbs. Make every sandwich count." },
        { "Clarice put fancy new fillings on her menu. So I ordered some too.",
          "New ingredients tonight. Learn them fast. No menu, remember?",
          "And the gas is on now. Clarice says the oven isn't free.",
          "Keep the dough fund up. I mean it." },
        { "Internet bill? I don't even have a phone. I'm bread.",
          "Halfway there. Five nights down, five to go." },
        { "Clarice is charging us for groceries now. We're a BAKERY.",
          "Every night the bill gets heavier. Keep up." },
        { "Miscellaneous fees. She won't even say what they're for.",
          "That's every bill there is. It only gets tighter from here." },
        { "There's a green spot on the back shelf. Not on me. Yet.",
          "Three nights left. Every star counts now." },
        { "The green spot is spreading. I can feel it in my crust.",
          "Two nights. Don't you dare slow down." },
        { "Last night. Clarice decides at closing if my bakery stays.",
          "Pay tonight's bills and we keep it. Fail, and... I'd rather not." }
    };

    // Keys match the event names in eventManager::buildEventList().
    // sayEvent() capitalizes whatever it's given, so any capitals work.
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

    // End screens. Same box style as the game's other screens.
    winBanner =
        "\n"
        "╔══════════════════════════════════════╗\n"
        "║          YOU SAVED THE BAKERY!       ║\n"
        "║      10 nights. Every bill paid.     ║\n"
        "╚══════════════════════════════════════╝\n"
        "               _______\n"
        "              /       \\\n"
        "             |  ^   ^  |\n"
        "             |   \\_/   |\n"
        "              \\_______/\n\n";
    loseBanner =
        "\n"
        "╔══════════════════════════════════════╗\n"
        "║         THE BAKERY HAS CLOSED        ║\n"
        "║        Kned couldn't be saved.       ║\n"
        "╚══════════════════════════════════════╝\n"
        "               _______\n"
        "              / % . % \\\n"
        "             |  x   x  |\n"
        "             | % ___ % |\n"
        "              \\_%___%_/\n\n";

    // Fail: the player couldn't pay a night's bills. Kned dies.
    deathLines = {
        "The dough fund's empty. Clarice is changing the locks.",
        "It's getting cold... and fuzzy... is that green?",
        "The Great Molding has taken Kned the Bread."
    };
    // Success: every bill paid for all five nights.
    highWinLines = {
        "Every bill paid, and they LOVED us. Clarice handed over the keys.",
        "Kned's Bakery is ours. We rise, forever!"
    };
    winLines = {
        "Every bill paid. Clarice renewed the lease, grumbling.",
        "I live to bake another day. We rise!"
    };
}

// Call at the start of every run (so a restarted game starts fresh).
void knedDialogue::newGame() {
    allRatings.clear();
    usedThisShift.clear();
    nextTip = 0;
    warnedStars = false;
    warnedMoney = false;
}

// ---------- Kned's moments ----------

// Game start: the origin story, typed out one letter at a time.
std::string knedDialogue::sayOrigin() {
    return slowPrintAll(originLines);
}

// Before each customer on Shift 1: the next tip, in order.
// After Shift 1 (or once the tips run out) Kned stays quiet.
std::string knedDialogue::sayTip(int shift) {
    if (shift != 1 || nextTip >= (int)tipLines.size()) return "";
    return show("Tip: " + tipLines[nextTip++]);
}

// After a sandwich is served.
// rating = the 0-5 star rating Game::serveCustomer() returns.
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

// Start of each shift (1-5): two lines on why tonight is harder.
// Also resets the "once per shift" rules for idle thoughts and warnings.
std::string knedDialogue::sayBriefing(int shift) {
    usedThisShift.clear();
    warnedStars = false;
    warnedMoney = false;

    if (shift < 1 || shift >(int)briefingLines.size()) return "";
    return showAll(briefingLines[shift - 1]);
}

// Daily event announced. Call this BEFORE the event's rule text.
std::string knedDialogue::sayEvent(const std::string& eventName) {
    std::string key = eventName;
    for (char& c : key) c = (char)std::toupper((unsigned char)c);

    auto found = eventLines.find(key);
    if (found == eventLines.end()) return "";  // unknown event: stay quiet
    return show(found->second);
}

// Between customers. 1-in-3 chance, no repeats in a shift.
std::string knedDialogue::maybeIdleThought() {
    std::uniform_int_distribution<int> roll(1, 3);
    if (roll(rng) != 1) return "";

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

// After each serve. Each warning shows at most once per shift.
// checkMoney = only true once the shift is far enough along to matter.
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

// Game ends.
// Fail (couldn't pay the bills) = sad banner, then Kned dies, typed out slowly.
// Success = happy banner, then he keeps the bakery; great stars = best version.
std::string knedDialogue::sayEnding(bool survivedAllShifts) {
    if (!survivedAllShifts) {
        std::cout << loseBanner;
        return slowPrintAll(deathLines);
    }
    std::cout << winBanner;
    if (getOverallRating() >= HIGH_RATING) return showAll(highWinLines);
    return showAll(winLines);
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

// Prints one line with Kned's name in front.
std::string knedDialogue::show(const std::string& line) {
    if (line.empty()) return "";
    std::cout << "Kned: \"" << line << "\"\n";
    return line;
}

// Prints several lines as one speech (name shown once).
std::string knedDialogue::showAll(const std::vector<std::string>& lines) {
    std::string all;
    for (size_t i = 0; i < lines.size(); i++) {
        std::cout << (i == 0 ? "Kned: \"" : "       ") << lines[i]
            << (i + 1 == lines.size() ? "\"" : "") << "\n";
        all += lines[i] + "\n";
    }
    return all;
}

// Typewriter effect: prints several lines one letter at a time.
// Pressing any key prints the rest of the passage instantly.
// std::flush makes each letter appear right away instead of all at once.
std::string knedDialogue::slowPrintAll(const std::vector<std::string>& lines) {
    std::string all;
    bool skipping = (textDelayMs <= 0);  // tests use 0 = instant

    clearKeyBuffer();  // ignore keys pressed before the text started
    if (!skipping) std::cout << "(Press any key to skip)\n\n";

    for (const std::string& line : lines) {
        for (char c : line) {
            std::cout << c << std::flush;
            if (!skipping) {
                if (skipPressed()) skipping = true;  // dump the rest at once
                else std::this_thread::sleep_for(std::chrono::milliseconds(textDelayMs));
            }
        }
        std::cout << "\n";
        all += line + "\n";

        // Short pause between lines, checked in small steps so a key
        // press still skips right away.
        for (int waited = 0; !skipping && waited < textDelayMs * 10; waited += 10) {
            if (skipPressed()) skipping = true;
            else std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    return all;
}

// True if the player pressed a key. Also removes that key so it
// doesn't leak into the next input prompt.
bool knedDialogue::skipPressed() {
#ifdef _WIN32
    if (_kbhit()) {
        clearKeyBuffer();
        return true;
    }
#endif
    return false;
}

// Throws away any keys waiting to be read.
void knedDialogue::clearKeyBuffer() {
#ifdef _WIN32
    while (_kbhit()) _getch();
#endif
}

std::vector<std::string> knedDialogue::allLines() const {
    std::vector<std::string> all;
    all.insert(all.end(), originLines.begin(), originLines.end());
    for (const auto& tip : tipLines) all.push_back("Tip: " + tip);
    for (const auto& group : reactionLines)
        all.insert(all.end(), group.begin(), group.end());
    for (const auto& b : briefingLines) all.insert(all.end(), b.begin(), b.end());
    for (const auto& entry : eventLines) all.push_back(entry.second);
    all.insert(all.end(), idleThoughts.begin(), idleThoughts.end());
    all.insert(all.end(), deathLines.begin(), deathLines.end());
    all.insert(all.end(), highWinLines.begin(), highWinLines.end());
    all.insert(all.end(), winLines.begin(), winLines.end());
    all.push_back(starWarning);
    all.push_back(moneyWarning);
    return all;
}