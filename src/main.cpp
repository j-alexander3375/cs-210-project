#include <iostream>
#include <iomanip>
#include "Account.h"

using namespace std;

int main() {
  Account acc;
  char choice;

  // Allow the user to run the calculator multiple times
  do {
    acc.welcome();
    acc.displayWOMonthly();
    acc.displayWithMonthly();

    cout << "\nWould you like to run again? (y/n): ";
    cin >> choice;
  } while (choice == 'y' || choice == 'Y');

  return 0;
}
