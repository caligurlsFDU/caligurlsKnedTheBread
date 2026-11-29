#pragma once
#include <string>
#include <vector>
#include "ingredientBook.h"

class Sandwich
{
public:
    Sandwich();

    void addIngredient(const std::string& ingredient);
	void removeIngredient(const std::string& ingredient);
    double giveCash(const std::vector<std::string>& correctIngredients,const ingredientBook& book);
    const std::vector<std::string>& getIngredients() const;

	bool matchesOrder(const std::vector<std::string>& correctIngredients) const;
	bool matchesOrder(const std::string& correctSandwich) const;
    
    double orderStars(const std::vector<std::string>& correctIngredients);
private:
    std::vector<std::string> ingredients;
};

