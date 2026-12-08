#ifndef VEB_H
#define VEB_H

#include <cmath>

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
        VEB();
        VEB(int, int);    
        long long int get_size();
        unsigned int get_c_value();
        Element* get_min();
        Element* get_max();
        VEB* get_summary();        //PRECISA?
        HashTable* get_clusters(); //PRECISA?

        void insert(unsigned int, int);     //TESTAR
        bool search(int);                   //OK
};

#endif