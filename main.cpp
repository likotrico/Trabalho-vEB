#include <iostream>
#include "./functions/vEB.cpp"

using namespace std;

int main() {
    cout << "Hello World\n";
    
    VEB v1;
    v1.insert(0, 1);
    v1.insert(0, 1);
    v1.insert(0, 1);
    v1.insert(1, 1);
    v1.insert(1, 1);
    //raiz
    cout << v1.get_min()->get_count() << "\n";

    if(v1.get_clusters()->get_vector_elements(0) == NULL) cout << "puts\n";
    cout << v1.get_clusters()->get_vector_elements(1)->get_min()->get_count() << "\n";

    return 0;
}


//v1.insert(1, 1);
    //cout << v1.get_min()->get_count() << "\n";
    //if(v1.search(1)) cout << "existe\n";
    //else cout << "pedo\n";
//cout << v1.get_clusters()->get_size() << "\n";
    //if(v1.get_clusters()->get_vector_elements(0) == NULL) cout << "puts\n";
    //cout << v1.get_clusters()->get_vector_elements(1)->get_min()->get_value() << "\n";