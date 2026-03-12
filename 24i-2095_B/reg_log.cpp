#include <iostream>
#include "admin.h"
#include "admin.cpp"
#include "employee.h"
#include "employee.cpp"
#include "main.h"
#include "customer.cpp"
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

char user_name[20];
const char XOR_KEY = 'K';
char decryptedPassword[50];

bool areStringsEqual(const char* str1, const char* str2) {
    while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 != *str2) {
            return false;
        }
        str1++;
        str2++;
    }
    return (*str1 == '\0' && *str2 == '\0');
}
// idhr hum password ko encrypt kr rhe hein
void encryptPassword(char password[]) {
    for (int i = 0; password[i] != '\0'; i++) {
        password[i] ^= XOR_KEY; 
    }
}
// idhr hum ne decrypt krne ka function bnaya hai password ko
void decryptPassword(char password[]) {
    for (int i = 0; password[i] != '\0'; i++) {
        password[i] ^= XOR_KEY; 
    }
}

void string_cpy(char str1[], const char str2[]) {
    int i = 0;
    while (str2[i] != '\0') {
        str1[i] = str2[i];
        i++;
    }
    str1[i] = '\0';
}
// idhr hum check kr rhe hein keh login shi hai ya nhi
bool validatelogin(const char* user_name, const char* password, int entered_id, const char* filepath) {
    ifstream file(filepath);
    if (!file) {
        cout << "Error: Could not open the file!" << endl;
        return false;
    }
    char fileUsername[50], filePassword[50];
    int fileID;
    while (file >> fileID >> fileUsername >> filePassword) {
        string_cpy(decryptedPassword, filePassword);
        decryptPassword(decryptedPassword);
        if (fileID == entered_id && areStringsEqual(user_name, fileUsername) && areStringsEqual(password, decryptedPassword)) {
            return true;
        }
    }
    file.close();
    return false;
}
// idhr hum otp generate kra rhe hein takeh admin wo dal kr login ho ske
int otp_generate() {
    srand(time(0));
    int OTP = rand() % 900000 + 100000;
    ofstream file("data/otp.txt");
    file << OTP;
    file.close();
    return OTP;
}

int counter=0;
// idhr check kr rhe hein keh otp shi tha ya nhi
bool admin_log() {
    char password[50];
    int entered_id, entered_otp;

    cout << "Enter Username: ";
    cin.ignore();
    cin.getline(user_name, 50);

    cout << "Enter Password: ";
    cin.getline(password, 50);

    cout << "Enter ID: ";
    cin >> entered_id;

    const char* filepath = "data/admin.txt";
// ye check kr raha hai keh login shi ho gaya na
    if (validatelogin(user_name, password, entered_id, filepath)) {
        int generated_otp = otp_generate();        
        cout << "Enter the OTP sent: ";
        cin >> entered_otp;

        if (entered_otp == generated_otp) {
            cout << "Login successful!" << endl;
            return true;
        } else {
            // otp verification shi nhi hoyi hai
            cout <<"OTP verification failed!"<<endl;
        }
    } else {
        // ghlt credentials add kr diye hain
        cout<< "Invalid credentials!"<<endl;
        ofstream file("data/Activitylogs.txt",ios::app);
        if (!file) {
            cout << "Error opening the log file.\n";
            return false;
        }
        // ye bta raha hai keh kb or kis ne ghlt ids dale hein
        file<<"time"<< "|" << ti << "|" << " " << "username" << "|" << user_name << " " << "Threat alert\n";
        file.close();
        counter++;

        if(counter>3){
            cout << "account blocked\n";

            return false;
        } else {
            return false;
        }
    }
    return false;
}
// ye registration ke liye hai 
void registration() {
    cout<<"\033[34m";
    static int id_counter = 1;
    int role;
    char password[50];
    const char* filepath = nullptr;

    cout << "\n====================================" << endl;
    cout << "       Register as:                 " << endl;
    cout << "====================================" << endl;
    cout << "1. Admin\n2. Employee\n3. Customer\nEnter your choice: ";
    cin >> role;
    cin.ignore();

    switch (role) {
        case 1:
        // idhr hum ne file ka naam diya hai as a path kr ke or pointer se ise point kr diya hai
            filepath= "data/admin.txt";
            break;
        case 2:
        // idhr bhi
            filepath= "data/employee_cred.txt";
            break;
        case 3:
        // idhr bhi
            filepath= "data/customers_credentials.txt";
            break;
        default:
        // ghlt choice dal di hai
            cout<<"Invalid choice.Registration canceled." << endl;
            return;
    }

    cout << "\nEnter a username: ";
    cin.getline(user_name,50);
    cout << "Enter a password: ";
    cin.getline(password,50);
    encryptPassword(password);

    ifstream infile(filepath);
    if (!infile) {
        cout << "Error: Unable to open file for reading.\n";
        return;
    }

    char fileUsername[50], filePassword[50];
    int fileID;
    while (infile >> fileID >> fileUsername >> filePassword) {
        if (areStringsEqual(fileUsername, user_name)) {
            cout << "Username already exists. Try a different one.\n";
            infile.close();
            return;
        }
    }
    infile.close();

    ofstream outfile(filepath, ios::app);
    if (!outfile) {
        cout << "Error: Unable to open file for writing.\n";
        return;
    }
    outfile << id_counter++ << " " << user_name << " " << password << endl;
    outfile.close();
    cout<<"\033[0m";
    cout<<"\033[1m";
    cout << "Registration successful!\n";
    cout<< "\033[0m";
}

