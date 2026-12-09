#include <iostream>
#include "./functions/vEB.cpp"

using namespace std;

int main() {
    cout << "Hello World\n";
    
    VEB v1;
    v1.insert(0, 1);
    v1.insert(0, 1);
    v1.insert(0, 1);
    v1.insert(8, 1);
    v1.insert(4, 1);
    v1.insert(4, 1);
    v1.insert(16, 1);
    v1.insert(2, 1);
    v1.insert(16, 1);  
    
    //raiz
    //cout << v1.get_min()->get_count() << "\n";

    //if(v1.get_clusters()->get_vector_elements(0) == NULL) cout << "puts\n";
    //cout << v1.get_clusters()->get_vector_elements(1)->get_min()->get_count() << "\n";

    //cout << v1.sucessor(2)->get_value() << "\n";

    /*int num = 16;
    if(v1.sucessor(num) != NULL) cout << v1.sucessor(num)->get_value()<< "\n";
    else cout << "inf\n";*/

    //cout << v1.get_max()->get_value() << "\n";

    //if(v1.search(16)) cout << "OK\n";
    //else cout << "EDA É PAIA\n";
    
    v1.print();

    return 0;
}