#ifndef MAIN_H
#define MAIN_H
#include <iostream>
#include <cstring>
#include <iomanip>
#include <fstream>

void search_item();
void search_productid();
void search_price();
void search_range();
void search_category();
bool items_added();
void add_cart();
void availability();
void additems();
void deleteitems();
void displayitems();
void display_cart();
void feedback();
void wishlist();
void deleteitemwishlist();
void supportRequest();
void customermenu();
int  validatepromoCode(const char* enteredCode);
void confirmpurchase(float totalPrice);
void viewnotification();
bool compare_promostrings(char[],char[]);
#endif