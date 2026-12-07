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

long long int VEB::get_c_value(){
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

//TEM QUE PASSAR O CONTADOR, POIS NO CASO ONDE O VALOR MIN, COM CONTADOR MAIOR QUE 1, É SUBSTITUIDO O CONTADOR DEVE SER ENVIADO JUNTO PARA O CLUSTER CORRETO
void VEB::insert(int x){
    Element* element_x = new Element(x, 1);
    if(min == NULL){
        min = element_x;
        max = min;
    }
    else{
        if(x < min->get_value()){
            Element* aux = min;
            min = element_x;
            element_x = aux;
        }
        if(x > max->get_value()) max = element_x;
        
        int i, c, w;
        w = log10(size)/log10(2);
        c = x >> w/2;
        //BUSCAR ELEMENTO C NO SUMÁRIO
        //CASO EXISTE SEGUIR O PSEUDOCÓDIGO

        //CASO NÃO EXISTA ELEMENTO C NO SUMÁRIO
        //INCLUIR O ELEMENTO C NO SUMÁRIO
        //CRIAR O VEB CLUSTER C
        //SEGUIR O PSEUDOCÓDIGO
        
        //Element *element_c = new Element(c, 1);
        

        i = x & ((1 << w/2)-1);
        
    }
}