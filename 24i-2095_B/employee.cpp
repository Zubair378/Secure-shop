#include "employee.h"

using namespace std;


extern char user_name[20];
// custome rki trf se support ka jawab de ga
void supportresolved() {
    ifstream support("data/support.txt", ios::in); // Open the support file for reading
    if (!support) {
        cout << "Error: Unable to open support file.\n";
        return;
    }

    char support_user_name[100];  // Buffer for the username
    char support_message[300];   // Buffer for the support message
    char resolved_message[300];  // Buffer for the resolved message
    char status;                 // Support request status (0 or 1)
    int count = 0;               // Line counter for unresolved queries

    // Display unresolved requests
    cout << "\nUnresolved Support Requests:\n";
    while (support >> support_user_name >> status) {
        count++;
        support.getline(support_message, 300, '|'); // Read the support message
        if (status == '0') {
            cout  << count-1 << ". Customer Username: " << support_user_name
                 << " | Support Message: " << support_message << endl;
        }
    }
    support.close(); // Close the input file

    if (count == 0) {
        cout << "No unresolved support requests found.\n";
        return;
    }

    // Ask the employee to select a request to resolve
    int line_num;
    cout << "\nEnter the line number of the request to resolve: ";
    cin >> line_num;
    line_num+=1;

    // Ask the employee to add a resolved message
    cout << "Enter your resolved message: ";
    cin.ignore();
    cin.getline(resolved_message, 300, '\n');

    ifstream input("data/support.txt", ios::in);  // Reopen the file for reading
    ofstream temp("data/temp_support.txt", ios::out); // Temporary file for updated data
    if (!input || !temp) {
        cout << "Error: Unable to process files.\n";
        return;
    }

    count = 0;
    bool success = false; // To check if the request was successfully resolved
    while (input >> support_user_name >> status) {
        input.getline(support_message, 300, '|'); // Read the support message

        if (++count == line_num && status == '0') {
            // Mark the selected request as resolved and add the resolved message
            temp << support_user_name << " 1 " << support_message 
                 << " | Resolved: " << resolved_message << " |\n";
            success = true;
            cout << "Support request resolved successfully.\n";
        } else {
            // Copy the line as-is to the temporary file
            temp << support_user_name << " " << status << support_message << "|\n";
        }
    }

    input.close();
    temp.close();

    if (success) {
        // Replace the original file with the updated temporary file
        remove("data/support.txt");
        rename("data/temp_support.txt", "data/support.txt");
    } else {
        cout << "Invalid selection or request already resolved.\n";
    }
} 





// price ko eidt kr skta hai items ki employee
void edit_by_price(){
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

// Close the file after reading
file.close();

// Modify the product ID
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


}









