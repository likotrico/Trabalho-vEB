#include <cmath>
#include <stdexcept>
#include <vector>
#include <iostream>
#include "../headers/vEB.h"
#include "./hashTable.cpp"
#include "./Element.cpp"

using namespace std;

VEB::VEB(){}

VEB::VEB(long long int u, unsigned int c){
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

void VEB::set_clusters(HashTable* table){
    clusters = table;
}

//FUNÇÃO QUE INSERE O ELEMENTO DE VALOR X E CONTADOR COUNT NO VAN ENDE BOAS
void VEB::insert(unsigned int x, int count){
    Element* element_x = new Element(x, count);
    if(min == NULL){
        min = new Element(element_x->get_value(), element_x->get_count());
        max = new Element(min->get_value(), min->get_count()); 

        delete element_x;
        element_x = NULL;
    }
    //COLOCAR CONDIÇÃO DE CENÁRIO É IGUAL A 2
    else if(size == 2){
        unsigned int min_value = min->get_value();
        unsigned int max_value = max->get_value();
        unsigned int x_value = element_x->get_value();
        if(min_value == max_value){
            if(x_value == min_value){
                min->increment();
                max->set_value(min_value);
                max->set_count(min->get_count());
            }
            else if(x_value < min_value){
                min->set_value(element_x->get_value());
                min->set_count(element_x->get_count());
            }else{
                max->set_value(element_x->get_value());
                max->set_count(element_x->get_count());   
            }
        }
        else if(x_value == min_value)   min->increment();
        else                            max->increment();

        delete element_x;
        element_x = NULL;
    }

    //QUANDO O ELEMENTO FOR IGUAL SÓ INCREMENTA
    else if(x == min->get_value()){
        min->increment();

        delete element_x;
        element_x = NULL;
    } 
    
    else{
        if(x < min->get_value()){
            Element* aux = new Element(min->get_value(),min->get_count());

            min->set_value(element_x->get_value());
            min->set_count(element_x->get_count());

            element_x->set_value(aux->get_value());
            element_x->set_count(aux->get_count());

            //EM CASO DE BUG COMENTE ESSAS DUAS LINHAS
            delete aux;
            aux = NULL;
        }
        if(x > max->get_value()){
            max->set_value(element_x->get_value());
            max->set_count(element_x->get_count());
        }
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

        delete element_x;
        element_x = NULL;
    }
}

//FUNÇÃO QUE PROCURA O ELEMENTO DE VALOR X NO VAN ENDE BOAS
bool VEB::search(unsigned int x){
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

//FUNÇÃO QUE PROCURA O SUCESSOR DE X NO VAN ENDE BOAS
Element* VEB::sucessor(unsigned int x){
    unsigned int c, i, w;
    w = log10(size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);

    if(min == NULL) return NULL;
    unsigned int min_value = get_min()->get_value();
    Element* return_element = NULL;
    if(size == 2){
        if(x == 0 && max->get_value() == 1){
            return_element = new Element(0, 0);
            return_element->set_value(1);
            return_element->set_count(max->get_count());
            return return_element;
        } else return NULL;
    }

    if(x < min_value){
        return_element = new Element(0, 0);
        return_element->set_value(min_value);
        return_element->set_count(get_min()->get_count());
        return return_element;
        
    }
    if(summary != NULL){
        VEB* cluster = clusters->get_cluster(c);
        if(cluster != NULL){
            if(i < cluster->get_max()->get_value()){
                Element* aux = cluster->sucessor(i);
                if(aux == NULL) return NULL;

                return_element = new Element(0, 0);
                return_element->set_value((c << w/2) | aux->get_value());                
                return_element->set_count(aux->get_count());
                delete aux;
                aux = NULL;
                return return_element;
            }
        }
        Element *aux = summary->sucessor(c);
        if(aux == NULL){
            delete aux;
            aux = NULL;
            return NULL;
        }
            
        unsigned int c_linha = aux->get_value();
        cluster = clusters->get_cluster(c_linha);

        if(cluster != NULL){
            return_element = new Element(0, 0);
            return_element->set_value((c_linha << w/2) | cluster->get_min()->get_value());
            return_element->set_count(cluster->get_min()->get_count());

            delete aux;
            aux = NULL;

            return return_element;
        }

        delete aux;
        aux = NULL;

    }
    return return_element;
}

//FUNÇÃO QUE IMPRIME OS ELEMENTOS PRESENTES NO VAN ENDE BOAS
void VEB::print(){
    Element *a = new Element(get_min()->get_value(),get_min()->get_count());
    Element *aux, *second_aux;
    aux = a;
    int i;
    while(aux != NULL){
        for(i = 0; i < aux->get_count(); i++){
            cout << aux->get_value();
            if(i < aux->get_count()-1)cout << ", ";
        }
        second_aux = sucessor(aux->get_value());
        
        delete aux;
        aux = second_aux;
        if(aux != NULL){
            cout << ", ";
        }
    }
    cout << "\n";
    delete second_aux;
    second_aux = NULL;
}

//FUNÇÃO QUE IMPRIME O PREDECESSOR DE UM ELEMENTO DE VALOR X NO VAN ENDE BOAS
void VEB::callPredecessor(unsigned int x){
    Element *e = predecessor(x);

    if(e != NULL) cout << e->get_value() << "\n";
    else cout << "-inf\n";
    delete e;
    e = NULL;
}

//FUNÇÃO QUE PROCURA O PREDECESSOR DE X NO VAN ENDE BOAS
Element* VEB::predecessor(unsigned int x){
    Element *return_element;

    //CASO 1
    if(size == 2){
        if(x == 1 && min != NULL && min->get_value() == 0){
            return_element = new Element(0,0);
            return return_element;
        }
        return NULL;
    }

    //CASO 2
    if(max != NULL && x > max->get_value()){
        return_element = new Element(0,0);  
        return_element->set_value(max->get_value());
        return_element->set_count(max->get_count());
        return return_element;
    }

    unsigned int c, i, w;
    w = log10(size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);

    //CASO 3
    if(summary != NULL){
            
        VEB *C = clusters->get_cluster(c);
        if(C != NULL){

            if(C->get_min() != NULL && i > C->get_min()->get_value()){
                Element *p = C->predecessor(i);
    
                if(p != NULL){
                    return_element = new Element(0,0);
                    return_element->set_value((c << w/2) | p->get_value()); 

                    delete p;
                    p = NULL;

                    return return_element;
                }
                else return NULL;
            }
        }
    }

    //CASO 4
    if(summary != NULL){
        Element *hp = summary->predecessor(c);
        if(hp != NULL){
            VEB *C = clusters->get_cluster(hp->get_value());

            return_element = new Element(0,0);
            return_element->set_value((hp->get_value() << w/2) | C->get_max()->get_value());
            
            delete hp;
            hp = NULL;

            return return_element;
        }
    }

    //CASO 5
    if(min != NULL && x > min->get_value()){
        return_element = new Element(0,0);
        return_element->set_value(min->get_value());
        return return_element;
    }

    return NULL;

}

//FUNÇÃO QUE REMOVE UMA QUANTIDADE NUM_TO_REMOVE DO ELEMENTO DE VALOR X NO VAN ENDE BOAS
void VEB::remove(unsigned int x, int num_to_remove){
    if(size == pow(2, 32) && !(search(x))) return;

    //CASO 1: um elemento na estrutura
    if(min != NULL && min->get_value() == max->get_value()){
        min->decrement(num_to_remove);
        max->decrement(num_to_remove);
        if(min->get_count() == 0){
            delete min;
            delete max;
            min = NULL;
            max = NULL;
        }
        return;
    }

    //CASO 2: tamanho 2 e dois elementos na estrutura
    if(size == 2){
        if(x == 0){
            min->decrement(num_to_remove);
            if(min->get_count() == 0){
                min->set_value(1);
                min->set_count(max->get_count());
            }
        }else{
            max->decrement(num_to_remove);
            if(max->get_count() == 0){
                max->set_value(min->get_value());
                max->set_count(min->get_count());
            }
        }
        return;
    }

    //CASO 3: removendo minimo: promovendo novo minimo
    if(x == min->get_value()){
        min->decrement(num_to_remove);
        if(min->get_count() == 0){
            Element *new_min = sucessor(x);
            num_to_remove = new_min->get_count();
            x = new_min->get_value(); 
            min->set_value(new_min->get_value());
            min->set_count(new_min->get_count());

            delete new_min;
            new_min = NULL;
        }else return;
    }

    //CASO 4(caso 3.1): removendo x do seu cluester
    unsigned int c, i, w;
    w = log10(size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);

    VEB *cluester = clusters->get_cluster(c);

    if(cluester != NULL){
    cluester->remove(i, num_to_remove);

        //CASO 5: Se o cluester ficar vazio, tira o resumo
        if(cluester->get_min() == NULL){
            summary->remove(c, 1);
            if(x == max->get_value()){
                Element* num = summary->get_max();
                if(num == NULL){
                    max->set_value(min->get_value());
                    max->set_count(min->get_count());
                    
                    delete summary->get_clusters();
                    summary->set_clusters(NULL);

                    delete summary;
                    summary = NULL;
                }else{
                    VEB *C = clusters->get_cluster(num->get_value());
                    max->set_value((num->get_value() << w/2) | C->get_max()->get_value());
                    max->set_count(C->get_max()->get_count());
                }
            }
            clusters->removeVEB(cluester);
        }
        //CASO 6: Cluster não ficou vazio, mas talvex x
        else if(x == max->get_value()){ 
            VEB *C = clusters->get_cluster(c);
            max->set_value((c << w/2) | C->get_max()->get_value());
            max->set_count(C->get_max()->get_count());
        }
    }

    return ;
}