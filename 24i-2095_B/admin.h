#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include <ctime>
#include <fstream>

void string_cpy(char str1[],const char str2[]);
void add_user(const char *filepath, int id, const char *name, const char *password);
void add_function();
void remove_user(const char* filepath, int del_id);
void remove_fucntion();
void edit_promos();
void admin_menu();
bool areStringsEqual(const char* str1, const char* str2);
void bulking();
void inventorymanagement();

void admin_edit_by_id();
void admin_edit_by_price();
void admin_edit_by_quantity();
void admin_delete_items();
void addnotification();
 void export_bulk();
 void additionofitems();
 void checksalesreport();


#endif