// quantity ko edit kr skta hai
void edit_by_quantity(){
    fstream file("data/stock.txt", ios::in);
if (!file) {
    cout << "Error opening the file\n";
    return;
}
int prod_id;
cout<<"enter the prod_id  you want to edit its quantity\n";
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
// diff arrays bnayein ge data tore krne ke liye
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
}
// apne stock mein add kr skte hon
void add_in_catalog(){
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
// us ki id de kr us se edit krna 
void edit_by_id(){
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


}
// notifications add krna 
void add_notfications(){

char promocode[20];
float discount;

    fstream file;
    file.open("data/notifications.txt",ios::app|ios::out);
     fstream files;
     files.open("data/promo.txt",ios::in);
     while(files >> promocode >> discount){
       file << promocode << discount <<endl;
       
     }
cout<<"notifications added successfully\n";
files.close();
file.close();

}
// delete kr sktre hon hum items apni file mein se
 void delete_items(){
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
 }

 // product availability check krna keh kiya prodyc available bhi hia ya nhi
void productavailability(){
int product_id;
char name[20];
float price;
int quantity;
char category[20];


ifstream stock("data/stock.txt",ios::in);
 if(!stock){
    cout<<"error found not opening the file"<<endl;
    return;
 }
 cout<<"checking stock levels"<<endl;
 while(stock >> product_id >> name >> price >> quantity >> category){
    if( quantity < 10 ){
       cout << "ALERT! Product ID: " << product_id 
                 << ", Name: " << name 
                 << " is below the stock alert level with Quantity: " << quantity << endl;
        } else{
cout << "Product ID: " <<product_id 
                 << ", Name: " <<name 
                 << " has sufficient stock with Quantity: " <<quantity << endl;
        }
       

 }
 stock.close();

 }
// apna feedback de skte hon hum 
void givefeedbackanswer(){
int id;
    char line[100];
    char response[100];
    bool found = false;

    ifstream feedbackFile("data/feedback.txt", ios::in);
    if (!feedbackFile) {
        cout << "Error: Could not open feedback file!\n";
        return;
    }

    ofstream tempFile("data/temp.txt", ios::out);
    if (!tempFile) {
        cout << "Error: Could not create temporary file!\n";
        feedbackFile.close();
        return;
    }

    while (feedbackFile.getline(line, 100)) {
        cout << "Query: " << line << "\n";

        // Ask user if they want to respond to this query
        cout << "Do you want to respond to this query? (y/n): ";
        char choice;
        cin >> choice;

        if (choice == 'y' || choice == 'Y') {
            cin.ignore(); // Clear input buffer
            cout << "Enter your response: ";
            cin.getline(response, 100);

            // Append the response to the query
            tempFile << line << " Response: " << response << endl;
            found = true;
        } else {
            // Write the original query back to the temp file without changes
            tempFile << line << endl;
        }
    }

    feedbackFile.close();
    tempFile.close();

    if (found) {
        // Replace original feedback file with updated temp file
        remove("data/feedback.txt");
        rename("data/temp.txt", "data/feedback.txt");
        cout << "Responses added successfully!\n";
    } else {
        // No responses added, remove temp file
        remove("data/temp.txt");
        cout << "No responses were added.\n";
    }
}

// sales ko check kr skte hon employee apne naam se btaye ga kitni sale hoyi hai
void salescheck(){
    int id;
char employeeName[30];
    char customerName[30];
    int productID, quantity;
    float price;
    char productName[30];
    char category[20];
    ifstream file;
    file.open("data/cart.txt",ios::in);
    if(!file){
        cout<<"error in the opening of the file\n";
        return;
    }

    ofstream files;
    files.open("data/sales.txt",ios::app|ios::out);
    if(!files){
        cout<<"error in the openig of the file\n";
        return;
    }
    cout <<"Enter Customer Name: ";
    cin.ignore();
    cin.getline(customerName, 30);

    cout<<"Enter Product ID: ";
    cin >> productID;
    cout<<"Enter Product Name: ";
    cin.ignore();
    cin.getline(productName, 30);
    cout <<"Enter Product Price: ";
    cin >> price;
cout<<"Enter Quantity: ";
    cin >> quantity;
    float totalPrice = price * quantity;

    
        files << "employee username"<<"|"<< user_name<<endl;
        files << "customer name   "<<" |"<< customerName<<endl;
        files << "timestamp"<<" |"<< ti <<endl;
        files <<"product id"<<"| "<<productID <<endl;
        files <<"product name"<<"| "<<productName <<endl;
        files <<"product price"<<"|"<<price <<endl;
    

cout<<"\n transaction recorded successfully\n";
files.close();
file.close();

}

// apna employee ka menu display krna 
void displayEmployeeMenu() {
     cout<<"\033[35m";
    int choice;
         cout << "\n=========================================\n";
         cout << "            Employee Main Menu           \n";
         cout << "=========================================\n";

    do {
        cout << "\n--- Employee Menu ---\n";
        cout << "||1. Add Product to Catalog      ||\n";
        cout << "||2. Edit Product by ID          ||\n";
        cout << "||3. Edit Product by Price       ||\n";
        cout << "||4. Edit Product by Quantity    ||\n";
        cout << "||5. Delete Product              ||\n";
        cout << "||6. Check Product Availability  ||\n";
        cout << "||7. Resolve Support Inquiry     ||\n";
        cout << "||8. Give Feedback Response      ||\n";
        cout << "||9. Check Sales                 ||\n";
        cout<<  "||10. add notifications          ||\n";
        cout << "||0. Exit                        ||\n";
        cout << "Enter your choice: ";
        cin >> choice;                                    

        switch (choice) {
            case 1:
           cout<< "\033[31m";
                add_in_catalog();
                break;
            case 2:
            cout<<"\033[32m";
                edit_by_id();
                break;
            case 3:
            cout<<"\033[33m";
                edit_by_price();
                break;
            case 4:
                 cout<<"\033[34m";
                edit_by_quantity();
                break;
            case 5:
                 cout<<"\033[35m";
                delete_items();
                break;
            case 6:
                 cout<<"\033[36m";
                productavailability();
                break;
            case 7:
                 cout<<"\033[32m";
                supportresolved();
                break;
            case 8:
                cout<<"\033[1m";
                givefeedbackanswer();
                break;
            case 9:
                 cout<<"\033[31m";
                salescheck();

                break;
                case 10:
                     cout<<"\033[32m";
                add_notfications();
                break;
            case 0:
                 cout<<"\033[31m";
                cout << "Exiting the menu.\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 0);
}




