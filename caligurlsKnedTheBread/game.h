#pragma once
#include <string>
#include "customer.h"
#include "ingredientBook.h"
#include "orderGenerator.h"
#include "utilities.h"

class Game
{
public:
	Game();
	orderGenerator& getOrderGenerator() { return generator; }
	void startGame();
	double serveCustomer(Customer& customer, int shift, double payMultiplier, bool allOrNothing);
	double getCashTotal() const;
	double getBillTotal() const { return utilities.getTotalCost(); } // KNED
	double getShiftTotal() const;
	double getAverageRating() const;
	void giveCash(double cashEarned);
	void resetShiftTotal();
	void finishShift();
	void clearScreen();
	void pressEnterToContinue();
	void displayHeader(int shift, int customer, double starRating,
		const std::string& eventName);
	bool payUtilities(int shift, double averageRating, const std::string& eventName);
	void gameOver(int shiftsSurvived);
	void PreviewUtilitiesBill(int shift, int customersLeft, const std::string& eventName);
	void displayProgressBar(double totalCash, double utilitiesCost);

private:
	ingredientBook book;
	orderGenerator generator;
	std::string order;
	double cashTotal = 0;
	double shiftTotal = 0;
	utilities utilities;
};
