#include "main.h"
using namespace std;


 bool discountApplied=false;
extern char user_name[20];




void viewnotification(){
char ch;
    fstream file;
    file.open("data/notifications.txt",ios::in);

    if(!file){
        cout<<"error in the opening of the file\n";
        return;
    }
    while(file.get(ch)){
        cout<<ch;
    }
file.close();
}
void search_item() {
    int choice;
  

        // choice enter krna ka kaha hai keh kiya krna chahte ho
        cout << "Enter the choice to search the item by: \n";
        cout << "1. By Product ID \n";
        cout << "2. By Price \n";
        cout << "3. By Range \n";
        cout << "4. By Category \n";
        cout << "5. By Availability \n";
        cout<<  "6. display itmes\n";
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                search_productid();
                break;
            case 2:
                search_price();
                break;
            case 3:
                search_range();
                break;
            case 4:
                search_category();
                break;
            case 5:
                availability();
                break;
                case 6:{
                     displayitems();
                }
            default:
                cout << "Invalid choice. Please enter a number between 1 and 5." << endl;
        }
    } 
       




// idhr to hum do strings ko compare kr rhe hein
bool compare_Strings(const char str1[20], const char str2[20]) {
    for (int i = 0; i < 20; i++) {
        // If characters mismatch or reach the end of either string
        if (str1[i] != str2[i]) {
            return false;
        }
        if (str1[i] == '\0' && str2[i] == '\0') {
            return true; // Both strings terminate at the same point
        }
    }
    return true; // Strings are equal up to the limit of 20 characters
}

          // idhr hum user ne jo product id put ki hain wo check kr rhe hein keh stoick 
          //mein pri hai ya nhi
void search_productid(){
    int search_id;
    cout << "Enter the Product ID to search: ";
     cin.ignore();
    cin >> search_id;
   
    fstream stock;
    stock.open("data/stock.txt", ios::in);
    int id, price, quantity;
    char name[20];
    char category[20];
    bool found = false;
// loop lga fdein ge to wo akhir tk dekhe ga bs ise aik formate de dena hai keh kis trhan check krna hai
    while(stock >> id >> name >> price >> quantity >> category){
        if(id == search_id){
cout << left << setw(10) << "ID" 
               << setw(15) << "Name" 
               << setw(10) << "Price" 
               << setw(10) << "Quantity" 
               << setw(10) << "Category" << endl;

           cout << left << setw(10) << id 
             << setw(15) << name 
             << setw(10) << price 
             << setw(10) << quantity 
             << setw(10) << category << endl;
            found = true;
break;
            
        }

    }
    // agr id na mili to wo keh de ga product not found

    if(!found) {
        cout << "Product not found!" << endl;
    }
    stock.close();
    char choice;
// mazeed koyi check krna chahta hai customer ya nhi
    cout<<"whether you want to check more press y otherwise n  and if want to go menu then press m\n";
    cin>>choice;
    if(choice=='y'){
        search_item();
    } else if(choice=='m'){
        customermenu();
    }
    else if(choice=='n') {
        add_cart();
        
    }
}
// ptrice search krne ka kaha hai idhr se
void search_price(){
    float min_price, max_price;
    cout << "Enter minimum price: ";
     cin.ignore();
    cin >> min_price;
    cin.ignore();
    cout << "Enter maximum price: ";
    cin >> max_price;
    

    fstream stock;
    stock.open("data/stock.txt", ios::in);
    int id, price, quantity;
    char name[20];
    char category[20];

    bool found = false;
    while(stock>> id >> name >> price >> quantity >> category){
        if(price>= min_price && price <= max_price){
            cout<< "Product Found: ID=" << id << ", Name=" << name << ", Price=" << price << ", Quantity=" << quantity << ", Category=" << category << endl;
            found= true;
        }
    }

    if(!found) {
        cout << "No products found in this price range." << endl;
    }
    stock.close();
    char choice;
    cout<<"whetehr you want to check more then press y otherwise n";
    cin>>choice;
    if(choice=='y'){
        search_item();
    }
    else if(choice=='n') {
        add_cart();
        
    }
}
// idhr same price ki trhan hi hai range ka kaha hai keh kitne se kitni price tk items pre hein wo ajyen ge
void search_range(){ float min_price, max_price;
    cout << "Enter minimum price: ";
     cin.ignore();
    cin >> min_price;
    cin.ignore();
    cout << "Enter maximum price: ";
    cin >> max_price;
    

    fstream stock;
    stock.open("data/stock.txt", ios::in);
    int id, price, quantity;
    char name[20];
    char category[20];

    bool found = false;
    while(stock>> id >> name >> price >> quantity >> category){
        if(price>= min_price && price <= max_price){
            cout<< "Product Found: ID=" << id << ", Name=" << name << ", Price=" << price << ", Quantity=" << quantity << ", Category=" << category << endl;
            found= true;
        }
    }

    if(!found) {
        cout << "No products found in this price range." << endl;
    }
    stock.close();
    char choice;
    cout<<"whetehr you want to check more then press y otherwise n and for menu m";
    cin>>choice;
    if(choice=='y'){
        search_item();
    }
    else if(choice=='n') {
        add_cart();
        
    }
    else if(choice=='m'){
        customermenu();
    }
}
    
