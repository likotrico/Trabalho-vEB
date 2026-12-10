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

VEB* HashTable::get_vector_elements(int num){
    if(num <= size-1) return vector_elements[num];
    return NULL;
}

//ADAPTAR ESTÁ FUNÇÃO PARA PEGAR O C DOS VEB PARA INSERIR NO TABLEDOUBLING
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

bool HashTable::search(int c, int i){
    //int w = log10(veb_size)/log10(2);
    int hash_num = lt.hash(c, size);

    if(vector_elements[hash_num] != NULL){
        if(vector_elements[hash_num]->get_c_value() == c){
            return vector_elements[hash_num]->search(i);
        }
        /*else{
            int j = hash_num + 1;
            if(j >= size) j = 0;
            while(j != hash_num){
                if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                    return vector_elements[j]->search(i);
                }
                j++;
                if(j >= size) j = 0;
            }
        }*/
    }
    //else{
        int j = hash_num + 1;
        if(j >= size) j = 0;
        while(j != hash_num){
            if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                return vector_elements[j]->search(i);
            }
            j++;
            if(j >= size) j = 0;
        }
    //}
    //não é possível esse caso, mas pra não bugar colocar aqui
    return false;
    
}

VEB* HashTable::get_cluster(int c){
    int hash_num = lt.hash(c, size);
    if(vector_elements[hash_num] != NULL){
        if(vector_elements[hash_num]->get_c_value() == c){
            return vector_elements[hash_num];
        }
        /*else{
            int j = hash_num + 1;
            if(j >= size) j = 0;
            while(j != hash_num){
                if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                    return vector_elements[j];
                }
                j++;
                if(j >= size) j = 0;
            }
        }*/
    }
    //else{
        int j = hash_num + 1;
        if(j >= size) j = 0;
        while(j != hash_num){
            if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                return vector_elements[j];
            }
            j++;
            if(j >= size) j = 0;
        }
    //}
    //não é possível esse caso, mas pra não bugar colocar aqui
    return NULL;
}

void HashTable::insert(unsigned int c, unsigned int i, int count){
    /*cout << "inserindo na hash\n";
    cout << "veb_size: " << log10(veb_size)/log10(2) << "\n";
    cout << "c: " << c << " i: " << i << "\n";*/
    int hash_num = lt.hash(c, size);

    if(vector_elements[hash_num] != NULL){
        if(vector_elements[hash_num]->get_c_value() == c){
            //FUNÇÃO CHAMAR INSERIR NO VEB do i;
            vector_elements[hash_num]->insert(i, count);
        }
        else{
            int j = hash_num + 1;
            if(j >= size) j = 0;
            while(j != hash_num){
                if(vector_elements[j] == NULL){
                    VEB *new_veb = new VEB(sqrt(veb_size), c);
                    vector_elements[j] = new_veb;
                    //INSERIR o i em vector_elements[j];
                    vector_elements[j]->insert(i, count);
                    //cout << "como caiu aqui1?\n";
                    break;
                }
                if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                    //INSERIR o i em vector_elements[j];
                    vector_elements[j]->insert(i, count);
                    break;
                }
                j++;
                if(j >= size) j = 0;
            }
        }
    }
    //NÃO OCORRE ESTE CENÁRIO POR CONTA QUE VERIFICAMOS NO SUMÁRIO ANTERIORMENTE SE EXISTE
    else{
        get_cluster(c)->insert(i, count);
        /*VEB *new_veb = new VEB(sqrt(veb_size), c);
        vector_elements[hash_num] = new_veb;
        vector_elements[hash_num]->insert(i, count);*/
        //cout << "como caiu aqui2?\n";
    }

}


void HashTable::insertVEB(VEB* veb){

    //SERIA BOM VERIFICAR SE veb != NULL só pq sim
    unsigned int c = veb->get_c_value();
    int hash_num = lt.hash(c, size);
    
    if(vector_elements[hash_num] != NULL){
        
        int j = hash_num + 1;
        if(j >= size) j = 0;
        while(j != hash_num){ //SEMPRE VAI ENCONTRAR UM ESPAÇO VAZIO POR CONTA DO TABLE DOUBLING
            if(vector_elements[j] == NULL){
                //INSERIR VEB em vector_elements[j];
                vector_elements[j] = veb;
                break;
            }
            j++;
            if(j >= size) j = 0;
        }
    }
    else{
        //INSERIR VEB EM vector_elements[hash_num]
        vector_elements[hash_num] = veb;
    }

    num_elements++;

    //verificar se passou dos 75% para table doubling
    if(num_elements >= 0.75*size){
        tableDoubling();
    }
    
}


void HashTable::removeVEB(VEB* veb){
    //cout << "removendo um VEB\n";
    if(veb != NULL){
        long long int c = veb->get_c_value();
        int hash_num = lt.hash(c, size);

        if(vector_elements[hash_num] != NULL){
            if(vector_elements[hash_num]->get_c_value() == c){
                delete vector_elements[hash_num];
                vector_elements[hash_num] = NULL;
                num_elements--;
            }
            else{
                int j = hash_num + 1;
                if(j >= size) j = 0;
                while(j != hash_num){
                    if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                        delete vector_elements[j];
                        vector_elements[j] = NULL;
                        num_elements--;
                        break;
                    }
                    j++;
                    if(j >= size) j = 0;
                }
            }
        }
        else{
            int j = hash_num + 1;
            if(j >= size) j = 0;
            while(j != hash_num){
                if(vector_elements[j] != NULL && vector_elements[j]->get_c_value() == c){
                    //REMOVE VEB
                    delete vector_elements[j];
                    vector_elements[j] = NULL;
                    num_elements--;
                    break;
                }
                j++;
                if(j >= size) j = 0;
            }
        }
        //VERIFICAR SE O LIMITE ESTÁ ABAIXO DE 25% PARA DIMINUIR
        if(num_elements <= 0.25*size){
            //cout << "entrou no having\n";
            tableHalving();
        }
        //cout << "removerVEB concluido\n";
    }
}