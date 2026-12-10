#include <iostream>
#include <iomanip>
#include "./functions/vEB.cpp"


using namespace std;

int main() {
    cout << "Hello World\n";
    
    VEB v1;
    /*v1.insert(0, 1);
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

    v1.print();
    
    v1.remove(1527, 1);
    v1.remove(16, 1);
    v1.remove(7, 1);
    v1.remove(0, 1);
    v1.remove(3, 1);

    v1.print();*/

    //----------------------------------------------------------------

    v1.insert(1, 1);
    v1.insert(3000000000, 1);
    v1.insert(4000000000, 1);
    

    v1.remove(3000000000, 1);
    
    cout << "v1.sucessor(1)\n";
    std::cout << std::fixed << std::setprecision(10) << v1.sucessor(1)->get_value() << std::endl;
    cout << v1.search(3000000000) << "\n";

    /*v1.insert(2246730807,1);
    v1.insert(4211192114, 1);
    v1.insert(3646490855, 1);
    v1.insert(4185611020, 1);
    v1.insert(60, 1);
    v1.insert(31, 1);
    v1.remove(4211192114, 1);
    v1.remove(60, 1);
    v1.insert(1399539584, 1);
    v1.insert(1772717410, 1);
    v1.insert(62, 1);
    

    cout << "search(2246730807)\n";
    cout << v1.search(2246730807) << "\n";*/



    return 0;
}