// idhr check krein ge keh jo user ne id put ki hai item ki wo dukan per pri bhi hai ya  hnhi
void availability(){
    int searched_id;

    cout<<"enter the code id of the item";
      cin.ignore();
    cin>>searched_id;
  
    fstream stock;
    stock.open("data/stock.txt", ios::in);
    int id,  price, quantity;
    string name, category;

    while(stock >> id >> name >> price >> quantity >> category){
        if(searched_id==id){
        if(quantity==0){
            cout<<"product is unavailable";
        }
        else{
             cout<< "Product Found: ID=" << id << ", Name=" << name << ", Price=" << price << ", Quantity=" << quantity << ", Category=" << category << endl;
            
        }
        char choice;
    cout<<"whetehr you want to check more otherwise n for n and m for customer menu\n";
    cin>>choice;
    if(choice=='y'){
        search_item();
    }
    else if(choice=='n') {
        add_cart();
        
    } 
    else if(choice=='m'){
        customermenu();
    }

        }
    }


}
// idhr hum check kein ge keh catgeory jo customer ne put ki hai wo kaha pri hai idhr hamari stock per
void search_category(){
  ifstream search("data/stock.txt"); // Open the file
    if (!search.is_open()) {
        cerr << "Error: Could not open file!" << endl;
        return;
    }

    char line[100];
    int count = 0;


        // idhr hum lines count kr rhe hein takeh pointers allocation usi hisab se ho ske
    while (search.getline(line, 100, '\n')) {
        count++;
    }

    // Allocate memory dynamically for data arrays                     
    char** products = new char*[count];
    char** categories = new char*[count];
    float* prices = new float[count];
    int* quantities = new int[count];
    int* index = new int[count];

    // Reopen the file to read the data
    search.close();
    search.open("data/stock.txt");                                 
    search.getline(line, 100, '\n'); // Skip header
                           
    // Read data and allocate memory for strings
    for (int i = 0; i < count; i++) {
        products[i] = new char[20];
        categories[i] = new char[20];

        search >> index[i] >> products[i] >> prices[i] >> quantities[i] >> categories[i];

       
    }
char search_category[20];
    cout << "Enter a category to search: ";
    cin.ignore();
    cin.getline(search_category, 20);

    // Search for matching categories                                
    bool found = false;
    cout << "\nProducts with categories " << search_category[20] << ":\n";
    cout << "Index\tName\t\tPrice\tQuantity\tCategory\n";
    cout << "----------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        if (compare_Strings(categories[i],search_category)) {
            found = true;
            cout << index[i] << "\t" << setw(10) << left << products[i] << "\t"
                 << fixed << setprecision(2) << prices[i] << "\t"
                 << quantities[i] << "\t\t" << categories[i] << "\n";
        }
    }

    if (!found) {
        cout << "No products found with category "  << ".\n";
    }

    // Free allocated memory
    for (int i = 0; i < count; i++) {
        delete[] products[i];
        delete[] categories[i];
    }
    delete[] products;
    delete[] categories;
    delete[] prices;
    delete[] quantities;
    delete[] index;

    search.close(); // Close the file
}
    
