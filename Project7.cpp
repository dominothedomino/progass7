/*
 * Name: Lonoehu Wacasey
 * EID: lw29925
 * PA7
 * Santacruz, Fall 2023
 */

#include "Customer.h"
#include "CustomerDB.h"
#include "UTString.h"
#include <iostream>
#include <stdio.h>

void readString(UTString &);
void readNum(int &);

CustomerDB database;

int num_books = 0;
int num_dice = 0;
int num_figures = 0;
int num_towers = 0;

/* clear the inventory and reset the customer database to empty */
void reset(void) {
  database.clear();
  num_books = 0;
  num_dice = 0;
  num_figures = 0;
  num_towers = 0;
}

/*
 * selectInventItem is a convenience function that allows you
 * to obtain a pointer to the inventory record using the item type name
 * word must be "Books", "Dice", "Figures" or "Towers"
 * for example the expression *selectInventItem("Books") returns the
 * current global variable for the number of books in the inventory
 */
int *selectInventItem(UTString word) {
  if (word == "Books") {
    return &num_books;
  } else if (word == "Dice") {
    return &num_dice;
  } else if (word == "Figures") {
    return &num_figures;
  } else if (word == "Towers") {
    return &num_towers;
  }

  /* NOT REACHED */
  return 0;
}

/*
 * this overload of selectInventItem is similar to selectInventItem above,
 * however this overload takes a Customer as a second argument and selects the
 * data member of that Customer that matches "word". The function returns a
 * pointer to one of the three data members from the specified customer.
 */
int *selectInventItem(UTString word, Customer &cust) {
  if (word == "Books") {
    return &cust.books;
  } else if (word == "Dice") {
    return &cust.dice;
  } else if (word == "Figures") {
    return &cust.figures;
  } else if (word == "Towers") {
    return &cust.towers;
  }

  /* NOT REACHED */
  return 0;
}

/*
 * findMax searches through the CustomerDB "database" and returns the Customer
 * who has purchased the most items of the specified type.
 * type must be one of "Books", "Dice", "Figures" or "Towers".
 *
 * Note: if two or more Customers are tied for having purchased the most of that
 * item type then findMax returns the first Customer in the CustomerDB who has
 * purchased that maximal quantity.
 *
 * Note: in the special case (invalid case) where there are zero Customers in
 * the CustomerDB, fundMax returns a null pointer (0)
 */
Customer *findMax(UTString type) {
  Customer *result = 0;
  int max = 0;
  for (int k = 0; k < database.size(); k += 1) {
    Customer &cust = database[k];
    int *p = selectInventItem(type, cust);
    if (*p > max) {
      max = *p;
      result = &cust;
    }
  }

  return result;
}

//Purchase name type num
void processPurchase() {
  UTString nextcmd;
  UTString nextname;
  int nextnum; int* custType = NULL;
  int* invType = NULL;
  readString(nextname);
  readString(nextcmd);
  readNum(nextnum);

  //if purchasing 0, don't add to database and don't say anything
  if(nextnum == 0){
    return;
  }
  //if we have enough minus from inventory and add to customer inventory
  if(*(selectInventItem(nextcmd)) >= nextnum){
    custType = selectInventItem(nextcmd, database[nextname]);
    invType = selectInventItem(nextcmd);
    *custType = *custType + nextnum;
    *invType = *invType - nextnum;
  }
  //if we don't have enough, say so, also do not add customer to inventory
  else{
    std::cout << "Sorry " << nextname.c_str() << ", we only have " << *(selectInventItem(nextcmd)) << " " << nextcmd.c_str() << std::endl;

  }
}

void processReturn() {
  UTString nextname, nextcmd; int nextnum; int *custType, *invType;
  custType = invType = NULL;
  readString(nextname); readString(nextcmd); readNum(nextnum);
  //if returning 0, literally just return, no point in doing anything
  if(nextnum <= 0) return;
  //if customer has enough, minus from customer inventory and add to inventory
  if(database.isMember(nextname) == false){
    std::cout << "Sorry " << nextname.c_str() << ", we do not have you in our database" << std::endl;
    return;
  }
  if(*(selectInventItem(nextcmd, database[nextname])) >= nextnum){
    custType = selectInventItem(nextcmd, database[nextname]);
    invType = selectInventItem(nextcmd);
    *invType = *invType + nextnum;
    *custType = *custType - nextnum;
  }
  //if not, say customer doesn't have enough
  else{
    std::cout << database[nextname].name.c_str() << ", you do not have " << nextnum << " " << nextcmd.c_str() << std::endl;
  }
}

void processSummarize() {
  //just print out everything
  UTString book("Books"); UTString figure("Figures"); UTString dice("Dice"); UTString tower("Towers");
  //first remaining stuff in inventory
  std::cout << "There are " << num_books << " Books " << num_dice << " Dice " << num_figures << " Figures and " << num_towers << " Towers in inventory" << std::endl;
  std::cout << "we have had a total of " << database.size() << " different customers" << std::endl;

  if(findMax(book) == NULL){
    std::cout << "no one has purchased any Books" << std::endl;
  } else{
    std::cout << findMax(book)->name.c_str() << " has purchased the most Books (" << *(selectInventItem(book, *(findMax(book)))) << ")" << std::endl;
  }

    if(findMax(dice) == NULL){
    std::cout << "no one has purchased any Dice" << std::endl;
  } else{
    std::cout << findMax(dice)->name.c_str() << " has purchased the most Dice (" << *(selectInventItem(dice, *(findMax(dice)))) << ")" << std::endl;
  }

    if(findMax(figure) == NULL){
    std::cout << "no one has purchased any Figures" << std::endl;
  } else{
    std::cout << findMax(figure)->name.c_str() << " has purchased the most Figures (" << *(selectInventItem(figure, *(findMax(figure)))) << ")" << std::endl;
  }

    if(findMax(tower) == NULL){
    std::cout << "no one has purchased any Towers" << std::endl;
  } else{
    std::cout << findMax(tower)->name.c_str() << " has purchased the most Towers (" << *(selectInventItem(tower, *(findMax(tower)))) << ")" << std::endl;
  }
}

void processInventory() {
 //add whatever to inventory
 UTString nextcmd; int nextnum; int* invAmount = NULL;
 readString(nextcmd);
 readNum(nextnum);

  if(nextnum <= 0){
    return;
  }

  invAmount = selectInventItem(nextcmd);
  *invAmount = *invAmount + nextnum;
}
