#include <iostream>
using namespace std;

class Account {
    protected:
        char name[20];
        int accno;
        float amount;
    public:
        void values() {
            cout << "\nEnter name: ";
            cin >> name;
            cout << "\nEnter account number: ";
            cin >> accno;
            cout << "\nEnter initial amount: ";
            cin >> amount;
        }
        void deposit() {
            float deposit_amount;
            cout << "\nEnter deposit amount: ";
            cin >> deposit_amount;
            amount += deposit_amount;
            cout << "\nDeposit successful. Current balance is: " << amount << endl;
        }
        void withdraw() {
            float withdraw_amount;
            cout << "\nEnter withdrawal amount: ";
            cin >> withdraw_amount;
            if (withdraw_amount > amount) {
                cout << "\nInsufficient balance." << endl;
                return;
            }
            amount -= withdraw_amount;
            cout << "\nWithdrawal successful. Current balance is: " << amount << endl;    
        }
};

class SavingsAccount : public Account {
    public:
        void deposit() {
            float deposit_amount;
            cout << "\nEnter deposit amount: ";
            cin >> deposit_amount;
            amount += deposit_amount;
            cout << "\nDeposit successful. Current balance is: " << amount << endl;
        }
        void withdraw() {
            float withdraw_amount;
            cout << "\nEnter withdrawal amount: ";
            cin >> withdraw_amount;
            if (withdraw_amount > amount) {
                cout << "\nInsufficient balance." << endl;
                return;
            }
            amount -= withdraw_amount;
            cout << "\nWithdrawal successful. Current balance is: " << amount << endl;
        }
};

class CurrentAccount : public Account {
    public:
        void deposit() {
            float deposit_amount;
            cout << "\nEnter deposit amount: ";
            cin >> deposit_amount;
            amount += deposit_amount;
            cout << "\nDeposit successful. Current balance is: " << amount << endl;
        }
        void withdraw() {
            float withdraw_amount;
            cout << "\nEnter withdrawal amount: ";
            cin >> withdraw_amount;
            if (withdraw_amount > amount) {
                cout << "\nInsufficient balance." << endl;
                return;
            }
            amount -= withdraw_amount;
            cout << "\nWithdrawal successful. Current balance is: " << amount << endl;    
        }
};

int main() {
    SavingsAccount s_account; 
    CurrentAccount c_account;
    int choice = 0;
    int s_choice = 0;
    char ch = 'y';
   do{
   
    cout<<"\n\n1. Savings Account\n2. Current Account\n3. Exit\nEnter your choice : ";
    cout << "Enter your choice for Type of Account you want : \n";
    cin >> choice ;
   
    
    
        switch(choice) {
          case 1:
          	cout << "\n you selected savings ";
                  s_account.values();
        
                  cout<<"\n\n1. Deposit\n2. Withdraw\n3. Display Balance\n4. Exit\nEnter your activity : ";
                  cin >> s_choice;

                  switch(s_choice) {
                      case 1:
                          s_account.deposit();
                          break;

                      case 2:
                          s_account.withdraw();
                          break;

                      case 3:
                         // s_account.display();
                          break;

                      case 4:
                          break;

                      default:
                          cout<<"\nInvalid choice.";
                  }
              
              break;

          case 2:
          	cout << "\n Current account";
              c_account.values();
           
             
                  cout<<"\n\n1. Deposit\n2. Withdraw\n3. Display Balance\n4. Exit\nEnter your activity : ";
                  cin >> s_choice;

                  switch(s_choice) {
                      case 1:
                          c_account.deposit();
                          break;

                      case 2:
                          c_account.withdraw();
                          break;

                      case 3:
                          //c_account.display();
                          break;

                      case 4:
                          break;

                      default:
                          cout<<"\nInvalid choice.";
                  }
              break;
          default:
              cout<<"\nInvalid choice.";
      }
      cout << "continue ????? : y/n ";
      cin >> ch;
      }while(ch == 'y');
      
    return 0; 
}
