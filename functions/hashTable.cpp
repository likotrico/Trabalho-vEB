#include <iostream>
#include <vector>
#include "./LookupTables.cpp"
#include "../headers/vEB.h"
#include "../headers/hashTable.h"


using namespace std;

/*HashTable::HashTable(int u){
    veb_size = u;
}*/

int HashTable::get_size(){
    return size;
}

int HashTable::get_num_elements(){
    return num_elements;
}

/*int HashTable::get_vector_elements(int num){
    if(num <= size-1) return vector_elements[num];
    return -1;
}*/

/*void HashTable::tableDoubling(){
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
}*/

int HashTable::get_veb_size(){
    return veb_size;
}

void HashTable::insert(int x){
    int c, i, w;
    w = log10(veb_size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);
    int hash_num = lt.hash(c, size);

    if(vector_elements[hash_num] != NULL){
        if(vector_elements[hash_num]->get_c_value() == c){
            //FUNÇÃO CHAMAR INSERIR NO VEB do i;
        }
        else{
            int j = hash_num + 1;
            while(j != hash_num){
                if(vector_elements[j] == NULL){
                    VEB *new_veb = new VEB(sqrt(veb_size), c);
                    vector_elements[j] = new_veb;
                    //INSERIR o i em vector_elements[j];
                    break;
                }
                if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                    //INSERIR o i em vector_elements[j];
                    break;
                }
                j++;
                if(j >= size) j = 0;
            }
        }
    }
    else{
        VEB *new_veb = new VEB(sqrt(veb_size), c);
        vector_elements[hash_num] = new_veb;
        //inserir i no new_veb

    }

    num_elements++;

    /*if(num_elements >= 0.75*size){
        this->tableDoubling();
    }*/
    //verificar se passou dos 75% para table doubling
}

/*void HashTable::remove(int x){
    int hash_num = lt.hash(x, size);

    //if(vector_elements[hash_num] == x)
}*/