#include <iostream>
#include "./functions/hashTable.cpp"

using namespace std;

int main() {
    cout << "Hello World\n";
    
    HashTable h1;
    cout << h1.get_size() << "\n"; 
    cout << h1.get_vector_elements(0) << "\n";
    cout << h1.get_vector_elements(0) << "\n";
    h1.insert(10);
    cout << h1.get_vector_elements(0) << "\n";
    cout << h1.get_size() << "\n";
    return 0;
}