int count = 0;

void login_customer_employee(int role) {
    cout<<"\033[33m";
    bool found=false;
    char password[50];
    int entered_id;
    const char* filepath = (role == 1) ? "data/employee_cred.txt" : "data/customers_credentials.txt";

    cout << "\nEnter Username: ";
    cin.ignore();
    cin.getline(user_name,50);

    cout << "Enter Password: ";
    cin.getline(password,50);

    cout << "Enter ID: ";
    cin >> entered_id;

    if (validatelogin(user_name, password, entered_id, filepath)) {
        cout << "Login successful!\n";
        bool found=true;
       
        if (role == 1) {
            cout << "Employee Menu Under Development.\n";
            displayEmployeeMenu();
        } else {
            cout << "Customer Menu Under Development.\n";
            customermenu();
        }
        cout<<"\033[0m";
    }  
    else {
        bool found=false;
        cout<<"\033[31m";
        cout << "Invalid credentials!\n";
        count++;
        
        ofstream file("data/Activitylogs.txt", ios::app);
        if (!file) {
            cout << "Error opening the log file.\n";
            return;
        }
        file << "time" << ti << "| " << user_name << " " << "Threat alert\n";
        file.close();
        
        if (count > 3) {
            cout << "YOUR ACCOUNT HAS BEEN BLOCKED\n";
            cout<<"\033[0m";
           exit(0);
        } else {
            login_customer_employee(role);
        }
    }
}

int main() {
    char choice;
    cout<<"\033[32m";
  
    while (true) {
        cout << "\n====================================" << endl;
        cout << "       SecureShop Main Menu         " << endl;
        cout << "====================================" << endl;
        cout << "A. Register\nB. Login (Customer/Employee)\nC. Admin Login (2FA)\nD. Exit\nEnter your choice: ";
        cin >> choice;
        cout<<"\033[0m";
        cout<<"\033[32m";
        switch (choice) {
            case 'A':
                registration();
                break;
            case 'B': {
                int role;
                cout << "Enter Role:\n1. Employee\n2. Customer\n";
                cin >> role;
                if (role == 1 || role == 2) {
                   login_customer_employee(role);
                } else {
                    cout << "Invalid Role. Try Again.\n";
                }
                break;
            }
          
            case 'C':
                if (admin_log()) {
                    admin_menu();
                }
                break;
           
            case 'D':
            // bye bye kehne ke liye hai 
                cout << "Goodbye!" << endl;
                return 0;
            default:
                cout<<"\033[31m";
                // koyi ghlt dal di hai choice
                cout << "Invalid choice. Try again." << endl;
        }
    }
    return 0;
}

