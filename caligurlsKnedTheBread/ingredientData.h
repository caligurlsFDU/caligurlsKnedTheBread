#pragma once
#include <string>
#include <vector>
#include "category.h"

/// @struct IngredientData
/// @brief One row of the code word table
/// Members:
/// -std::string realName - exact name the player types ("Roast Beef")
/// -Category category - which group it belongs to (Category::Meat)
/// -std::vector<std::string> codeWords - 2 to 3 code words
/// - int unlockShift - the earliest shift the ingredient can be used in an order (default 1, meaning all shifts)
/// int priceCents - the price of the ingredient in cents (default 0, meaning free)
/// std::vector<std::string> aliases - alternate names the player can type to add the ingredient to a sandwich (e.g., "Turkey Breast" can also be added by typing "Turkey")
struct IngredientData 
{
    std::string realName;
    Category category;
    std::vector<std::string> codeWords;
    int unlockShift = 1;
    int priceCents = 0;
    std::vector<std::string> aliases;
};

/// @struct PickedItem
/// @brief One ingredient chosen for an order, plus the code word picked for it
/// Members:
/// -const IngredientData* ingredient - points into IngredientBook's list
/// -std::string codeWord - the code word shown in the sentence
struct PickedItem 
{
    const IngredientData* ingredient;
    std::string codeWord;
};

