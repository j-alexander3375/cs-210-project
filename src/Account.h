#ifndef AIRGEAD_ACCOUNT_H_
#define AIRGEAD_ACCOUNT_H_

#include <string>

class Account {
public:
  // Constructor
  Account();

  // Display Functions
  void welcome();
  void displayWOMonthly();
  void displayWithMonthly();

  // Setters
  void setInitInvest(double t_initInvest);
  void setNumYears(int t_numYears);
  void setMonthlyDep(double t_monthlyDeposit);
  void setAnnualIntRate(double t_annualIntRate);
  void setBalance(double t_balance);
  void setMonthlyInterest(double t_monthlyInterest);
  void setYearlyInterest(double t_yearlyInterest);

  // Getters
  double& getInitInvest();
  int& getNumYears();
  double& getMonthlyDep();
  double& getAnnualIntRate();
  double& getBalance();
  double& getMonthlyInterest();
  double& getYearlyInterest();

  // Helpers
  double rateToPercent(double t_intRate);
  double calcMonthlyInt(double t_annualIntRate);
  double calcInterest(double t_balance);
  int monthToYear();

private:
  int m_numYears;
  int m_numMonths;
  double m_initInvest;
  double m_balance;
  double m_monthlyDeposit;
  double m_annualIntRate;
  double m_monthlyInterest;
  double m_yearlyInterest;
};

#endif // AIRGEAD_ACCOUNT_H_
