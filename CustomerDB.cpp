/*
 * Name: Lonoehu Wacasey
 * EID: lw29925
 * PA7
 * Santacruz, Fall 2023
 */
#include <iostream>
#include <cassert>
#include "UTString.h"
#include "CustomerDB.h"

using namespace std;

const int default_capacity = 1;

Customer::Customer(UTString name) { // done, please do not edit
    this->books = 0;
    this->dice = 0;
    this->figures = 0;
    this->towers = 0;
    this->name = name;
}

CustomerDB::CustomerDB(void) { // done, please do not edit
    this->capacity = default_capacity;
    this->data = new Customer[this->capacity];
    this->length = 0;
}

int CustomerDB::size(void) { // done, please do not edit
    return this->length;
}

CustomerDB::~CustomerDB(void) { // done, please do not edit
    delete[] this->data;
}



void CustomerDB::clear(void) { // done, please do not edit
    delete[] this->data;
    this->capacity = default_capacity;
    this->data = new Customer[this->capacity];
    this->length = 0;
}

Customer& CustomerDB::operator[](int k) { // done, please do not edit
    assert(k >= 0 && k < this->length);
    return this->data[k];
}

Customer& CustomerDB::operator[](UTString name) { // not done, your effort goes here
    //todo
    for(int i = 0; i < length; i++){
        if(name == data[i].name){
            return data[i];
        }
    }

    //if we need to create new customer
    if(length >= capacity){
        //if we cannot fit customer
        capacity *=2;
        Customer* temp = new Customer[capacity];
        for(int i = 0; i <length; i++){
            temp[i] = data[i];
        }
        delete[] data;
        data = temp;


    }
    data[length] = Customer(name);
    length++;
    return data[length-1];
}

bool CustomerDB::isMember(UTString name) { 
	for(int i = 0; i < length; i++){
        if(name == data[i].name){
            return true;
        }
    }

    return false;
}
