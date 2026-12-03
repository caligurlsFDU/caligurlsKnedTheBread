#include "game.h"
#include "customer.h"
#include "shiftManager.h"
#include "ingredients.h"
#include "sandwich.h"
#include "orderCommand.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <iomanip>
#include <chrono>


using namespace std;

constexpr int removeIngredientOption = 0;
constexpr int finishSandwichOption = 11;

Game::Game() : generator(book)
{
}
// startGame
// Entry point for a play session. Hands control to the shift manager, which
// runs every shift and calls back into this Game (via *this) whenever a
// customer needs to be served.
void Game::startGame()
{
	cashTotal = 0.0;
	shiftTotal = 0.0;
	generator.startNewGame();      // reseeds the RNG so each playthrough differs
	shiftManager shiftMgr;
	shiftMgr.runAllShifts(*this);
}

void Game::clearScreen() 
{
	system("cls");
}

void Game::pressEnterToContinue()
{
	string input;
	cout << "\nPress Enter to continue...";
	getline(cin, input);
	clearScreen();
}
void Game::displayHeader(int shift, int customer, double starRating, const std::string& eventName)
{
	cout << "╔══════════════════════════════════════╗\n";
	cout << "║           Kned the Bread             ║\n";
	cout << "╠══════════════════════════════════════╣\n";
	cout << "║  Shift: " << left << setfill(' ') << setw(29) << shift << "║\n";
	cout << "║  Customer(s) left: " << left << setw(18) << customer << "║\n";
	cout << "║  Cash Total: $" << left << setw(23) << fixed << setprecision(2) << cashTotal << "║\n";
	cout << "║  Average Star Rating: " << left << setw(15) << fixed << setprecision(2) << starRating << "║\n";
	cout << "║  Event: " << left << setw(29) << eventName << "║\n";
	cout << "╚══════════════════════════════════════╝" << endl;
}
// serveCustomer
// Runs the sandwich-building interaction for one customer:
//   1. Show the customer's order and the ingredient menu.
//   2. Let the player add/remove ingredients until they choose "Finish".
//   3. Compare the finished sandwich to the order and score it.
// Returns the star rating (out of 5) so the shift can track its average.
double Game::serveCustomer(Customer& customer, int shift, double payMultiplier, bool allOrNothing)
{
	const bool isFirstShift = (shift == 1);
	const vector<string> correctIngredients = customer.getCorrectSandwich();
	customer.displayOrder();
	Sandwich sandwich;

	if (isFirstShift)
	{
		vector<const IngredientData*> availableIngredients = book.getAllUnlocked(shift);

		for (int i = 0; i < static_cast<int>(availableIngredients.size()); i++)
		{
			cout << i + 1 << ". " << availableIngredients[i]->realName << "\n";
		}

		cout << "0. Remove an ingredient\n";
		cout << availableIngredients.size() + 1 << ". Finish Sandwich" << endl << endl;
	}
	else
	{
		cout << "Type an ingredient name to add it. Type 'order up' when finished. Type 'bin' to throw an ingredient away.\n";
	}

	auto start = std::chrono::steady_clock::now();

	bool sandwichMade = false;
	while (!sandwichMade)
	{
		string input;

		// ---------- Shift 2+: typed ingredient names ----------
		if (!isFirstShift)
		{
			cout << "Enter ingredient: ";
			getline(cin, input);

			if (orderCommand::isOrderUp(input))
			{
				sandwichMade = true;
				continue;
			}

			//Check if player enters "bin" to remove an ingredient from the sandwich
			//If the sandwich is empty, it will notify the player and continue to the next iteration of the loop

			if (orderCommand::isBin(input))
			{
				const vector<string>& binCurrent = sandwich.getIngredients();
				if (binCurrent.empty()) { cout << "Sorry, you can't throw a NOTHING sandwich in the bin!\n"; continue; }

				cout << "Current sandwich ingredients:\n";
				for (int i = 0; i < static_cast<int>(binCurrent.size()); i++)
					cout << i + 1 << ". " << binCurrent[i] << "\n";

				cout << "Enter the number of the ingredient to throw in the bin: ";
				getline(cin, input);
				stringstream binStream(input);
				int binChoice;
				char binExtra;
				if (!(binStream >> binChoice) || (binStream >> binExtra))
				{
					cout << "Invalid input. Sandwich unchanged.\n";
					continue;
				}
				if (binChoice >= 1 && binChoice <= static_cast<int>(binCurrent.size()))
				{
					string removed = binCurrent[binChoice - 1];
					sandwich.removeIngredient(removed);
					cout << "Threw " << removed << " in the bin.\n";
				}
				else
					cout << "Choose a valid ingredient number to throw in the bin.\n";
				continue;
			}

			string name = book.findIngredient(input, shift);

			if (name.empty())
			{
				cout << "\"" << input << "\" wasn't accepted. Check your spelling.\n";
				continue;
			}

			const vector<string>& current = sandwich.getIngredients();

			if (find(current.begin(), current.end(), name) != current.end())
			{
				cout << "You already added " << name << ".\n";
			}
			else
			{
				sandwich.addIngredient(name);
				cout << "Added " << name << ".\n";
			}
			continue;
		}

		// ---------- Shift 1: numbered menu (existing logic) ----------
		int userChoice;
		cout << "Enter your choice: ";
		getline(cin, input);
		stringstream inputStream(input);
		char extra;

		if (!(inputStream >> userChoice) || (inputStream >> extra))
		{
			cout << "Invalid input. Please enter a number." << endl;
			continue;
		}
		vector<const IngredientData*> availableIngredients = book.getAllUnlocked(shift);

		if (userChoice >= 1 && userChoice <= static_cast<int>(availableIngredients.size()))
		{
			string name = availableIngredients[userChoice - 1]->realName;
			const vector<string>& currentIngredients = sandwich.getIngredients();

			if (find(currentIngredients.begin(), currentIngredients.end(), name) != currentIngredients.end())
			{
				cout << "You already added " << name << ".\n";
			}
			else
			{
				sandwich.addIngredient(name);
				cout << "Added " << name << ".\n";
			}
		}
		else if (userChoice == removeIngredientOption)
		{
			const vector<string>& currentIngredients = sandwich.getIngredients();

			if (currentIngredients.empty())
			{
				cout << "Your sandwich is empty\n";
				continue;
			}
			cout << "Current sandwich ingredients:\n";
			for (int i = 0; i < static_cast<int>(currentIngredients.size()); i++)
			{
				cout << i + 1 << ". " << currentIngredients[i] << "\n";
			}
			cout << "Enter the number of the ingredient to remove: ";
			getline(cin, input);
			stringstream removeStream(input);
			int removeChoice;
			if (!(removeStream >> removeChoice) || (removeStream >> extra))
			{
				cout << "Invalid input. Sandwich unchanged.\n";
				continue;
			}
			if (removeChoice >= 1 && removeChoice <= static_cast<int>(currentIngredients.size()))
			{
				string name = currentIngredients[removeChoice - 1];
				sandwich.removeIngredient(name);
				cout << "Removed " << name << ".\n";
			}
			else
			{
				cout << "Choose a valid ingredient number to remove.\n";
			}
		}
		else if (userChoice == static_cast<int>(availableIngredients.size()) + 1)
		{
			sandwichMade = true;
		}
		else
		{
			cout << "Invalid choice. Please pick a number from the list." << endl;
		}
	}

	std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
	double seconds = elapsed.count();

	// check if completed sandwich matches requested sandwich
	if (sandwich.matchesOrder(correctIngredients))
	{
		cout << "\nCongratulations! You made the correct sandwich!\n\n";
	}
	else
	{
		cout << "\nSorry, that's not the correct sandwich. " << "The correct ingredients were:\n\n";
		for (const string& ingredient : correctIngredients)
		{
			cout << "- " << ingredient << "\n";
		}
	}

	double stars = sandwich.orderStars(correctIngredients);
	double cashEarned = sandwich.giveCash(correctIngredients, book);

	if (allOrNothing && !sandwich.matchesOrder(correctIngredients))
	{
		stars = 0;
		cashEarned = 0;
	}
	double cashPlusBonus = 0;
	double timeMultiplier = 1;
	string orderBonus = " ";

	if (stars != 0)
	{ 
		if (seconds <= 15)
		{
			timeMultiplier = 1.5;
			orderBonus = " (Quick!)";
		}
		else if (seconds >= 30)
		{
			timeMultiplier = 0.75;
			orderBonus = " (Late...)";
		}
		else
		{
			timeMultiplier = 1;
			orderBonus = " (On Time)";
		}

	//merging this
	cashPlusBonus = cashEarned * timeMultiplier;
	cashPlusBonus *= payMultiplier;
	giveCash(cashPlusBonus);
	cout << "\nIt took you " << seconds << " seconds to make this sandwich.\n";
	cout << "\nYou earned " << stars << " / 5 stars\n\n";
	

		if (payMultiplier == 1)
		{
		cout << "Money earned this order: Base: $" << fixed << setprecision(2) << cashEarned
		<< " x " << timeMultiplier
		<< orderBonus
		<< " = $" << cashPlusBonus << "\n\n";
		}
		else
		{
			cout << "Money earned this order: Base: $" << fixed << setprecision(2) << cashEarned
				<< " x " << timeMultiplier << orderBonus
				<< " x " << payMultiplier << " (Discount)"
			
				<< " = $" << cashPlusBonus << "\n\n";
		}

	cout << orderBonus
		<< " = $" << cashPlusBonus << "\n\n";
	}
	else
	{
		cout << "\nYou earned " << stars << " / 5 stars\n\n";
		cout << "You made no money this order :(\n\n";
	}
	return stars;
}
	void Game::giveCash(double amount)
	{
		shiftTotal += amount;
		cashTotal += amount;
	}
	double Game::getCashTotal() const
	{
		return cashTotal;
	}
	double Game::getShiftTotal() const
	{
		return shiftTotal;
	}
	void Game::resetShiftTotal()
	{
		shiftTotal = 0.00;
	}
	void Game::finishShift()
	{
	}

	bool Game::payUtilities(int shift, double averageRating, const std::string& eventName)
	{
		utilities.generateCosts(shift);
		if (eventName == "BAZAAR BILLS")
		{
			utilities.doubleRandomCost();
		}
		double totalCost = utilities.getTotalCost();
		clearScreen();
		displayHeader(shift, 0, averageRating, eventName);
		utilities.displayBreakdown();
		cout << fixed << setprecision(2);
		cout << "\nBalance before utilities: $" << cashTotal << "\n";
		// Subtract the utility costs
		cashTotal -= totalCost;
		cout << "Remaining Balance: $" << cashTotal << "\n";
		if (cashTotal < 0)
		{
			cout << "\nYou don't have enough money to pay your utilities!\n";
			cout << "Your bakery is going out of business!\n";
		}
		else
		{
			cout << "\nUtilities paid successfully!\n";
		}
		pressEnterToContinue();
		return cashTotal >= 0;
	}
	void Game::gameOver(int shiftsSurvived)
	{
		clearScreen();

		cout << "╔══════════════════════════════════════╗\n";
		cout << "║               GAME OVER              ║\n";
		cout << "╠══════════════════════════════════════╣\n";
		cout << "║                                      ║\n";
		cout << "║   You couldn't pay your bills!       ║\n";
		cout << "║                                      ║\n";
		cout << "║   Shifts survived: " << shiftsSurvived << "                 ║\n";
		cout << "║                                      ║\n";
		cout << "╠══════════════════════════════════════╣\n";
		cout << "║   1. Return to Home Screen           ║\n";
		cout << "║   2. Quit Game                       ║\n";
		cout << "╚══════════════════════════════════════╝\n";
		string choice;
		while (true)
		{
			cout << "\nEnter your choice: ";
			getline(cin, choice);

			if (choice == "1")
			{
				return;
			}
			else if (choice == "2")
			{
				exit(0);
			}
			else
			{
				cout << "Invalid choice. Please enter 1 or 2.\n";
			}
		}
	}
	void Game::PreviewUtilitiesBill(int shift, int customersLeft, const std::string& eventName) {
		utilities.generateCosts(shift);
		clearScreen();
		displayHeader(shift, customersLeft, 0.0, eventName);
		utilities.displayPreviewBreakdown();
		pressEnterToContinue();
	}

	// Displays a progress bar showing the player's current cash total relative to the utilities cost.
	void Game::displayProgressBar(double totalCash, double utilitiesCost)
	{
		const int labelWidth = 15;
		const int barWidth = 38 - labelWidth;

		int shadedBoxes = 0;
		if (utilitiesCost > 0 && totalCash > 0)
			shadedBoxes = static_cast<int>(totalCash / utilitiesCost * barWidth);
		if (shadedBoxes > barWidth)
			shadedBoxes = barWidth;
		int nonShadedBoxes = barWidth - shadedBoxes;

		//Create the label with the cash and utilities amounts and finds the number of spaces needed to center it
		std::ostringstream label;
		label << std::fixed << std::setprecision(2)
			<< "$" << totalCash << "/$" << utilitiesCost;
		std::string text = label.str();

		int spaces = labelWidth - static_cast<int>(text.length());
		if (spaces < 0)
			spaces = 0;
		int rightPad = spaces / 2;
		int leftPad = spaces - rightPad;

		//Adds top border
		cout << "┌";
		for (int i = 0; i < barWidth + labelWidth; i++) cout << "─";
		cout << "┐\n";

		cout << "│";
		// Adds the shaded and non-shaded boxes
		for (int i = 0; i < shadedBoxes; i++) cout << "▒";
		for (int i = 0; i < nonShadedBoxes; i++) cout << "░";

		for (int i = 0; i < leftPad; i++) cout << " ";
		cout << text;
		for (int i = 0; i < rightPad; i++) cout << " ";
		cout << "│\n";
		
		//Adds bottom border
		cout << "└";
		for (int i = 0; i < barWidth + labelWidth; i++) cout << "─";
		cout << "┘\n";
	}