// koyi bhi product stock se le kr apni cart mein add kr skte heon hum 
void additems() {
    char username[20];
    float price;
    char name[20];
    char category[20];
    int quantity;
    int id;
    int searched_id;
    int input_quantity;

    cout << "Enter the ID of the item you want to add to the cart: ";
    cin >> searched_id;
    cout << "Enter the quantity to add: ";
    cin >> input_quantity;

    ifstream stock("data/stock.txt",ios::in); // Open stock file for reading
    if (!stock) {
        cout << "Error: Unable to open stock file!" << endl;
        return;
    }

    ofstream cart("data/cart.txt", ios::app); // Open cart file in append mode
    if (!cart) {
        cout << "Error:Unable to open cart file!" << endl;
        stock.close();
        return;
    }

    ofstream temp("data/temp_stock.txt", ios::out); // Temporary file for updated stock
    if (!temp) {
        cout << "Error: Unable to create temporary file!" << endl;
        stock.close();
        cart.close();
        return;
    }

    bool found = false;
    while (stock >> id >> name >> price >> quantity >> category) {
        if (id == searched_id) {
            found = true;
            if (quantity >= input_quantity) {  
                cart << user_name<<" "<< id << " " << name << " " << price << " " << input_quantity << " " << category << endl;
                cout << "Item added successfully to the cart!" << endl;

                // Update quantity in the stock
                int updated_quantity = quantity - input_quantity;
                temp << id << " " << name << " " << price << " " << updated_quantity << " " << category << endl;
            } else {
                cout << "Error: Insufficient stock available!" << endl;
                temp << id << " " << name << " " << price << " " << quantity << " " << category << endl;
            }
        } else {
            // Write unchanged stock data
            temp << id << " " << name << " " << price << " " << quantity << " " << category << endl;
        }
    } // or jitni quantity ka hum cart mein add kr dein ge to hamari stock dubara se update hpo jye gi

    if (!found) {
        cout << "Error: Item not found in stock!" << endl;
    }

    // Close files
    stock.close();
    cart.close();
    temp.close();

    // Replace original stock file with updated file
    remove("data/stock.txt");
    rename("data/temp_stock.txt", "data/stock.txt");
}



// idhr hamare pass sare items jo stock mein pre hein display ho kr ajyein ge
void displayitems(){
int id;
char name[10];
float price;
int  quantity;
char category[20];
    char ch;
  fstream stock;
    stock.open("data/stock.txt", ios::in);
    while(!stock.eof()){
    stock.get(ch);
cout<<ch;
    }

    stock.close();
    add_cart();

}




