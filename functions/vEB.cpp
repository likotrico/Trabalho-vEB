#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include <iostream> //REMOVER DPS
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

//PRECISAMOS QUE O COUNT DO MAX SEJA ATUALIZADO APÓS INSERÇÕES?
void VEB::insert(unsigned int x, int count){
    //cout << "inserindo na VEB: " << x << "\n";
    Element* element_x = new Element(x, count);
    if(min == NULL){
        min = new Element(element_x->get_value(), element_x->get_count());
        max = new Element(min->get_value(), min->get_count()); 
    }
    //COLOCAR CONDIÇÃO DE CENÁRIO É IGUAL A 2
    else if(size == 2){
        //cout << "chegou no 2\n";
        unsigned int min_value = min->get_value();
        unsigned int max_value = max->get_value();
        unsigned int x_value = element_x->get_value();
        if(min_value == max_value){
            if(x_value == min_value){
                min->increment();
                max->set_value(min_value);
                max->set_count(min->get_count());
                //max = min;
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
    }

    //QUANDO O ELEMENTO FOR IGUAL SÓ INCREMENTA
    else if(x == min->get_value()) min->increment(); 
    
    else{
        if(x < min->get_value()){
            //cout << "entrou aqui\n";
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

        //EM CASO DE BUG COMENTE ESSAS DUAS LINHAS
        delete element_x;
        element_x = NULL;
    }
}

bool VEB::search(unsigned int x){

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

/*uint64_t comporBits(unsigned int c, unsigned int i, unsigned int k) {
    
    if (k == 32) {
        return (static_cast<uint64_t>(c) << 32) | i;
    }
    uint64_t mask = (1ULL << k) - 1;

    return (static_cast<uint64_t>(c) << k) | (i & mask);


}*/

Element* VEB::sucessor(unsigned int x){
    unsigned int c, i, w;
    //cout << "x: " << x << "\n";
    w = log10(size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);

    if(min == NULL) return NULL;
    unsigned int min_value = get_min()->get_value();
    Element* return_element = NULL;
    //cout << "size: " << size << "\n";
    if(size == 2){
        //cout << "caso size = 2\n";
        if(x == 0 && max->get_value() == 1){
            return_element = new Element(0, 0);
            return_element->set_value(1);
            //cout << "entrou aaaah\n";
            return_element->set_count(max->get_count());
            return return_element;
        } else return NULL;
    }

    if(x < min_value){
        //cout << "caso x < min_value\n";
        return_element = new Element(0, 0);
        return_element->set_value(min_value);
        return_element->set_count(get_min()->get_count());
        return return_element;
        
    }
    if(summary != NULL){
        //cout << "chegou aqui\n";
        //cout << "c: " << c << "\n";
        if(summary->search(c)){
            //cout << "ok\n";
            VEB* cluster = clusters->get_cluster(c);
            if(i < cluster->get_max()->get_value()){
                //cout << "i < max\n";
                Element* aux = cluster->sucessor(i);
                if(aux == NULL) return NULL;

                return_element = new Element(0, 0);
                //x = c << w/2 | i;
                
                //return_element->set_value(comporBits(c, aux->get_value(), w/2)); //TOMAR CUIDADO PARA TER CTZ DE W/2
                return_element->set_value((c << w/2) | aux->get_value());                
                return_element->set_count(aux->get_count());
                delete aux;
                aux = NULL;
                return return_element;
            }
            /*if(summary->sucessor(c) == NULL){;     return NULL;}
            
            unsigned int c_linha = summary->sucessor(c)->get_value();
            
            if(summary->search(c_linha)){
                cout << "c'\n";
                cluster = clusters->get_cluster(c_linha);
                return_element = new Element(0, 0);
                //return_element->set_value(comporBits(c_linha, cluster->get_min()->get_value(), w/2));
                return_element->set_value((c_linha << w/2) | cluster->get_min()->get_value());
                return_element->set_count(cluster->get_min()->get_count());
                return return_element;
            }*/
        }
        if(summary->sucessor(c) == NULL){return NULL;}
            
        unsigned int c_linha = summary->sucessor(c)->get_value();
            
        if(summary->search(c_linha)){
            //cout << "c'\n";
            VEB* cluster = clusters->get_cluster(c);
            cluster = clusters->get_cluster(c_linha);
            return_element = new Element(0, 0);
            //return_element->set_value(comporBits(c_linha, cluster->get_min()->get_value(), w/2));
            return_element->set_value((c_linha << w/2) | cluster->get_min()->get_value());
            return_element->set_count(cluster->get_min()->get_count());
            return return_element;
        }
    }
    return return_element;
}

void VEB::print(){
    Element *a = new Element(get_min()->get_value(),get_min()->get_count());
    Element *aux, *second_aux;
    aux = a;
    int i;
    while(aux != NULL){
        //cout << "ok\n";
        for(i = 0; i < aux->get_count(); i++){
            cout << aux->get_value();
            if(i < aux->get_count()-1)cout << ", ";
        }
        //cout << "achando sucessor do " << aux->get_value();
        second_aux = sucessor(aux->get_value());
        
        /*if(second_aux != NULL) cout << "= " << second_aux->get_value() << "\n";
        else cout << "= " << "NULL" << "\n";*/
        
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

void VEB::callPredecessor(unsigned int x){
    Element *e = predecessor(x);

    if(e != NULL) cout << e->get_value() << "\n";
    else cout << "-inf\n";
    delete e;
    e = NULL;
}

Element* VEB::predecessor(unsigned int x){
    Element *return_element;

    //CASO 1
    if(size == 2){
        //cout << "caso 1\n";
        if(x == 1 && min != NULL && min->get_value() == 0){
            return_element = new Element(0,0);
            //element_x->set_count(min->get_count()); ISSO É DE FATO NECESSÁRIO? NÃO PRECISAMOS DO CONTADOR DE UM PREDECESSOR
            return return_element;
        }
        return NULL;
    }

    //cout << "chegou aqui 1\n";

    //CASO 2
    if(max != NULL && x > max->get_value()){
        //cout << "caso 2\n";
        return_element = new Element(0,0);  
        return_element->set_value(max->get_value());
        return_element->set_count(max->get_count()); //PRECISAMOS DESSA LINHA?
        return return_element;
    }

    //cout << "chegou aqui 2\n";

    unsigned int c, i, w;
    w = log10(size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);

    //cout << "c: " << c << " i: " << i << " w: " << w << "\n";

    //CASO 3
    if(summary != NULL){
        if(summary->search(c)){
            
            VEB *C = clusters->get_cluster(c);
    
            if(C->get_min() != NULL && i > C->get_min()->get_value()){
                //cout << "caso 3\n";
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

    //cout << "chegou aqui 3\n";

    //CASO 4
    if(summary != NULL){
        //cout << "caso 4\n";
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

    //cout << "chegou aqui 4\n";

    //CASO 5
    if(min != NULL && x > min->get_value()){
        //cout << "caso 5\n";
        return_element = new Element(0,0);
        return_element->set_value(min->get_value());
        return return_element;
    }
    
    //cout << "chegou aqui 5\n";

    return NULL;

}

/*void VEB::remove(unsigned int x, int num_to_remove){
    return;
}*/

void VEB::remove(unsigned int x, int num_to_remove){
    //cout << "entrou aqui x: " << x << " count: " << num_to_remove << "\n";
    if(!(search(x))) return;

    //CASO 1: um elemento na estrutura
    if(min != NULL && min->get_value() == max->get_value()){
        //cout << "min: " << min->get_value() << "\n";
        //cout << "caso 1\n";
        min->decrement(num_to_remove);
        max->decrement(num_to_remove);
        if(min->get_count() == 0){
            min = NULL;
            max = NULL;
        }
        return;
    }

    //cout << "passou 1 - ";

    //CASO 2: tamanho 2 e dois elementos na estrutura
    if(size == 2){
        //cout << "caso 2\n";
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

    // << "passou 2 - ";

    //CASO 3: removendo minimo: promovendo novo minimo
    if(x == min->get_value()){
        //cout << "caso 3\n";
        min->decrement(num_to_remove);
        if(min->get_count() == 0){
            Element *new_min = sucessor(x);
            num_to_remove = new_min->get_count();
            x = new_min->get_value(); 
            min->set_value(new_min->get_value());
            min->set_count(new_min->get_count());
        }
    }

    //cout << "passou 3 - ";

    //CASO 4(caso 3.1): removendo x do seu cluester
    unsigned int c, i, w;
    w = log10(size)/log10(2);
    c = x >> w/2;
    i = x & ((1 << w/2)-1);
    
    //cout << "passou 4 - ";

    if(summary->search(c)){
        VEB *cluester = clusters->get_cluster(c);
        cluester->remove(i, num_to_remove);

        //CASO 5: Se o cluester ficar vazio, tira o resumo
        if(cluester->get_min() == NULL){
            //cout << "caso 5\n";
            summary->remove(c, 1);
            //cout << "após remover: " << c << " do sumario com " << min->get_value() <<  " min do VEB" <<"\n";
            if(x == max->get_value()){
                //cout << "entrou aqui gemini\n";
                Element* num = summary->get_max();
                if(num == NULL){
                    max->set_value(min->get_value());
                    max->set_count(min->get_count());
                    
                    delete summary;
                    summary = NULL;
                }else{
                    VEB *C = clusters->get_cluster(num->get_value());
                    max->set_value((num->get_value() << w/2) | C->get_max()->get_value());
                    max->set_count(C->get_max()->get_count());
                }
            }
            /*if(cluester == NULL) cout << "mds do ceu\n";
            cout << "removendo cluester de c: " << cluester->get_c_value() << " da hashtable\n";*/
            clusters->removeVEB(cluester);
        }
        //CASO 6: Cluster não ficou vazio, mas talvex x
        else if(x == max->get_value()){ 
            //cout << "caso 6\n";
            VEB *C = clusters->get_cluster(c);
            max->set_value((c << w/2) | C->get_max()->get_value());
            max->set_count(C->get_max()->get_count());
        }
    }

    //cout << "passou 5 e 6\n";

    return ;
}