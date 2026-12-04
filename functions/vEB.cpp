#include <cmath>
#include "./hashTable.cpp"
#include "./Element.cpp"

using namespace std;

class VEB{
    private:
        long long int size = pow(2,32);
        int min = -1; //MUDAR PARA ESTRUTURA QUE POSSUI CONTADOR
        int max = -1; //MUDAR PARA ESTRUTURA QUE POSSUI CONTADOR
        VEB* summary = NULL;
        HashTable* clusters = NULL;

    public:
        VEB(int);    
        int get_size();
        int get_min();
        int get_max();
        VEB* get_summary();
        HashTable* get_clusters();
};

VEB::VEB(int u){
    size = u;
}

int VEB::get_size(){
    return size;
}

int VEB::get_min(){
    return min;
}

int VEB::get_max(){
    return max;
}

VEB* VEB::get_summary(){
    return summary;
}

HashTable* VEB::get_clusters(){
    return clusters;
}