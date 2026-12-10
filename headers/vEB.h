#ifndef VEB_H
#define VEB_H

#include <cmath>
#include <vector>
#include <cstdint>

#include "./hashTable.h"
#include "./Element.h"

class VEB{
    private:
        long long int size = pow(2,32);
        unsigned int c_value = 0;
        Element* min = NULL;
        Element* max = NULL; 
        VEB* summary = NULL;
        HashTable* clusters = NULL;

    public:
        VEB();                                  //OK
        VEB(long long int, unsigned int);                          //OK
        long long int get_size();               //OK
        unsigned int get_c_value();             //OK
        Element* get_min();                     //OK 
        Element* get_max();                     //OK
        VEB* get_summary();                     //PRECISA?
        HashTable* get_clusters();              //PRECISA?

        void insert(unsigned int, int);         //OK
        bool search(unsigned int);                       //OK

        Element* sucessor(unsigned int);        //OK
        void print();                           //OK
        void callPredecessor(unsigned int);     //OK
        Element* predecessor(unsigned int);     //OK

        void remove(unsigned int); 
        void remove(unsigned int, int);              //TESTAR

};

#endif