// koyi bhi product agr hum ne delete krna ho to kr skte hein idhr se apni cart se
void deleteitems(){
    int searched_id;
    float price;
    char name[10];     
    char category[10];
    int quantity;
    int id;
      char cartpath[50];
   
    cout<<"enter the id of the item you want to delete  it from the cart";
    cin>>searched_id;
 ifstream cart("data/cart.txt",ios::in);
 if(!cart){
    cout<<"error in opening the file";
    return;

 }
bool found=false;
    ofstream temp("data/normal.txt",ios::out);
     
     while(cart >> id >> name >> price >> quantity >> category){
        if(searched_id==id){
            found=true;
            continue;
        }
        
         temp<< id << " " << name << " " << price << " " << quantity << " " << category << endl;
         
         
     }
     cout<<"id deleted successfully now you can see you cart"<<endl;
     if(!found){
        cout<<"id not found in the file";
     }
cart.close();
temp.close();

remove("data/cart.txt");
 rename("data/normal.txt","data/cart.txt");


}
// idhr hum n apni age ke liye jo items ki list bna kr rkhi hai us mein se chnaging ya delet krne ke liye banay hai
void deleteitemwishlist(){


int searched_id;
    float price;
    char name[10];     
    char category[10];
    int quantity;
    int id;
 
    cout<<"enter the id of the item you want to delete it from the wishlist";
    cin>>searched_id;
 ifstream cart("data/wishlist.txt",ios::in);
 if(!cart){
    cout<<"error in opening the file";
    return;

 }
bool found=false;
    ofstream temp("data/normal.txt",ios::out);
     
     while(cart >> id >> name >> price >> quantity >> category){
        if(searched_id==id){
            found=true;
            continue;
        }
        
         temp<< id << " " << name << " " << price << " " << quantity << " " << category << endl;
         
         
     }
     cout<<"id deleted successfully now you can see you cart"<<endl;
     if(!found){
        cout<<"id not found in the file";
     }
cart.close();
temp.close();

remove("data/wishlist.txt");
 rename("data/normal.txt","data/wishlist.txt");





}
// ye hamari wishlist display ho skti hai
void wishlist(){
    float price;
    char name[20];
    char category[20];
    int quantity;
    int id;
    int searched_id;

    int input_quantity;
    cout << "Enter the ID of the item you want to add to the wislist: ";
    cin >> searched_id;
    cout<<"enter the quantity to add\n";
    cin>>input_quantity;

    fstream stock("data/stock.txt",ios::in|ios::app); // Open stock file for reading
    if (!stock) {
        cout << "Error: Unable to open stock file!" << endl;
        return;
    }

    ofstream cart("data/wishlist.txt", ios::app); // Open cart file in append mode
    if (!cart) {
        cout << "Error: Unable to open wishlist file!" << endl;
        stock.close();
        return;
    }

    bool found = false;
    while (stock >> id >> name >> price >> quantity >> category) {

        if (id == searched_id) {
            found = true;
            cart <<user_name<<" "<< id << " " << name << " " << price << " " << input_quantity << " " << category << endl;
            cout << "Item added successfully to the cart!" << endl;
        }
    }
    if (!found) {
        cout << "Item not found!" << endl;
    }
    stock.close();
    cart.close();
int choice;
cout<<"if you want to add more items or delete any itmes from your wishlist then 1. deleteitemsfromwhishlits \n 2.additemsinwihslits\n 3. customer menu\n ";
switch(choice){
    case 1:{
        deleteitemwishlist();
    }
    case 2:{
        wishlist();
    }
    case 3:{
        customermenu();
    }
    default :{
        cout<<"error invalid choice";
    }
}



}


// is s epta chlta hai keh jo item user ne dekhna hai wo pra bhi hai ya nhi jahan se le raha hai udhr
bool productExists(int productID){
    int id;
    char name[30];
    int price;
    int quantity;
    char category[30];

    fstream productFileHandle("data/stock.txt",ios::in);
    if (productFileHandle.is_open()){
        while(productFileHandle>>id>>name>>price>>quantity>>category){
            if (id==productID){
                productFileHandle.close();
                return true;
            }
            
        }
        productFileHandle.close();
        return false;
    }
   
return false;
}
// idhr se customer apni support requets admin or employee ko bhej skta hai takeh wo is per ghor frmayein
void supportRequest() {
    char supportMessage[300]; // Buffer to store the inquiry message

    cout << "Enter your inquiry: ";
    cin.ignore();
    cin.getline(supportMessage, 300, '\n'); // Read the message from the user

    ofstream support;
    support.open("data/support.txt", ios::out | ios::app); // Open the file in append mode
    if (!support) {
        cout << "Error: Unable to open support file.\n";
        return;
    }

    // Write the username, status (0 for unresolved), and the message to the file
    support << user_name << " 0 " << supportMessage << " |\n";
    support.close(); // Close the file
    cout << "Support request submitted successfully.\n";
}
// idhr customer apna koyi bhi feedback de skta hai jo use munasib lge shop ya us kikisi cheez ke hawale se
void feedback(){
    int id;

    char feedback[60];
    fstream feed;
    feed.open("data/feedback.txt",ios::out|ios::app);
    if(!feed){
        cout<<"error in the opening file\n";
        feed.close();
    }
cout<<"enter the id you want to give feedback about it\n";
cin>>id;
    cout<<"enter your feedback";
    cin.ignore();
    cin.getline(feedback,60);
    feed<<id<<"|"<<feedback<<endl;
    feed.close();
    cout<<"Thanks for giving  feedback \n";
 



}
bool compare_promostrings(const char enteredCode[], const char promoCode[]) {
    int i = 0;
    while (enteredCode[i] != '\0' && promoCode[i] != '\0') {
        if (enteredCode[i] != promoCode[i]) {
            return false; // Strings do not match
        }
        i++;
    }
    return enteredCode[i] == '\0' && promoCode[i] == '\0'; // Return true if both strings end together
}

