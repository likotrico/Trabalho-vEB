#include <iostream>
#include "./functions/vEB.cpp"


using namespace std;

int main() {
    cout << "Hello World\n";
    
    VEB v1;
    v1.insert(0, 1);
    //cout << v1.get_min()->get_value() << "\n";
    //cout << v1.get_max()->get_value() << "\n";
    v1.insert(7, 1);
    v1.insert(7, 1);
    v1.insert(1527, 1);
    v1.insert(1, 1);
    v1.insert(2, 1);
    v1.insert(3, 1);
    v1.insert(4, 1);
    v1.insert(6516, 1);
    v1.insert(5, 1);
    v1.insert(1654, 1);
    v1.insert(6, 1);
    v1.insert(7, 1);
    v1.insert(7, 1);
    v1.insert(8, 1);
    v1.insert(16, 1);
    v1.insert(16, 1);
    //cout << v1.get_min()->get_value() << "\n";
    //cout << v1.get_max()->get_value() << "\n";

    //if(v1.get_clusters()->get_vector_elements(0) == NULL) cout << "puts\n";
    //cout << v1.get_clusters()->get_vector_elements(1)->get_min()->get_count() << "\n";

    //cout << v1.sucessor(2)->get_value() << "\n";

    /*int num = 8;
    if(v1.sucessor(num) != NULL) cout << v1.sucessor(num)->get_value()<< "\n";
    else cout << "inf\n";*/

    //cout << v1.get_max()->get_value() << "\n";
    
    v1.print();

    //v1.callPredecessor(0);
    //if(v1.search(1527)) cout << "aaaaaaaaaaaaaaaaaaaaaaaaaaaahhhhhhhhh\n";
    
    v1.remove(1527, 1);
    v1.remove(16, 1);
    v1.remove(7, 1);
    v1.remove(0, 1);
    v1.remove(3, 1);
    

    /*if(v1.search(1527)) cout << "aaaaaaaaaaaaaaaaaaaaaaaaaaaahhhhhhhhh\n";
    else cout << "nnnnnnnnnnnnnnnnnnnnnnnnnnnnn\n";*/
    

    /*Element *a = v1.sucessor(7);
    if(a != NULL) cout << a->get_value() << "\n";
    else cout <<":????????\n";*/

    
    v1.print();

    return 0;
}