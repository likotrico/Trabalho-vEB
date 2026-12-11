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
        int get_size();                 
        int get_num_elements();         
        int get_veb_size();             
        VEB* get_vector_elements(int);  
        void insert(unsigned int, unsigned int, int);
        
        bool search(int, int);          
        void tableDoubling();           
        void tableHalving();            
        int find_slot(unsigned int);    
        VEB* get_cluster(int);          
        void insertVEB(VEB*);           
        void removeVEB(VEB*);           

};

#endif