#include <iostream>
#include <vector>
#include "./LookupTables.cpp"
#include "../headers/vEB.h"
#include "../headers/hashTable.h"

using namespace std;

int HashTable::get_size(){
    return size;
}

int HashTable::get_num_elements(){
    return num_elements;
}

VEB* HashTable::get_vector_elements(int num){
    if(num <= size-1) return vector_elements[num];
    return NULL;
}

//FUNÇÃO QUE FAZ O TABLEDOUBLING
void HashTable::tableDoubling(){
    std::vector<VEB*> newVector(2*size, NULL);
    int hash_num, j;
    for(int i = 0; i < size; i++){
        if(vector_elements[i] != NULL){
            hash_num = lt.hash(vector_elements[i]->get_c_value(), 2*size);
            if(newVector[hash_num] == NULL){ newVector[hash_num] = vector_elements[i];}
            else{
                j = hash_num + 1;
                if(j >= 2*size) j = 0;
                while(j != hash_num){
                    if(newVector[j] == NULL){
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

//FUNÇÃO QUE FAZ O TABLEHALING
void HashTable::tableHalving(){
    std::vector<VEB*> newVector(size/2, NULL);
    int hash_num, j;
    for(int i = 0; i < size; i++){
        if(vector_elements[i] != NULL){
            hash_num = lt.hash(vector_elements[i]->get_c_value(), size/2);
            if(newVector[hash_num] == NULL) newVector[hash_num] = vector_elements[i];
            else{
                j = hash_num + 1;
                if(j >= size/2) j = 0;
                while(j != hash_num){
                    if(newVector[j] == NULL){
                        newVector[j] = vector_elements[i];
                        break;
                    }
                    j++;
                    if(j >= size/2) j = 0;
                }
            }
        }
    }
    size = size/2;
    vector_elements = std::move(newVector);
}

int HashTable::get_veb_size(){
    return veb_size;
}

//FUNÇÃO QUE PROCURA O VALOR I NO CLUSTER C
bool HashTable::search(int c, int i){
    int pos = find_slot(c);
    if(pos == -1) return false;
    return vector_elements[pos]->search(i);
}

//FUNÇÃO QUE TRATA A LINEARIDADE DA HASHTABLE
int HashTable::find_slot(unsigned int c){
    int j = lt.hash(c, size);
    for(int i = 0; i < size; i++){
        if(vector_elements[j] == NULL) return -1;
        if(vector_elements[j]->get_c_value() == c) return j;
        j++;
        if(j >= size) j = 0;
    }
    return -1;
}

//FUNÇÃO RETORNA O VAN ENDE BOAS QUE POSSUI C
VEB* HashTable::get_cluster(int c){
    int i = find_slot(c);
    if(i == -1) return NULL;
    return vector_elements[i];
}

//FUNÇÃO QUE INSERE O VALOR I COM CONTADOR COUNT NO VAN ENDE BOAS QUE VALOR C
void HashTable::insert(unsigned int c, unsigned int i, int count){
    get_cluster(c)->insert(i, count);
}

//FUNÇÃO INSERE UM VAN ENDE BOAS NA HASHTABLE
void HashTable::insertVEB(VEB* veb){
    unsigned int c = veb->get_c_value();
    int hash_num = lt.hash(c, size);
    
    if(vector_elements[hash_num] != NULL){
        
        int j = hash_num + 1;
        if(j >= size) j = 0;
        while(j != hash_num){
            if(vector_elements[j] == NULL){
                vector_elements[j] = veb;
                break;
            }
            j++;
            if(j >= size) j = 0;
        }
    }
    else{
        vector_elements[hash_num] = veb;
    }

    num_elements++;

    if(num_elements >= 0.75*size){
        tableDoubling();
    }
    
}

//FUNÇÃO QUE REMOVE O VAN ENDE BOAS DA HASHTABLE
void HashTable::removeVEB(VEB* veb){
    if(veb == NULL) return;

    int i = find_slot(veb->get_c_value());
    if(i == -1) return;

    delete vector_elements[i]->get_clusters();
    vector_elements[i]->set_clusters(NULL);
    delete vector_elements[i];
    vector_elements[i] = NULL;
    num_elements--;

    int j, k;
    bool sinal;
    j = i;
    while(true){
        j++;
        if(j >= size) j = 0;
        if(vector_elements[j] == NULL) break;
        k = lt.hash(vector_elements[j]->get_c_value(), size);
        if(i <= j) sinal = (i < k && k <= j);
        else sinal = (i < k || k <= j);

        if(!sinal){
            vector_elements[i] = vector_elements[j];
            vector_elements[j] = NULL;
            i = j;
        }
    }

    if(num_elements <= 0.25*size){
        tableHalving();
    }
}