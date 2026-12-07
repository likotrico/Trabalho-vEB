#ifndef VEB_H
#define VEB_H

#include "./hashTable.h"
#include "./Element.h"

class VEB{
    private:
        long long int size = pow(2,32);
        long long int c_value = 0;
        Element* min = NULL;
        Element* max = NULL; 
        VEB* summary = NULL;
        HashTable* clusters = NULL;

    public:
        VEB();
        VEB(int, int);    
        long long int get_size();
        long long int get_c_value();
        Element* get_min();
        Element* get_max();
        VEB* get_summary();
        HashTable* get_clusters();

        void insert(int);
};

#endif