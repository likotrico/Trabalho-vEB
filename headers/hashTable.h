#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>

using namespace std;

class VEB;

class HashTable{
    
    private:
        int size = 1;
        int veb_size;
        int num_elements = 0;
        vector<VEB*> vector_elements; 
    
    public:
        HashTable(int u) : vector_elements(1, NULL){veb_size = u;}
        int get_size();                 //OK
        int get_num_elements();         //OK
        int get_veb_size();             //OK
        VEB* get_vector_elements(int);  //OK
        void insert(unsigned int, unsigned int, int);//OK
        
        bool search(int, int);          //OK
        void tableDoubling();           //OK
        void tableHalving();            //TESTAR
        int find_slot(unsigned int);    //TESTAR
        VEB* get_cluster(int);          //OK
        void insertVEB(VEB*);           //OK
        void removeVEB(VEB*);           //TESTAR

};

#endif