// Function to validate promo code without using vectors
int validatepromoCode(const char* enteredCode) {
    ifstream promoFile("data/promo.txt", ios::in);
    if (!promoFile) {
        cerr << "Error: Could not open promo.txt" << endl;
        return -1;
    }

    char promoCode[30];
    int discount;

    while (promoFile >> promoCode >> discount) {
        if (compare_promostrings(enteredCode, promoCode)) {
            promoFile.close();
            return discount; // Return discount if promo code matches
        }
    }

    promoFile.close();
    return -1; // Promo code not found
}

// Function to apply discount
void applyDiscount(float& totalPrice) {
    char enteredCode[30];
    cout << "Enter your promo code to apply the discount: ";
    cin.ignore(); // Clear input buffer
    cin.getline(enteredCode, 30);

    int discount = validatepromoCode(enteredCode);
    if (discount == -1) {
        cout << "Invalid promo code. No discount applied." << endl;
        return;
    }

    cout << "Promo code applied! You received a " << discount << "% discount." << endl;

    // Apply the discount
    totalPrice -= totalPrice * (discount / 100.0);

    cout << "Total price after discount: " << fixed << setprecision(2) << totalPrice << endl;
}
// Function to confirm purchase
void confirmpurchase(float totalPrice) {
    int id;
    char name[20];
    int price;
    int quantity;
    char category[20];
    ifstream cartFile("data/cart.txt", ios::in);
    if (!cartFile) {
        cout << "Error: Cannot open 'cart.txt'. Make sure the file exists.\n";
        return;
    }
    ofstream ordersFile("data/orders.txt", ios::app);
    if (!ordersFile) {
        cout << "Error: Cannot open 'orders.txt'. Check file permissions.\n";
        cartFile.close();
        return;
    }
    // Record cart details in the orders file
    ordersFile << "Customer: " << user_name << endl;
    ordersFile << left << setw(10) << "ID" 
               << setw(15) << "Name" 
               << setw(10) << "Price" 
               << setw(10) << "Quantity" 
               << setw(10) << "Category" << endl;
    ordersFile << "---------------------------------------------------------" << endl;

    while (cartFile >> user_name >> id >> name >> price >> quantity >> category) {
        ordersFile << left << setw(10) << id 
                   << setw(15) << name 
                   << setw(10) << price 
                   << setw(10) << quantity 
                   << setw(10) << category << endl;

    }


    cartFile.close();
    ordersFile.close();
    // Clear the contents of cart.txt
    ofstream clearCart("data/cart.txt", ios::out);
    if (!clearCart) {
        cout << "Error: Cannot clear 'cart.txt'. Check file permissions.\n";
        return;
    }
    clearCart.close();

    cout << "Cart processed successfully. Orders have been recorded, and the cart is now empty.\n";
}

