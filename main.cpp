#include <iostream>
#include "./functions/vEB.cpp"

using namespace std;

int main() {
    cout << "Hello World\n";
    
    VEB v1;
    v1.insert(10, 1);
    cout << v1.get_min()->get_value() << "\n";
    v1.insert(11, 1);
    cout << v1.get_clusters()->get_size() << "\n";
    if(v1.get_clusters()->get_vector_elements(0) == NULL) cout << "puts\n";
    cout << v1.get_clusters()->get_vector_elements(1)->get_min()->get_value() << "\n";
    v1.insert(12, 1);
    if(v1.search(11)) cout << "existe\n";
    else cout << "pedo\n";


    return 0;
}

