#include <cmath>
#include "../headers/vEB.h"
#include "./hashTable.cpp"
#include "./Element.cpp"

using namespace std;

VEB::VEB(){}

VEB::VEB(int u, int c){
    size = u;
    c_value = c;
}

long long int VEB::get_size(){
    return size;
}

unsigned int VEB::get_c_value(){
    return c_value;
}

Element* VEB::get_min(){
    return min;
}

Element* VEB::get_max(){
    return max;
}

VEB* VEB::get_summary(){
    return summary;
}

HashTable* VEB::get_clusters(){
    return clusters;
}

//PRECISAMOS QUE O COUNT DO MAX SEJA ATUALIZADO APÓS INSERÇÕES?
void VEB::insert(unsigned int x, int count){
    Element* element_x = new Element(x, count);
    if(min == NULL){
        min = element_x;
        max = min;
    }
    //COLOCAR CONDIÇÃO DE CENÁRIO É IGUAL A 2
    else if(size == 2){
        unsigned int min_value = min->get_value();
        unsigned int max_value = max->get_value();
        unsigned int x_value = element_x->get_value();
        if(min_value == max_value){
            if(x_value == min_value){
                min->increment();
                max = min;
            }
            else if(x_value < min_value)    min = element_x;
            else                            max = element_x;
        }
        else if(x_value == min_value)   min->increment();
        else                            max->increment();
    }
    else if(x == min->get_value()) min->increment();
    //QUANDO O ELEMENTO FOR IGUAL SÓ INCREMENTA
    else{
        if(x < min->get_value()){
            Element* aux = min;
            min = element_x;
            element_x = aux;
        }
        
        if(x > max->get_value()) max = element_x;
        else if(x == max->get_value()) max->increment();

        unsigned int i, c, w;
        w = log10(size)/log10(2);
        c = element_x->get_value() >> w/2;
        //SE O SUMÁRIO NÃO EXISTE CRIAMOS ELE
        if(summary == NULL){
            VEB *new_summary = new VEB(sqrt(size), 0);
            summary = new_summary;
        }

        //BUSCAR ELEMENTO C NO SUMÁRIO
        if(!(summary->search(c))){
            //INCLUIR O ELEMENTO C NO SUMÁRIO
            summary->insert(c, 1);
            //CRIAR O VEB CLUSTER C
            VEB* new_veb = new VEB(sqrt(size),c);
            if(clusters == NULL){
                HashTable *new_hash = new HashTable(size);
                clusters = new_hash;
            }
            clusters->insertVEB(new_veb);
            
        }
        
        i = element_x->get_value() & ((1 << w/2)-1);
        clusters->insert(c, i, element_x->get_count());

        //EM CASO DE BUG COMENTE ESSAS DUAS LINHAS
        delete element_x;
        element_x = NULL;
            
    }

}

bool VEB::search(int x){
    //verificar se min e max não são nulos
    if(min == NULL) return false;
    else{
        if(x == min->get_value() || x == max->get_value()) return true;
        else if(size == 2) return false;
        else{
            //verificar se a van endeboas existe
            int i, c, w;
            w = log10(size)/log10(2);
            c = x >> w/2;
            i = x & ((1 << w/2)-1);

            if(summary == NULL) return false;
            else{
                if(summary->search(c)){
                    return clusters->search(c,i);
                }
                else return false;
            }
        }
    }
    
}