// Function to display the cart
void display_cart() {
    ifstream cartFile("data/cart.txt", ios::in);
    if (!cartFile) {
        cerr << "Error: Could not open cart.txt" << endl;
        return;
    }

    cout << left << setw(10) << "ID" 
         << setw(15) << "Name" 
         << setw(10) << "Price" 
         << setw(10) << "Quantity" 
         << setw(10) << "Category" << endl;
    cout << "---------------------------------------------------------" << endl;
    cout<<  "---------------------------------------------------------"<<endl;
    int id;
    char name[20];
    int price;
    int quantity;
    char category[20];
    float totalPrice = 0;
    while (cartFile >> user_name >> id >> name >> price >> quantity >> category) {
        cout<< left <<setw(10) << user_name
         << left << setw(10) << id 
             << setw(15) << name 
             << setw(10) << price 
             << setw(10) << quantity 
             << setw(10) << category << endl;
        totalPrice += price * quantity;
    }

    cartFile.close();

    cout << "---------------------------------------------------------" << endl;
    cout << "Total Price: " << totalPrice << endl;

    // Ask user for the next step idhr se hum user ko kehr he hein keh agla step epr chle fucntion aik hi hai
    int choice;
    cout << "Enter your choice:\n1. Apply Discount\n2. Confirm Purchase\nChoice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            applyDiscount(totalPrice);
            display_cart(); // Redisplay the cart with updated price
            break;
        case 2:
            confirmpurchase(totalPrice);
            break;
        default:
            cout << "Invalid choice. Returning to main menu.\n";
    }
}
// idhr se hum apna check out confrm krne ki trf ja rhe hein keh aikd afa delh lo phrr ap ki slip ganertae ho jye gi
void checkout(){
    char choice;
    cout<<"if you want to go to check then proceed to yes Y\n ";
    cin>>choice;
    if(choice=='Y'){
        cout<<"review the cart\n";
        display_cart();
    }

}
// idhr hum  cart ke hawale se dekhin ge keh humien kiya krna hai add krni koyi cheze delete jo bhi ho
void add_cart() {
    while (true) {
        int choice;
        cout << "\nCart Options:\n";
        cout << "1. Add Items\n";
        cout << "2. Delete Items\n";
        cout << "3. Display Items in cart\n";
        cout << "4. Exit to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
           cout<< "\033[32m";
                additems();
                break;
            case 2:
            cout<< "\033[33m";
                deleteitems();
                break;
            case 3:
           cout<< "\033[34m";
                display_cart();
                break;
            
            case 4:
                cout << "Thanks for coming.\n";
                return; // Exit to main menu
        
            default:
            cout<< "\033[31m";
                cout << "Invalid choice. Please try again.\n";
        }
    }
}
// ye customer ka sara menu display kre ga keh kiya kiya fucntions kr skta hai customer ok
void customermenu() {
     cout<<"\033[33m";
    cout<<"notification are \n";
       viewnotification();
    while (true) {
        int choice;
        cout << "\n=====================================\n";
        cout << "         Customer Menu                 \n";
        cout << "=======================================\n";
        cout << "||1. Search Items                    ||\n";
        cout << "||2. Manage Cart                     ||\n";
        cout << "||3. Provide Feedback                ||\n";
        cout << "||4. Submit Support Request          ||\n";
        cout << "||5. Checkout                        ||\n";
        cout<<  "||6.  Wishlist feature               ||\n";
        cout << "||7. Exit                            ||\n";

     cout<<"+++++++++++++++++++++++++++++++++++++++++++++\n";
     cout<<"---------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
           cout<< "\033[34m";
                search_item();
                break;
            case 2:
                cout<< "\033[33m";
                add_cart();
                break;
            case 3:
                cout<< "\033[32m";
                feedback();
                break;
            case 4:
                cout<< "\033[31m";
                supportRequest();
                break;
            case 5:
                cout<< "\033[36m";
                checkout();
                break;
                case 6:
                wishlist();
                break;
            case 7:
                cout<< "\033[1m";
                cout << "Exiting Customer Menu. Goodbye!\n";
                return; // Exit the loop and terminate the program
            default:
            cout<<"\033[31m";
                cout << "Invalid choice. Please try again.\n";
        }
    }
}


// idhr hamara sars customer khtm ho ga 
           
