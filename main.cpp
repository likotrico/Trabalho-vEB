#include <iostream>
#include "./functions/vEB.cpp"

using namespace std;

int main() {
    cout << "Hello World\n";
    
    HashTable t(10);
    cout << t.get_veb_size() << "\n";
    t.insert(10);
    cout << t.get_num_elements() << "\n";
    
    return 0;
}

