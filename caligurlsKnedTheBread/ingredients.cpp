//CALI 46 branch created
 
#include "ingredients.h"
#include <algorithm>
#include <cctype>
#include <vector>

const int num_ingredients = 10;

const std::string ingredientNames[num_ingredients + 1] =
{
    "",                // 0 - unused (0 means "remove" in the menu)
    "White Bread",     // 1
	"Wheat Bread",     // 2 this is like brown bread, but we can call it wheat bread to make it more clear for the player
    "Ham",             // 3
    "Turkey",          // 4
    "Roast Beef",      // 5
    "American Cheese", // 6
    "Swiss Cheese",    // 7
    "Lettuce",         // 8
    "Tomato",          // 9
    "Mayo"             // 10
};

const std::vector<std::vector<std::string>> ingredientAliases =
{
    //alternate ingredient names go here. blank alias table
    { },                       // 0 unused
    { },                       // 1
    { },                       // 2
    { },                       // 3
    { },                       // 4
    { },                       // 5
    { },                       // 6
    { },                       // 7
    { },                       // 8
    { },                       // 9
    { }                        // 10
};

Ingredient ingredients::fromNumber(int number)
{
    if (isValidIngredient(number))
    {
        return static_cast<Ingredient>(number);
    }
    return Ingredient::INVALID;
}


std::string ingredients::sanitize(const std::string& input)
{
    std::string result;
    for (unsigned char c : input)
    {
        if (std::isalpha(c))
            result += static_cast<char>(std::tolower(c));
    }
    return result;
}

Ingredient ingredients::fromText(const std::string& input)
{
    std::string cleaned = sanitize(input);

    if (cleaned.empty())
        return Ingredient::INVALID;

    for (int i = 1; i <= num_ingredients; i++)
    {
        // Check official ingredient name
        if (sanitize(ingredientNames[i]) == cleaned)
            return static_cast<Ingredient>(i);

        // Check alternate ingredient names
        if (i < static_cast<int>(ingredientAliases.size()))
        {
            for (const std::string& alias : ingredientAliases[i])
            {
                if (sanitize(alias) == cleaned)
                    return static_cast<Ingredient>(i);
            }
        }
    }

    return Ingredient::INVALID;
}

const double ingredientPrices[num_ingredients + 1] =
{
    0.00, //unused 0
    1.00, //established price of white bread 1
    1.00, //price of wheat bread 2
    1.00, //price of ham 3
    1.00, //price of turkey 4
    1.00, //price of roast beef 5
    0.50, //price of american cheese 6
    0.50, //price of swiss cheese 7
    0.75, //price of lettuce 8
    0.75, //price of tomato 9
    0.50, //price of mayo 10

};

bool ingredients::isValidIngredient(int number)
{
    return number >= 1 && number <= num_ingredients;
}

std::string ingredients::getIngredientName(int number)
{
    if (!isValidIngredient(number))
    {
        return "Unknown";
    }
    return ingredientNames[number];
}

std::string ingredients::getIngredientListText()
{
    std::string text;

    for (int i = 1; i <= num_ingredients; i++)
    {
        text += std::to_string(i) + ". " + ingredientNames[i] + "\n";
    }

    text += "0. Remove an ingredient\n";
    return text;
}

double ingredients::getIngredientPrice(int number)
{
    if (!isValidIngredient(number))
    {
        return 0.0;
    }
    return ingredientPrices[number];
}

double ingredients::getIngredientPrice(const std::string& name)
{
    for (int i = 1; i <= num_ingredients; i++)
    {
        if (ingredientNames[i] == name)
        {
            return ingredientPrices[i];
        }
    }
    return 0.0;  // unknown ingredient
}