#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "Account.h"

using namespace std;

// Constructor

Account::Account() {
  m_numYears = 0;
  m_numMonths = 0;
  m_initInvest = 0.0;
  m_balance = 0.0;
  m_monthlyDeposit = 0.0;
  m_annualIntRate = 0.0;
  m_monthlyInterest = 0.0;
  m_yearlyInterest = 0.0;
}

// Display Functions

void Account::welcome() {
  // Display the data input screen header
  cout << string(33, '*') << endl;
  cout << "********** Data Input ************" << endl;

  // Collect user inputs with basic validation
  try {
    cout << "Initial Investment Amount: $";
    double initInvest;
    cin >> initInvest;
    if (initInvest < 0) {
      throw invalid_argument("Initial investment must be a positive number.");
    }
    setInitInvest(initInvest);

    cout << "Monthly Deposit: $";
    double monthlyDep;
    cin >> monthlyDep;
    if (monthlyDep < 0) {
      throw invalid_argument("Monthly deposit must be a positive number.");
    }
    setMonthlyDep(monthlyDep);

    cout << "Annual Interest: %";
    double annualInt;
    cin >> annualInt;
    if (annualInt < 0) {
      throw invalid_argument("Annual interest must be a positive number.");
    }
    setAnnualIntRate(annualInt);

    cout << "Number of Years: ";
    int numYears;
    cin >> numYears;
    if (numYears <= 0) {
      throw invalid_argument("Number of years must be greater than zero.");
    }
    setNumYears(numYears);

  } catch (const invalid_argument& e) {
    cout << "Input error: " << e.what() << endl;
  }

  // Initialize balance to the initial investment
  m_balance = m_initInvest;

  cout << "Press any key to continue . . .";
  cin.ignore();
  cin.get();
}

void Account::displayWOMonthly() {
  // Display year-end balance and interest without additional monthly deposits
  cout << "\n  Balance and Interest Without Additional Monthly Deposits\n";
  cout << string(60, '=') << "\n";
  cout << setw(6)  << "Year"
       << setw(22) << "Year End Balance"
       << setw(26) << "Year End Earned Interest" << "\n";
  cout << string(60, '-') << "\n";

  double balance = m_initInvest;
  double monthlyRate = m_annualIntRate / 100.0 / 12.0;

  for (int year = 1; year <= m_numYears; year++) {
    double yearlyInterest = 0.0;

    // Compound interest monthly with no additional deposits
    for (int month = 0; month < 12; month++) {
      double interest = balance * monthlyRate;
      yearlyInterest += interest;
      balance += interest;
    }

    // Format currency strings so the $ prefix aligns with setw
    ostringstream balSS, intSS;
    balSS << fixed << setprecision(2) << "$" << balance;
    intSS << fixed << setprecision(2) << "$" << yearlyInterest;

    cout << setw(6)  << year
         << setw(22) << balSS.str()
         << setw(26) << intSS.str() << "\n";
  }
}

void Account::displayWithMonthly() {
  // Display year-end balance and interest with additional monthly deposits
  cout << "\n  Balance and Interest With Additional Monthly Deposits\n";
  cout << string(60, '=') << "\n";
  cout << setw(6)  << "Year"
       << setw(22) << "Year End Balance"
       << setw(26) << "Year End Earned Interest" << "\n";
  cout << string(60, '-') << "\n";

  double balance = m_initInvest;
  double monthlyRate = m_annualIntRate / 100.0 / 12.0;

  for (int year = 1; year <= m_numYears; year++) {
    double yearlyInterest = 0.0;

    // Compound interest monthly: interest based on opening balance + monthly deposit
    for (int month = 0; month < 12; month++) {
      double interest = (balance + m_monthlyDeposit) * monthlyRate;
      yearlyInterest += interest;
      balance += m_monthlyDeposit + interest;
    }

    // Format currency strings so the $ prefix aligns with setw
    ostringstream balSS, intSS;
    balSS << fixed << setprecision(2) << "$" << balance;
    intSS << fixed << setprecision(2) << "$" << yearlyInterest;

    cout << setw(6)  << year
         << setw(22) << balSS.str()
         << setw(26) << intSS.str() << "\n";
  }
}

// Setters

void Account::setInitInvest(double t_initInvest) {
  m_initInvest = t_initInvest;
}

void Account::setNumYears(int t_numYears) {
  m_numYears = t_numYears;
}

void Account::setMonthlyDep(double t_monthlyDeposit) {
  m_monthlyDeposit = t_monthlyDeposit;
}

void Account::setAnnualIntRate(double t_annualIntRate) {
  m_annualIntRate = t_annualIntRate;
}

void Account::setBalance(double t_balance) {
  m_balance = t_balance;
}

void Account::setMonthlyInterest(double t_monthlyInterest) {
  m_monthlyInterest = t_monthlyInterest;
}

void Account::setYearlyInterest(double t_yearlyInterest) {
  m_yearlyInterest = t_yearlyInterest;
}

// Getters

double& Account::getInitInvest() {
  return m_initInvest;
}

int& Account::getNumYears() {
  return m_numYears;
}

double& Account::getMonthlyDep() {
  return m_monthlyDeposit;
}

double& Account::getAnnualIntRate() {
  return m_annualIntRate;
}

double& Account::getBalance() {
  return m_balance;
}

double& Account::getMonthlyInterest() {
  return m_monthlyInterest;
}

double& Account::getYearlyInterest() {
  return m_yearlyInterest;
}

// Helpers

double Account::rateToPercent(double t_intRate) {
  // Convert an interest rate percentage to a decimal
  return t_intRate / 100.0;
}

double Account::calcMonthlyInt(double t_annualIntRate) {
  // Divide the annual rate by 12 to get the monthly compounded rate
  double monthly = rateToPercent(t_annualIntRate) / 12.0;
  setMonthlyInterest(monthly);
  return monthly;
}

double Account::calcInterest(double t_balance) {
  // Calculate one month of interest earned on the given balance
  return t_balance * m_monthlyInterest;
}

int Account::monthToYear() {
  // Convert years to total number of months
  return m_numYears * 12;
}
