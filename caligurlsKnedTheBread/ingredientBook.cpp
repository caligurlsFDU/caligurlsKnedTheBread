#include "ingredientBook.h"
#include "ingredients.h"

//constructor calls loadIngredients() to fill the list
ingredientBook::ingredientBook() 
{
    loadIngredients();
}

// adds all 10 ingredients real name, ingredient category, and code words to allIngredients vector
// clears the vector first so calling this twice can't create duplicates
void ingredientBook::loadIngredients()
{
	allIngredients = {{ 

            // BREAD
            { "White Bread", Category::Bread,
                { "pale stuff", "ghost-colored slices", "plain pasty slices", "the white loaf that never got a tan", "printer paper bread" }, 1, 100, {"White"} },

            { "Wheat Bread", Category::Bread,
                { "brown grainy slices", "healthy-looking brown slices", "the loaf that kept its bran" }, 3, 125, {"Whole Wheat Bread", "Wheat", "Whole Wheat"} },

            { "Submarine Roll", Category::Bread,
                { "underwater bread", "the edible U-boat", "the roll with a periscope", "the Navy's favorite sandwich roll" }, 2, 150, {"Sub Roll", "Hoagie Roll", "Hero Roll", "Sub Bun"} },

            { "Pretzel Bun", Category::Bread,
                { "the salty knot's round cousin", "the knot that forgot how to tie itself", "the beer garden's favorite bun" }, 2, 175, {"Pretzel Roll"} },

            { "Sourdough", Category::Bread,
                { "the tangy loaf with an attitude", "the bread with a living starter" }, 4, 150, {"Sourdough Bread"} },

            { "Ciabatta", Category::Bread,
                { "the Italian slipper", "the loaf named after footwear" }, 5, 175, {"Ciabatta Bread", "Ciabatta Roll"} },

            { "Rye Bread", Category::Bread,
                { "the loaf that rhymes with sky", "the questioning bread" }, 6, 125, {"Rye"} },

            { "Potato Bread", Category::Bread,
                { "the couch potato's loaf", "the bread that could've been fries" }, 7, 125, {"Potato Bun"} },

            { "Italian Bread", Category::Bread,
                { "the boot-shaped country's classic loaf", "il bread d'Italia" }, 8, 150, {"Italian"} },

            { "Baguette", Category::Bread,
                { "the French breadstick on steroids", "the Parisian sword", "the edible baseball bat" }, 9, 175, {"French Baguette"} },

            { "Texas Toast", Category::Bread,
                { "the Lone Star State's slices", "the double-thick cowboy slices", "the yeehaw toast" }, 10, 125, {"Texas Toast"} },

                // MEAT
                { "Ham", Category::Meat,
                    { "the pig", "oink-oink meat", "pink pork" }, 1, 150 },

                { "Turkey", Category::Meat,
                    { "the Thanksgiving bird", "the gobble-gobble bird", "Istanbul slices", "the bird that fears November", "the presidentially pardoned protein" }, 3, 175, {"Turkey Breast"} },

                { "Roast Beef", Category::Meat,
                    { "the moo meat", "the slow-cooked cow", "the oven-roasted cow in thin slices" }, 1, 200, {"Beef"} },

                { "Bologna", Category::Meat,
                    { "nonsense", "the lunch meat that doubles as a lie", "the deli meat with the silent G" }, 3, 300, {"Baloney"} },

                { "Bacon", Category::Meat,
                    { "the crispy strip", "the breakfast pig", "the sizzle that wakes the house", "the pork-flavored alarm clock", "the pig's crispy breakfast strips" }, 2, 175, {"Bacon Strip", "Bacon Strips"} },

                { "Salami", Category::Meat,
                    { "the speckled Italian meat", "the cured sausage with fat freckles" }, 4, 175 },

                { "Meatballs", Category::Meat,
                    { "the spaghetti escapees", "the edible bowling balls", "the protein planets" }, 5, 150, {"Meatball"} },

                { "Pepperoni", Category::Meat,
                    { "the pizza's favorite meaty polka dots", "the little red pizza coins", "the spicy circles that curl into little cups" }, 7, 150 },

                { "Pastrami", Category::Meat,
                    { "the cured cow wearing a pepper jacket", "the smoked pepper-crusted deli beef" }, 6, 225 },

                { "Salmon", Category::Meat,
                    { "the pink river athlete", "the pretty-colored fish" }, 8, 200 },

                { "Tuna Salad", Category::Meat,
                    { "the canned swimmer's creamy makeover", "the ocean's answer to egg salad", "the canned fish that took a mayonnaise bath" }, 9, 175, {"Tuna"} },

                { "Egg Salad", Category::Meat,
                    { "Humpty Dumpty's sandwich filling", "the cracked-shell concoction mixed with mayo", "the chicken's unfinished business mixed with mayo" }, 9, 200 },

                { "Chicken", Category::Meat,
                    { "the bird that crossed the road", "the Colonel's favorite bird" }, 9, 150, {"Chicken Breast"} },

                { "Sausage", Category::Meat,
                    { "the breakfast links", "the breakfast meat in a casing" }, 9, 175, {"Sausage Link", "Sausage Links", "Sausages"} },

                    // CHEESE
                    { "American Cheese", Category::Cheese,
                        { "Uncle Sam's cheese", "the stars-and-stripes slice", "the individually wrapped patriot", "the star-spangled sandwich square" }, 1, 50, {"American"} },

                    { "Swiss Cheese", Category::Cheese,
                        { "holey cheese", "Alpine cheese", "the cheese with all the windows", "the cheese that survived target practice" }, 1, 75, {"Swiss"} },

                    { "Pepper Jack", Category::Cheese,
                        { "the flecked cheese", "that salty Jack or whatever it's called", "Jack with anger issues" }, 4, 75, {"Pepper Jack Cheese"} },

                    { "Provolone", Category::Cheese,
                        { "Prof. Vallone's cheese", "the professional at being alone" }, 5, 150, {"Provolone Cheese"} },

                    { "Mozzarella", Category::Cheese,
                        { "pizza cheese", "Cinderella's cheesy cousin", "the pizza's elastic blanket" }, 3, 75, {"Mozzarella Cheese", "Mozz"} },

                    { "Cheddar", Category::Cheese,
                        { "the cheese that doubles as slang for money", "the mouse's favorite currency" }, 2, 75, {"Cheddar Cheese"} },

                    { "Gouda", Category::Cheese,
                        { "the cheese that's better than good", "the cheese that sounds like a compliment" }, 6, 100, {"Gouda Cheese"} },

                    { "Parmesan", Category::Cheese,
                        { "the spaghetti snowstorm", "the pasta's favorite snowfall" }, 7, 100, {"Parmesan Cheese", "Parm"} },

                    { "Feta", Category::Cheese,
                        { "the Greek salad's white rubble", "the Greek cheese that crumbles under pressure", "the Mediterranean's salty cheese confetti" }, 8, 100, {"Feta Cheese"} },

                    { "Cream Cheese", Category::Cheese,
                        { "the bagel's favorite blanket", "the cheesecake's secret identity", "the bagel's morning moisturizer" }, 10, 75 },

                        // VEGGIES
                        { "Lettuce", Category::Veggie,
                            { "the iceberg that didn't sink the Titanic", "the vegetable that sounds like a polite suggestion" }, 1, 25, {"Iceberg Lettuce"} },

                        { "Tomato", Category::Veggie,
                            { "the red seedy slice", "the secret fruit", "baby ketchup" }, 1, 50, {"Tomatoes"} },

                        { "Onion", Category::Veggie,
                            { "the tear-jerker", "rings that make your breath stink", "the vegetable with multiple layers" }, 3, 25, {"Onions"} },

                        { "Jalapeno", Category::Veggie,
                            { "the green fire", "the pepper with a squiggly accent" }, 4, 50, {"Jalapeno Peppers", "Jalapenos"} },

                        { "Olives", Category::Veggie,
                            { "some of those round things that come in black or green", "the martini's passenger", "the little black tires on a pizza" }, 5, 100, {"Olive", "Green Olives", "Black Olives", "Green Olive", "Black Olive"} },

                        { "Avocado", Category::Veggie,
                            { "the green mash", "the guacamole starter kit", "the green fruit with a massive pit" }, 6, 75, {"Avocados"} },

                        { "Pickles", Category::Veggie,
                            { "the cucumber after a lengthy prison sentence in brine", "the cucumber's sour alter ego", "the cucumber with a vinegar addiction" }, 2, 25, {"Pickle", "Dill Pickle", "Dill Pickles"} },

                        { "Cucumber", Category::Veggie,
                            { "the pickle before its villain arc", "the spa's favorite eye covers" }, 7, 25, {"Cucumbers"} },

                        { "Cherry Peppers", Category::Veggie,
                            { "the spicy impostors in the cherry bowl", "the cherries that bite back", "the round peppers named after a dessert topping" }, 8, 75, {"Cherry Pepper"} },

                        { "Coleslaw", Category::Veggie,
                            { "the shredded cabbage wearing a creamy coat", "the cabbage that got a makeover at a barbecue", "the cabbage salad that went through a paper shredder" }, 9, 50, {"Slaw"} },

                        { "Mushrooms", Category::Veggie,
                            { "the edible umbrellas" }, 9, 50, {"Mushroom"} },

                        { "Cilantro", Category::Veggie,
                            { "the sometimes soapy herb" }, 9, 100 },

                            // CONDIMENTS
                            { "Mayo", Category::Condiment,
                                { "creamy eggy spread", "eggy sandwich glue", "the spread from the clinic" }, 1, 25, {"Mayonnaise"} },

                            { "Mustard", Category::Condiment,
                                { "the yellow squeeze", "the hot dog's classic yellow paint" }, 2, 25, {"Yellow Mustard"} },

                            { "Ketchup", Category::Condiment,
                                { "sweet and tangy red sauce", "the grown-up tomato", "the tomato's sugary retirement plan" }, 3, 25 },

                            { "Honey Mustard", Category::Condiment,
                                { "the beekeeper's yellow sauce", "the mustard that developed a sweet tooth", "the yellow condiment sponsored by bees" }, 4, 35, {"Honey Mustard Sauce"} },

                            { "Ranch", Category::Condiment,
                                { "the creamy dressing named after a cattle farm", "the sauce from a hidden valley", "the salad dressing that owns a pair of cowboy boots" }, 5, 35, {"Ranch Dressing"} },

                            { "Italian Dressing", Category::Condiment,
                                { "the vinaigrette from the boot-shaped country", "the oil-and-vinegar dressing wearing an Italian flag" }, 6, 35, {"Italian Salad Dressing"} },

                            { "Olive Oil", Category::Condiment,
                                { "the martini garnish's liquid offspring", "the olive that couldn't handle the pressure" }, 7, 40 },

                            { "Garlic Aioli", Category::Condiment,
                                { "the mayonnaise-style spread that repels vampires", "Dracula's least favorite creamy spread" }, 7, 50, {"Garlic Mayo"} },

                            { "Vinegar", Category::Condiment,
                                { "the wine that turned sour", "the pickle's acidic bathwater", "the sour liquid that makes baking soda panic" }, 9, 15 },

                            { "Hot Sauce", Category::Condiment,
                                { "the liquid fire in a tiny bottle", "the bottled dragon breath" }, 8, 25 },

                            { "BBQ Sauce", Category::Condiment,
                                { "the ribs' favorite paint job", "the grill master's smoky brown glaze" }, 7, 35, {"Barbecue Sauce", "Barbeque Sauce", "Barbeque", "Barbecue", "BBQ"} },

                            { "Salt", Category::Condiment,
                                { "the ocean's leftover crystals", "the edible sodium and chloride partnership" }, 9, 10, {"Table Salt"} },

                            { "Pepper", Category::Condiment,
                                { "the black sneeze powder", "the salt shaker's roommate" }, 9, 10, {"Black Pepper", "Ground Pepper", "Ground Black Pepper"} },

                            { "Oregano", Category::Condiment,
                                { "the pizza's favorite dried herb", "the dried green herb that thinks everything should taste like pizza" }, 9, 15 }

	}};
}     

