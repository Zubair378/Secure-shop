#include "admin.h"

using namespace std;

// ye time wala declare krwya hai 
time_t now=time(0);
char* ti=ctime(&now);
// idhr hum ne apne pichle username ko idhr bhi link kr diya hai
extern char user_name[20];
// ye admin ke pass bhi bilkul employee wale akhtiyarat hain
void add_user(const char *filepath, int id, const char *name, const char *password) {
   ifstream infile(filepath);
    if (!infile) {
        cout << "Error: Unable to open file for reading.\n";
        return;
    }
        
    char fileUsername[50], filePassword[50];
    int fileID;
    while (infile >> fileID >> fileUsername >> filePassword) {
        if (areStringsEqual(fileUsername, name)) {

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
    outfile << id++ << " " << name << " " << password << endl;
    outfile.close();

    cout << "Registration successful!\n";

   
    // idhr audit ho jata hai jis admin ne jo kaam kiya hai
fstream files;
files.open("data/audit.txt",ios::app|ios::out);

files<<"admin name"<<" "<<  user_name <<" "<<  id <<" "<< "useradded_completed"<<"|"<<"time"<<ti<<endl;
files.close();

outfile.close();

}
// idhr hum apne bulk ke andr chezein dal rhe hein apni stock mein se
void export_bulk(){
int id;
char name[20];
char category[20];
int quantity;
float price;
fstream file;
file.open("data/bulk.txt",ios::out|ios::app);
if(!file){
    cout<<"error opening in the file\n";
    return;
}

fstream files("data/stock.txt",ios::in);

if(!files){
    cout<<"error opening in the file\n";
    return;
}
 bool found=false;
 cout<<"export the items from our file to our bulk\n";
while( files >> id >> name >> price >> quantity >> category){
    found=true;

    file <<" "<< id <<" "<< name <<" "<< price <<" "<< quantity <<" "<< category<<endl;                                


}
if(found){
       // idhr pta chl raha hai likha ajata hai keh bulk update ho chuka hai
 cout<<"bulk updated successfully\n";
}

if(!found){
cout<<"there is no id mathcing with the bulk \n";

}
file.close();
files.close();

ofstream filess("data/stock.txt",ios::trunc);

if(!filess){
    cout<<"error opening in the file\n";
    return;
}
filess.close();
}

// idhr hum apne bulk ke andr apni file jo stock hai chez dal rhe ehin
void bulking(){

int id;
char name[20];
char category[20];
int quantity;
float price;
fstream file;
file.open("data/bulk.txt",ios::in);
if(!file){
    cout<<"error opening in the file\n";
    return;
}

ofstream files("data/stock.txt",ios::app|ios::out);

if(!files){
    cout<<"error opening in the file\n";
    return;
}
 bool found=false;
 cout<<"import the items from bulk to our file\n";
while( file >> id >> name >> price >>quantity >>category){
    found=true;

    files <<" "<< id <<" "<< name <<" "<< price <<" "<< quantity <<" "<< category<<endl;                                
   


}
if(found){
     cout<<"stock updated successfully\n";
}

if(!found){
cout<<"there is no id mathcing with the bulk \n";

}
file.close();
files.close();

ofstream filess;
filess.open("data/bulk.txt",ios::trunc);
if(!file){
    cout<<"error opening in the file\n";
    return;
}
filess.close();

}

// here admin can edit id of every person
void admin_edit_by_id(){
    fstream file("data/stock.txt", ios::in);

if (!file) {
    cout << "Error opening the file\n";
    return;
}
int prod_id;
cout<<"enter the prod_id you want to edit\n";
cin>>prod_id;

int linecount = 0;

// First, count lines in the file
char line[100];
while (file.getline(line, 100)) {
    linecount++;
}

file.clear();
file.seekg(0, ios::beg); // Reset file pointer to beginning

// Arrays for storing data
int* id = new int[linecount];
float* price = new float[linecount];
int* quantity = new int[linecount];
char** name = new char*[linecount];
char** category = new char*[linecount];

for (int i = 0; i < linecount; i++) {
    name[i] = new char[20];
    category[i] = new char[20];
    file >> id[i] >> name[i] >> price[i] >> quantity[i] >> category[i];
}

// Close the file after reading
file.close();

// Modify the product ID
bool found = false;
for (int i = 0; i < linecount; i++) {
    if (id[i] == prod_id) {
        found = true;
        cout << "Enter the new ID: ";
        cin >> id[i]; // Update the ID
        break;
    }
}

if (!found) {
    cout << "Product ID not found!\n";
} else {
    // Rewriting the file with updated content
    ofstream outfile("data/stock.txt", ios::out);
    for (int i = 0; i < linecount; i++) {
        outfile << id[i] << " " << name[i] << " " << price[i] << " "
                << quantity[i] << " " << category[i] << endl;
    }
    outfile.close();
    cout << "File updated successfully.\n";
}

// Free allocated memory
for (int i = 0; i < linecount; i++) {
    delete[] name[i];
    delete[] category[i];
}
delete[] id;
delete[] price;
delete[] quantity;
delete[] name;
delete[] category;



fstream files;
files.open("data/audit.txt",ios::app|ios::out);

files<<"admin name"<<" "<<  user_name <<" "<<  id <<" "<< "user id added_completed"<<"|"<<"time"<<ti<<endl;
files.close();

}
// idhr admin apne item ki price change kr skta hai
void admin_edit_by_price(){



    fstream file("data/stock.txt", ios::in);
if (!file) {
    cout << "Error opening the file\n";
    return;
}
int prod_id;      
cout<<"enter the prod_id  you want to edit its price\n";
cin>>prod_id;

int linecount = 0;

// First, count lines in the file
char line[100];
while (file.getline(line, 100)) {
    linecount++;
}

file.clear();
file.seekg(0, ios::beg); // Reset file pointer to beginning

// Arrays for storing data
int* id = new int[linecount];
float* price = new float[linecount];
int* quantity = new int[linecount];
char** name = new char*[linecount];
char** category = new char*[linecount];

for (int i = 0; i < linecount; i++) {
    name[i] = new char[20];
    category[i] = new char[20];
    file >> id[i] >> name[i] >> price[i] >> quantity[i] >> category[i];
}


file.close();


bool found = false;
for (int i = 0; i < linecount; i++) {
    if (id[i] == prod_id) {
        found = true;
        // nyi price dalo
        cout << "Enter the new price: ";
        cin >> price[i]; // Update the ID
        break;
    }
}

if (!found) {
    cout << "Product ID not found!\n";
} else {
    // Rewriting the file with updated content
    ofstream outfile("data/stock.txt", ios::out);
    for (int i = 0; i < linecount; i++) {
        outfile << id[i] << " " << name[i] << " " << price[i] << " "
                << quantity[i] << " " << category[i] << endl;
    }
    outfile.close();
    cout << "File updated successfully.\n";
}

// Free allocated memory
for (int i = 0; i < linecount; i++) {
    delete[] name[i];
    delete[] category[i];
}
delete[] id;
delete[] price;
delete[] quantity;
delete[] name;
delete[] category;
fstream files;
files.open("data/audit.txt",ios::app|ios::out);

files<<"admin name"<<" "<<  user_name <<" "<<  id <<" "<< "price edited_completed"<<"|"<<"time"<<ti<<endl;
files.close();


}
// admin quantity edit kr skta hai apni item ki quantity ko
void admin_edit_by_quantity(){


    fstream file("data/stock.txt", ios::in);
if (!file) {
    cout << "Error opening the file\n";
    return;
}
int prod_id;
cout<<"enter the prod_id  you want to edit its quantity\n";
cin>>prod_id;

int linecount = 0;
// idhr apni lines ko count kr skta hai kitni hai file emin
char line[100];
while (file.getline(line, 100)) {
    linecount++;
}

file.clear();
file.seekg(0, ios::beg); // Reset file pointer to beginning

// Arrays for storing data
int* id = new int[linecount];
float* price = new float[linecount];
int* quantity = new int[linecount];
char** name = new char*[linecount];
char** category = new char*[linecount];

for (int i = 0; i < linecount; i++) {
    name[i] = new char[20];
    category[i] = new char[20];
    file >> id[i] >> name[i] >> price[i] >> quantity[i] >> category[i];
}

// Close the file after reading
file.close();

// Modify the product ID
bool found = false;
for (int i = 0; i < linecount; i++) {
    if (id[i] == prod_id) {
        found = true;
        cout << "Enter the new quantity: ";
        cin >> quantity[i]; // Update the ID
        break;
    }
}

if (!found) {
    cout << "Product ID not found!\n";
} else {
    // Rewriting the file with updated content
    ofstream outfile("data/stock.txt", ios::out);
    for (int i = 0; i < linecount; i++) {
        outfile << id[i] << " " << name[i] << " " << price[i] << " "
                << quantity[i] << " " << category[i] << endl;
    }
    outfile.close();
    cout << "File updated successfully.\n";
}

// Free allocated memory
for (int i = 0; i < linecount; i++) {
    delete[] name[i];
    delete[] category[i];
}
delete[] id;
delete[] price;
delete[] quantity;
delete[] name;
delete[] category;


fstream files;
files.open("data/audit.txt",ios::app|ios::out);

files<<"admin name"<<" "<<  user_name <<"| "<<"product id"<<"|"<<  id <<" "<< "quantity edited_completed"<<"|"<<"time"<<ti<<endl;
files.close();

}
void admin_delete_items(){



    fstream file("data/stock.txt", ios::in);
if (!file) {
    cout << "Error opening the file\n";
    return;
}
int prod_id;
cout<<"enter the prod_id you want to edit\n";
cin>>prod_id;

int linecount = 0;

// First, count lines in the file
char line[100];
while (file.getline(line, 100)) {
    linecount++;
}

file.clear();
file.seekg(0, ios::beg); // Reset file pointer to beginning

// Arrays for storing data
int* id = new int[linecount];
float* price = new float[linecount];
int* quantity = new int[linecount];
char** name = new char*[linecount];
char** category = new char*[linecount];

for (int i = 0; i < linecount; i++) {
    name[i] = new char[20];
    category[i] = new char[20];
    file >> id[i] >> name[i] >> price[i] >> quantity[i] >> category[i];
}

// Close the file after reading
file.close();

// Modify the product ID
bool found=false;
    // Rewriting the file with updated content
    ofstream outfile("data/stock.txt", ios::out);
    for (int i = 0; i < linecount; i++) {
         if (id[i] == prod_id) {
        cout<<"record deleted successfully\n";
                found = true;
        continue;
         }
        outfile << id[i] << " " << name[i] << " " << price[i] << " "
                << quantity[i] << " " << category[i] << endl;
    }
    outfile.close();
    cout << "File updated successfully.\n";
 


// Free allocated memory
for (int i = 0; i < linecount; i++) {
    delete[] name[i];
    delete[] category[i];
}
delete[] id;
delete[] price;
delete[] quantity;
delete[] name;
delete[] category;


fstream files;
files.open("data/audit.txt",ios::app|ios::out);

files<<"admin name"<<" "<<  user_name <<"| "<<"product id"<<"|"<<  id <<"|"<< "deletion of item_completed"<<"|"<<"time"<<ti<<endl;
files.close();


}void additionofitems(){
int product_id;
    char name[10];
    char category[10];
    float price;
    int quantity;

    cout<<"Enter the id of the new product\n";
    cin>>product_id;
    cout<<"enter the name of the new product\n";
    cin.ignore();
    cin.getline(name,10,'\n');
    cout<<"enter the price of the new item\n";
    cin>>price;
      cout<<"enetr the quantity of the new item\n";
    cin>>quantity;
    cout<<"enetr the category of the new item\n";
    cin.ignore();
    cin.getline(category,10,'\n');
  

    ofstream stock;
    stock.open("data/stock.txt",ios::app|ios::out);
    if(!stock){
        cout<<"error in the opening of file\n";
        return ;
stock.close();
    }
      if(price<0||quantity<0){
        cout<<"error in the price and the quanity\n";
        return;
    }
    else{
    stock << product_id <<" "<< " "<<  name <<" "<< price <<" "<< quantity << " "<<category<<endl;
    cout<<"product added successfully \n";
    }

    stock.close();

}
// idhr us ke pass show ho ga keh wo apne pruduct ke sath kiya krna chhata hai
void inventorymanagement(){
int choice;
cout<<"enter the choice you want to do \n 1. edit by id \n 2. edit by price \n 3. edit by quantity \n 4 delete items\n ";
cin>>choice;

switch(choice){

case 1:

 admin_edit_by_id();
break;
case 2:
admin_edit_by_price();
break;
case 3:
 admin_edit_by_quantity();
break;

case 4:
 admin_delete_items();
break;
case 5:
additionofitems();
break;


 default:
 cout<<"error invalid choice\n";

}



}
// idhr admin ke pass akhtiyar hai keh wo ksii bhi ko add kr skta hai
void add_function() {
     char name[50], password[50], filepath[30];
    int choice;
    int id;

    cout << "Enter the type of user you want to add:\n";
    cout << "1. Customer\n2. Employee\n3. Admin\n";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid choice. Please try again.\n";
        return;
    }

    cout << "Enter the ID of the new user: ";
    cin >> id;
    cin.ignore(); // To clear the input buffer

    cout << "Enter the name of the new user: ";
    cin.getline(name, 50);

    cout << "Enter the password of the new user: ";
    cin.getline(password, 50);

    // user ke mutabiq filepath set kero
    if (choice == 1) {
        string_cpy(filepath, "data/customers_credentials.txt");
    } else if (choice == 2) {
        string_cpy(filepath, "data/employee_cred.txt");
    } else if (choice == 3) {
        string_cpy(filepath, "data/admin.txt");
    }

    // user ko file-e-maqsooda men add kere
    add_user(filepath, id, name, password);
}  
// idhr admin apni mrzi se ksii ko bhi nikal skta hai 
void remove_user(const char* filepath, int del_id) {
    char password[30];
    char name[20];
    int id;

    ifstream file(filepath, ios::in);
    if (!file) {
        cout << "Error opening the file: " << filepath << endl;
        return;
    }

    ofstream temp("data/temp.txt", ios::app | ios::out);
    if (!temp) {
        cout << "Error creating temporary file: temp.txt" << endl;
        file.close();
        return;
    }

    bool user_removed = false;

    while (file >> id >> name >> password) {
        if (del_id == id) {
            fstream audit_file("data/audit.txt", ios::app | ios::out);
            if (audit_file) {
                audit_file <<"admin name:"<<" "<< user_name<<" "<< del_id << " " << "userremoved_completed"<<"|"<<"time"<<ti<< endl;
                audit_file.close();
            } else {
                cout << "Error writing to audit file: audit.txt" << endl;
            }
            user_removed = true; 
            continue; 
        }  
        temp << id << " " << name << " " << password << endl;
    }

    file.close();
    temp.close();
    if (user_removed) {
        remove(filepath); 
        rename("data/temp.txt", filepath); 
        cout << "User with ID " << del_id << " removed successfully." << endl;
    } else {
        remove("data/temp.txt"); 
        cout << "User with ID " << del_id << " not found." << endl;
    }
}
// idhr remove kr skta hai 
void remove_fucntion(){

int del_id;

       char name[50], password[50], filepath[30];
    int choice;

    cout << "Enter the type of user you want to remove:\n";
    cout << "1. Customer\n2. Employee\n3. Admin\n";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid choice. Please try again.\n";
        return;
    }

    cout << "Enter the ID of the  user you want to remove: ";
    cin >> del_id;
    cin.ignore(); 


    if (choice == 1) {
        string_cpy(filepath, "data/customers_credentials.txt");
    } else if (choice == 2) {
        string_cpy(filepath, "data/employee_cred.txt");
    } else if (choice == 3) {
        string_cpy(filepath, "data/admin.txt");
    }

 
    remove_user(filepath, del_id);
}

