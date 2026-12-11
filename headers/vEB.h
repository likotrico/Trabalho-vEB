#ifndef VEB_H
#define VEB_H

#include <cmath>
#include <vector>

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
        VEB(long long int, unsigned int);       
        long long int get_size();               
        unsigned int get_c_value();             
        Element* get_min();                     
        Element* get_max();                     
        VEB* get_summary();                     
        HashTable* get_clusters();              
        void set_clusters(HashTable*);

        void insert(unsigned int, int);         
        bool search(unsigned int);              

        Element* sucessor(unsigned int);        
        void print();                           
        void callPredecessor(unsigned int);     
        Element* predecessor(unsigned int);     

        void remove(unsigned int, int);     

};

#endif