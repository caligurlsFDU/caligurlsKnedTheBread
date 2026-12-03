#include "pch.h"
#include "CppUnitTest.h"
#include "../caligurlsKnedTheBread/shift.h"
#include "../caligurlsKnedTheBread/shiftConfig.h"
#include "../caligurlsKnedTheBread/sandwich.h"
#include "../caligurlsKnedTheBread/ingredients.h"
#include "../caligurlsKnedTheBread/ingredientBook.h"
#include "../caligurlsKnedTheBread/ingredientData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace KnedAutomatedTesting
{
	TEST_CLASS(KnedAutomatedTesting)
	{
	public:
		
		TEST_METHOD(Intro)
		{
			Logger::WriteMessage("Hello from Kned's Automated Testing!");
		}

		TEST_METHOD(ShiftInitialization)
		{
			Shift shift;
			shift.startShift(1);
			Assert::AreEqual(1, shift.getShiftNumber(), L"Shift number is incorrect");
			Assert::AreEqual(3, shift.getCustomersLeft(), L"Number of customers left is incorrect");
			Assert::AreEqual(0.0, shift.getTotalRating(), L"Total rating is incorrect");
		}


		// verify an ingredient is added to the sandwich
		// first checking the number of ingredients on the sandwich, then checking that the ingredient is present
		TEST_METHOD(IngredientIsAddedToTheSandwich)
		{
			Sandwich s;
			s.addIngredient("turkey");
			Assert::AreEqual((size_t)1, s.getIngredients().size(), L"Wrong number of ingredients on the sandwich");
			Assert::AreEqual(std::string("turkey"), s.getIngredients()[0], L"Ingredient was not added to the sandwich");
		}

		// verify an ingredient cannot be added to the sandwich if it is already present
		// checks that the size of the ingredients vector is still 1 after trying to add the same ingredient twice
		TEST_METHOD(IngredientCannotBeAddedTwice)
		{
			Sandwich s;
			s.addIngredient("ham");
			s.addIngredient("ham");
			Assert::AreEqual((size_t)1, s.getIngredients().size(), L"Ingredient was added twice to the sandwich");
		}

		// verify that ingredients are removed from the sandwich correctly
		// checks that the size of the ingredients vector is 0 after adding and then removing an ingredient to an empty sandwich
		TEST_METHOD(IngredientIsRemovedFromTheSandwich)
		{
			Sandwich s;
			s.addIngredient("american cheese");
			s.removeIngredient("american cheese");
			Assert::AreEqual((size_t)0, s.getIngredients().size(), L"Ingredient was not removed from the sandwich");
		}

		// verify that ingredients cannot be removed from the sandwich if they are not present
		// adds an ingredient to the sandwich, then tries to remove a different ingreidient
		// checks that the size of the ingredients vector is still 1 after trying to remove an ingredient that is not present
		TEST_METHOD(NotPresentIngedientsCannotBeRemoved)
		{
			Sandwich s;
			s.addIngredient("white bread");
			s.removeIngredient("american cheese");
			Assert::AreEqual((size_t)1, s.getIngredients().size(), L"Ingredient was removed from the sandwich even though it was not present");
		}

		//Checks if ingredients added and correct sandwich match
		TEST_METHOD(IngredientsMatchCorrectSandwich)
		{
			Sandwich s;
			s.addIngredient("cheese");
			s.addIngredient("white bread");
			s.addIngredient("ham");
			Assert::IsTrue(s.matchesOrder("cheese, white bread, ham"));
		}

		//Checks if sandwich with extra ingredients does not match correct sandwich
		TEST_METHOD(IngredientsDoNotMatchCorrectSandwich)
		{
			Sandwich s;
			s.addIngredient("cheese");
			s.addIngredient("white bread");
			s.addIngredient("ham");
			s.addIngredient("mayo");
			Assert::IsFalse(s.matchesOrder("cheese, white bread, ham"));
		}

		//Checks if sandwich with missing ingredients does not match correct sandwich
		TEST_METHOD(IngredientsDoNotMatchCorrectSandwich2)
		{
			Sandwich s;
			s.addIngredient("cheese");
			s.addIngredient("white bread");
			Assert::IsFalse(s.matchesOrder("cheese, white bread, ham"));
		}

		//Checks if a sandwich with two correct first ingredients and one incorrect last ingredient returns false for matchesOrder
		TEST_METHOD(WrongIngredientLastReturnsFalse)
		{
			Sandwich s;
			s.addIngredient("White Bread");
			s.addIngredient("Ham");
			s.addIngredient("American Cheese");

			Assert::IsFalse(s.matchesOrder("White Bread, Ham, Mayo"));
		}

		//Checks if sandwich with all correct ingredients is given the correct rating of 5 stars
		TEST_METHOD(AllCorrectIngredientsRating)
		{
			Sandwich s;
			s.addIngredient("cheese");
			s.addIngredient("white bread");
			s.addIngredient("ham");
			double result = s.orderStars({ "cheese", "white bread", "ham" });
			Assert::AreEqual(5.0, result, L"Rating is incorrect");
		}

		//Checks if empty sandwich is given the correct rating of 0 stars
		TEST_METHOD(RatingWithNoIngredients)
		{
			Sandwich s;
			double result = s.orderStars({ "white bread", "turkey", "swiss cheese" });

			Assert::AreEqual(0.0, result, L"Rating is incorrect. An empty sandwich should have a rating of 0 stars.");
		}

		//Checks the rating of a correct sandwich with an extra ingredient. The rating should be 4 stars.
		TEST_METHOD(RatingWithExtraIngredients)
		{
			Sandwich s;
			s.addIngredient("white bread");
			s.addIngredient("turkey");
			s.addIngredient("swiss cheese");
			s.addIngredient("mayo");

			double result = s.orderStars({ "white bread", "turkey", "swiss cheese" });

			Assert::AreEqual(4.0, result, L"Rating is incorrect");
		}

		//Checks the rating for sandwich with no correct ingredients
		TEST_METHOD(RatingWithIncorrectIngredients)
		{
			Sandwich s;
			s.addIngredient("white bread");
			s.addIngredient("turkey");
			s.addIngredient("swiss cheese");

			double result = s.orderStars({ "ham", "american cheese", "mayo" });

			Assert::AreEqual(0.0, result, L"Rating is incorrect");
		}

		//Checks the rating for an empty sandwich with an empty order. The rating should be 5 stars.
		TEST_METHOD(RatingWithEmptySandwichAndEmptyOrder)
		{
			Sandwich s;
			double result = s.orderStars({});
			Assert::AreEqual(5.0, result, L"Rating is incorrect");
		}

		//Checks the rating of a sandwich with one less ingredient than the order. The rating should be 3.5 stars.
		TEST_METHOD(RatingWithTwoCorrectIngredients)
		{
			Sandwich s;
			s.addIngredient("White Bread");
			s.addIngredient("Turkey");

			double result = s.orderStars({ "White Bread", "Turkey", "Mayo" });

			Assert::AreEqual(3.5, result, L"Rating is incorrect");
		}

		//Checks that ingredient numbers 1 through 10 are valid
		TEST_METHOD(NumbersOneThroughTenAreValid)
		{
			for (int i = 1; i <= 10; i++)
			{
				Assert::IsTrue(ingredients::isValidIngredient(i), L"A number from 1 to 10 should be a valid ingredient");
			}
		}

		//Checks the numbers just outside the valid range (0 and 11)
		TEST_METHOD(ZeroAndElevenAreNotValid)
		{
			Assert::IsFalse(ingredients::isValidIngredient(0), L"0 should not be a valid ingredient");
			Assert::IsFalse(ingredients::isValidIngredient(11), L"11 should not be a valid ingredient");
		}

		//Checks that a negative number is not a valid ingredient
		TEST_METHOD(NegativeNumberIsNotValid)
		{
			Assert::IsFalse(ingredients::isValidIngredient(-1), L"A negative number should not be a valid ingredient");
		}

		//Checks the names of the first and last ingredients
		TEST_METHOD(FirstAndLastIngredientNames)
		{
			Assert::AreEqual(std::string("White Bread"), ingredients::getIngredientName(1), L"Ingredient 1 name is incorrect");
			Assert::AreEqual(std::string("Mayo"), ingredients::getIngredientName(10), L"Ingredient 10 name is incorrect");
		}

		//Checks that an invalid number returns "Unknown" for the name
		TEST_METHOD(InvalidNumberNameIsUnknown)
		{
			Assert::AreEqual(std::string("Unknown"), ingredients::getIngredientName(0), L"Ingredient 0 should be Unknown");
			Assert::AreEqual(std::string("Unknown"), ingredients::getIngredientName(11), L"Ingredient 11 should be Unknown");
			Assert::AreEqual(std::string("Unknown"), ingredients::getIngredientName(-4), L"A negative ingredient should be Unknown");
		}

		//Checks that fromNumber returns the matching enum value
		TEST_METHOD(FromNumberReturnsMatchingIngredient)
		{
			Assert::IsTrue(ingredients::fromNumber(1) == Ingredient::WHITE_BREAD, L"1 should be white bread");
			Assert::IsTrue(ingredients::fromNumber(3) == Ingredient::HAM, L"3 should be ham");
			Assert::IsTrue(ingredients::fromNumber(10) == Ingredient::MAYO, L"10 should be mayo");
		}

		//Checks that fromNumber returns INVALID for numbers outside 1-10
		TEST_METHOD(FromNumberOutOfRangeIsInvalid)
		{
			Assert::IsTrue(ingredients::fromNumber(0) == Ingredient::INVALID, L"0 should be INVALID");
			Assert::IsTrue(ingredients::fromNumber(11) == Ingredient::INVALID, L"11 should be INVALID");
			Assert::IsTrue(ingredients::fromNumber(-1) == Ingredient::INVALID, L"-1 should be INVALID");
		}

		//Checks that sanitize lowercases the text
		TEST_METHOD(SanitizeLowercasesText)
		{
			Assert::AreEqual(std::string("ham"), ingredients::sanitize("HAM"), L"Sanitize did not lowercase the text");
		}

		//Checks that sanitize removes leading and trailing spaces
		TEST_METHOD(SanitizeTrimsSpaces)
		{
			Assert::AreEqual(std::string("turkey"), ingredients::sanitize("  Turkey  "), L"Sanitize did not trim the spaces");
		}

		//Checks that sanitize returns an empty string when given an empty string
		TEST_METHOD(SanitizeEmptyString)
		{
			Assert::AreEqual(std::string(""), ingredients::sanitize(""), L"Sanitizing an empty string should give an empty string");
		}

		//Checks that fromText matches an ingredient name typed in lowercase
		TEST_METHOD(FromTextMatchesLowercaseName)
		{
			Assert::IsTrue(ingredients::fromText("ham") == Ingredient::HAM, L"ham should match HAM");
		}

		//Checks that fromText ignores capitalization and extra spaces around the name
		TEST_METHOD(FromTextIgnoresCaseAndOuterSpaces)
		{
			Assert::IsTrue(ingredients::fromText("  ROAST beef ") == Ingredient::ROAST_BEEF, L"Capitalization and outer spaces should be ignored");
		}

		//Checks that fromText matches a two word ingredient
		TEST_METHOD(FromTextMatchesTwoWordIngredient)
		{
			Assert::IsTrue(ingredients::fromText("american cheese") == Ingredient::AMERICAN_CHEESE, L"american cheese should match AMERICAN_CHEESE");
		}

		//Checks that fromText returns INVALID for a misspelled ingredient
		TEST_METHOD(FromTextMisspelledIsInvalid)
		{
			Assert::IsTrue(ingredients::fromText("hamm") == Ingredient::INVALID, L"A misspelled ingredient should be INVALID");
		}

		//Checks that fromText returns INVALID for a number typed as text
		TEST_METHOD(FromTextNumberIsInvalid)
		{
			Assert::IsTrue(ingredients::fromText("3") == Ingredient::INVALID, L"A number should be INVALID for fromText");
		}

		//Checks that fromText returns INVALID for an empty string
		TEST_METHOD(FromTextEmptyIsInvalid)
		{
			Assert::IsTrue(ingredients::fromText("") == Ingredient::INVALID, L"An empty string should be INVALID");
		}

		//Checks that the ingredient list text has all 10 ingredients numbered, plus the remove option at the end
		TEST_METHOD(IngredientListTextHasAllIngredients)
		{
			std::string text = ingredients::getIngredientListText();
			Assert::IsTrue(text.find("1. White Bread\n") != std::string::npos, L"List is missing ingredient 1");
			Assert::IsTrue(text.find("10. Mayo\n") != std::string::npos, L"List is missing ingredient 10");
			Assert::IsTrue(text.find("0. Remove an ingredient\n") != std::string::npos, L"List is missing the remove option");
		}

		//Checks that the remove option comes after the last ingredient in the list
		TEST_METHOD(IngredientListTextEndsWithRemoveOption)
		{
			std::string text = ingredients::getIngredientListText();
			Assert::IsTrue(text.find("0. Remove an ingredient") > text.find("10. Mayo"), L"The remove option should be last in the list");
		}

		//Checks the price of an ingredient looked up by number
		TEST_METHOD(PriceByNumber)
		{
			Assert::AreEqual(1.0, ingredients::getIngredientPrice(1), L"White bread price is incorrect");
			Assert::AreEqual(2.0, ingredients::getIngredientPrice(5), L"Roast beef price is incorrect");
			Assert::AreEqual(0.25, ingredients::getIngredientPrice(10), L"Mayo price is incorrect");
		}

		//Checks that an invalid number has a price of 0
		TEST_METHOD(PriceByInvalidNumberIsZero)
		{
			Assert::AreEqual(0.0, ingredients::getIngredientPrice(0), L"Ingredient 0 should cost 0");
			Assert::AreEqual(0.0, ingredients::getIngredientPrice(11), L"Ingredient 11 should cost 0");
		}

		//Checks the price of an ingredient looked up by its display name
		TEST_METHOD(PriceByName)
		{
			Assert::AreEqual(1.5, ingredients::getIngredientPrice(std::string("Ham")), L"Ham price is incorrect");
			Assert::AreEqual(0.75, ingredients::getIngredientPrice(std::string("Swiss Cheese")), L"Swiss cheese price is incorrect");
		}

		//Checks that an unknown ingredient name has a price of 0
		TEST_METHOD(PriceByUnknownNameIsZero)
		{
			Assert::AreEqual(0.0, ingredients::getIngredientPrice(std::string("Pickles")), L"An unknown ingredient should cost 0");
		}

		//Checks that looking up a price by number and by name gives the same price for every ingredient
		TEST_METHOD(PriceByNumberMatchesPriceByName)
		{
			for (int i = 1; i <= 10; i++)
			{
				Assert::AreEqual(ingredients::getIngredientPrice(i),
					ingredients::getIngredientPrice(ingredients::getIngredientName(i)),
					L"Price by number and price by name do not match");
			}
		}
	};

	TEST_CLASS(IngredientsTests)
	{
	public:

		//Checks that ingredient numbers 1 through 10 are valid
		TEST_METHOD(NumbersOneThroughTenAreValid)
		{
			for (int i = 1; i <= 10; i++)
			{
				Assert::IsTrue(ingredients::isValidIngredient(i), L"A number from 1 to 10 should be a valid ingredient");
			}
		}

		//Checks the numbers outside the valid range are not accepted
		TEST_METHOD(ZeroAndElevenAreNotValid)
		{
			Assert::IsFalse(ingredients::isValidIngredient(0), L"0 should not be a valid ingredient");
			Assert::IsFalse(ingredients::isValidIngredient(11), L"11 should not be a valid ingredient");
		}

		//Checks that a negative number is not a valid ingredient
		TEST_METHOD(NegativeNumberIsNotValid)
		{
			Assert::IsFalse(ingredients::isValidIngredient(-1), L"A negative number should not be a valid ingredient");
		}

		//Checks that fromNumber returns the matching enum value
		TEST_METHOD(FromNumberReturnsMatchingIngredient)
		{
			Assert::IsTrue(ingredients::fromNumber(1) == Ingredient::WHITE_BREAD, L"1 should be white bread");
			Assert::IsTrue(ingredients::fromNumber(3) == Ingredient::HAM, L"3 should be ham");
			Assert::IsTrue(ingredients::fromNumber(10) == Ingredient::MAYO, L"10 should be mayo");
		}

		//Checks that fromNumber returns INVALID for numbers outside 1-10
		TEST_METHOD(FromNumberOutOfRangeIsInvalid)
		{
			Assert::IsTrue(ingredients::fromNumber(0) == Ingredient::INVALID, L"0 should be INVALID");
			Assert::IsTrue(ingredients::fromNumber(11) == Ingredient::INVALID, L"11 should be INVALID");
			Assert::IsTrue(ingredients::fromNumber(-1) == Ingredient::INVALID, L"-1 should be INVALID");
		}

		//Checks that sanitize lowercases the text
		TEST_METHOD(SanitizeLowercasesText)
		{
			Assert::AreEqual(std::string("ham"), ingredients::sanitize("HAM"), L"Sanitize did not lowercase the text");
		}

		//Checks that sanitize removes leading and trailing spaces
		TEST_METHOD(SanitizeTrimsSpaces)
		{
			Assert::AreEqual(std::string("turkey"), ingredients::sanitize("  Turkey  "), L"Sanitize did not trim the spaces");
		}

		//Checks that fromText returns INVALID for a misspelled ingredient
		TEST_METHOD(FromTextMisspelledIsInvalid)
		{
			Assert::IsTrue(ingredients::fromText("hamm") == Ingredient::INVALID, L"A misspelled ingredient should be INVALID");
		}

		//Checks that fromText returns INVALID for a number typed as text
		TEST_METHOD(FromTextNumberIsInvalid)
		{
			Assert::IsTrue(ingredients::fromText("3") == Ingredient::INVALID, L"A number should be INVALID for fromText");
		}

		//Checks that fromText returns INVALID for an empty string
		TEST_METHOD(FromTextEmptyIsInvalid)
		{
			Assert::IsTrue(ingredients::fromText("") == Ingredient::INVALID, L"An empty string should be INVALID");
		}

		//Checks the price of an ingredient looked up by number
		TEST_METHOD(PriceByNumber)
		{
			Assert::AreEqual(1.0, ingredients::getIngredientPrice(1), L"White bread price is incorrect");
			Assert::AreEqual(2.0, ingredients::getIngredientPrice(5), L"Roast beef price is incorrect");
			Assert::AreEqual(0.25, ingredients::getIngredientPrice(10), L"Mayo price is incorrect");
		}

		//Checks that an invalid number has a price of 0
		TEST_METHOD(PriceByInvalidNumberIsZero)
		{
			Assert::AreEqual(0.0, ingredients::getIngredientPrice(0), L"Ingredient 0 should cost 0");
			Assert::AreEqual(0.0, ingredients::getIngredientPrice(11), L"Ingredient 11 should cost 0");
		}

		//Checks that looking up a price by number and by name gives the same price for every ingredient
		TEST_METHOD(PriceByNumberMatchesPriceByName)
		{
			for (int i = 1; i <= 10; i++)
			{
				Assert::AreEqual(ingredients::getIngredientPrice(i),
					ingredients::getIngredientPrice(ingredients::getIngredientName(i)),
					L"Price by number and price by name do not match");
			}
		}
	};

	TEST_CLASS(ShiftConfigTests)
	{
	public:

		//Checks the total number of playable shifts
		TEST_METHOD(TotalShiftsIsTen)
		{
			Assert::AreEqual(10, shiftConfig::getTotalShifts(), L"Total number of shifts is incorrect");
		}

		//Checks the customer counts for the first three shifts (3, 4, and 5)
		TEST_METHOD(FirstThreeShiftsCustomerCounts)
		{
			Assert::AreEqual(3, shiftConfig::getCustomerCount(1), L"Shift 1 customer count is incorrect");
			Assert::AreEqual(4, shiftConfig::getCustomerCount(2), L"Shift 2 customer count is incorrect");
			Assert::AreEqual(5, shiftConfig::getCustomerCount(3), L"Shift 3 customer count is incorrect");
		}

		//Checks the customer count of the final shift
		TEST_METHOD(LastShiftCustomerCount)
		{
			Assert::AreEqual(12, shiftConfig::getCustomerCount(10), L"Shift 10 customer count is incorrect");
		}

		//Checks that each shift has exactly one more customer than the shift before it
		TEST_METHOD(CustomerCountGrowsByOneEachShift)
		{
			for (int s = 2; s <= shiftConfig::getTotalShifts(); s++)
			{
				Assert::AreEqual(shiftConfig::getCustomerCount(s - 1) + 1, shiftConfig::getCustomerCount(s),
					L"Customer count did not go up by one");
			}
		}

		//Checks that shift 0 has no customers
		TEST_METHOD(ShiftZeroHasNoCustomers)
		{
			Assert::AreEqual(0, shiftConfig::getCustomerCount(0), L"Shift 0 should have 0 customers");
		}

		//Checks that a negative shift has no customers
		TEST_METHOD(NegativeShiftHasNoCustomers)
		{
			Assert::AreEqual(0, shiftConfig::getCustomerCount(-3), L"A negative shift should have 0 customers");
		}
	};
}