// idhr admin promo code change rk ke dal skta hai
void edit_promos(){



  char entered_promo[30];
  int discount;

    
    cout << "Enter the promo code you want to add to the file: \n";

         cin.ignore();
    // Read the promo code
    cin.getline(entered_promo, 30, '\n'); 

    cout<<"enter the dscount on that promo code you want to give\n";
    cin>>discount;
    while(discount<0||discount>80){
        cout<<"error disocunt out of range\n";
        return;
    }

    ofstream file("data/promo.txt", ios::app);
    if (!file) {
        cout << "Error: Unable to open the file." << endl;
        return;
    }

 if(discount>0&&discount<100){
    file << entered_promo <<" " <<discount<< endl;
  fstream audit_file("data/audit.txt", ios::app | ios::out);
            if (audit_file) {
                audit_file <<"admin name"<<user_name<< entered_promo << " " << "promocodeaddition_completed" <<"|"<<"time"<<ti<< endl;
                audit_file.close();
            } else {
                cout << "Error writing to audit file: audit.txt" << endl;
            }


 }
    file.close();
    cout << "Promo code added successfully!" << endl;



}
// notification   add kr skta hai idhr
void addnotification(){
char promocode[20];
float discount;

    fstream file;
    file.open("data/notifications.txt",ios::app|ios::out);
     fstream files;
     files.open("data/promo.txt",ios::in);
     while(files >> promocode >> discount){
       file << promocode <<" "<< discount <<endl;
       
     }
cout<<"notifications added successfully\n";
files.close();
file.close();

}


