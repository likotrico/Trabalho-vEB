#include <iostream>
#include <vector>
#include "./LookupTables.cpp"

using namespace std;

class HashTable{
    
    private:
        int size = 1;
        int num_elements = 0;
        std::vector<int> vector_elements; //MUDAR PAR UM VETOR DE VAN EMDEBOAS
    
    public:
        //construtorclusters
        HashTable() : vector_elements(1, -1){}

        int get_size();                 //OK
        int get_num_elements();         //OK
        int get_vector_elements(int);   //NÃO TESTADO
        void insert(int);               //OK
        void tableDoubling();           //OK
        void remove(int);
  
};

int HashTable::get_size(){
    return size;
}

int HashTable::get_num_elements(){
    return num_elements;
}

int HashTable::get_vector_elements(int num){
    if(num <= size-1) return vector_elements[num];
    return -1;
}

void HashTable::tableDoubling(){
    std::vector<int> newVector(2*size, -1);
    int hash_num, j;
    for(int i = 0; i < size; i++){
        if(vector_elements[i] != -1){
            hash_num = lt.hash(vector_elements[i], 2*size);
            if(newVector[hash_num] == -1) newVector[hash_num] = vector_elements[i];
            else{
                j = hash_num + 1;
                if(j >= 2*size) j = 0;
                while(j != hash_num){
                    if(newVector[j] == -1){
                        newVector[j] = vector_elements[i];
                        break;
                    }
                    j++;
                    if(j >= 2*size) j = 0;
                }
            }
        }
    }
    size = size*2;
    vector_elements = std::move(newVector);
}

void HashTable::insert(int x){
    int hash_num = lt.hash(x, size);

    if(vector_elements[hash_num] == -1){
        vector_elements[hash_num] = x;
        num_elements++;
    }
    else{
        int i = hash_num + 1;
        if(i >= size) i = 0;
        while(i != hash_num){
            if(vector_elements[i] == -1){
                vector_elements[i] = x;
                num_elements++;
                break;
            }
            i++;
            if(i >= size) i = 0;
        }
    }

    if(num_elements >= 0.75*size){
        this->tableDoubling();
    }
    //verificar se passou dos 75% para table doubling
}

void HashTable::remove(int x){
    int hash_num = lt.hash(x, size);

    //if(vector_elements[hash_num] == x)
}