// Searches for an ingredient by its real name or any of its aliases, ignoring case and non-alphabetic characters.
std::string ingredientBook::findIngredient(
	const std::string& input, int shift) const
{
	std::string cleaned = ingredients::sanitize(input);

	if (cleaned.empty())
		return "";

	for (const auto& ingredient : allIngredients)
	{
		// Skip locked ingredients
		if (ingredient.unlockShift > shift)
			continue;

		// Check official ingredient name
		if (ingredients::sanitize(ingredient.realName) == cleaned)
			return ingredient.realName;

		// Check alternate names
		for (const auto& alias : ingredient.aliases)
		{
			if (ingredients::sanitize(alias) == cleaned)
				return ingredient.realName;
		}
	}

	return "";
}


//returns a list of pointers to all ingredients in a given category
//pointers point to IngredientData objects in allIngredients vector
//only returns ingredients that are unlocked for the given shift
std::vector<const IngredientData*> ingredientBook::getByCategory(Category category, int shift) const
{
	std::vector<const IngredientData*> result;

	for (const auto& ingredient : allIngredients)
	{
		if (ingredient.category == category && ingredient.unlockShift <= shift)
		{
			result.push_back(&ingredient);
		}
	}

	return result;
}
std::vector<const IngredientData*> ingredientBook::getAllUnlocked(int shift) const
{
    std::vector<const IngredientData*> result;

    for (const auto& ingredient : allIngredients)
    {
        if (ingredient.unlockShift <= shift)
        {
            result.push_back(&ingredient);
        }
    }

    return result;
}
// Returns the price of an ingredient in cents.
// Returns 0 if the ingredient is not found.
int ingredientBook::getPriceCents(const std::string& name) const
{
	for (const auto& ingredient : allIngredients)
	{
		if (ingredient.realName == name)
		{
			return ingredient.priceCents;
		}
	}

	return 0;
}