void checksalesreport(){

    int id;
char employeeName[30];
    char customerName[30];
    int productID, quantity;
    float price;
    char productName[30];
    char category[20];
    char ch;
  
    ifstream files;
    files.open("data/sales.txt",ios::in);
    if(!files){
        cout<<"error in the openig of the file\n";
        return;
    }

while(files.get(ch)){
cout<<ch;
}


files.close();

}


void admin_menu() {
    int choice;
cout<<"\033[34m";
    while (true) {
        cout << "\n====================================\n";
        cout << "          Admin Menu                \n";
        cout << "====================================\n";
        cout << "||1. Add User                       ||\n";
        cout << "||2. Remove User                    ||\n";
        cout << "||3. Add/Edit Promo Codes           ||\n";
        cout << "||4. bulking the items              ||\n";
        cout<<  "||5. export bulk                    ||\n";
        cout<<  "||6. inventory managemnt            ||\n";
        cout<<  "||7. add notifications              ||\n";
        cout<<  "||8.check sales report              ||\n";
        cout<<  "||9.  Exit                          ||\n";
        cout << "Enter your choice: ";
        cin >> choice;
         cout<<"+++++++++++++++++++++++++++++++++++++\n";
         cout<<"-------------------------------------\n";
        switch (choice) {
            case 1:
                add_function();
                break;
            case 2:
             remove_fucntion();
                break;
            case 3:
                edit_promos();
                break;
            case 4:
                bulking();
                break;
            case 5:
                export_bulk();
                break;
            case 6:
                inventorymanagement();
                break;

                case 7:
                addnotification();
                break;

                case 8:
                checksalesreport();
                break;
                
            case 9:
                cout << "Exiting Admin Menu. Goodbye!\n";
                return;
               cout<< "\033[0m";
            default:
            cout<< "\033[31m";
                cout << "Invalid choice. Please try again.\n";
                  cout<< "\033[0m";
        }
    }
}

