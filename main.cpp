#include <iostream>
#include <iomanip>
#include "./functions/vEB.cpp"

using namespace std;

int main(void) {
    
    VEB v1;
    string func;
    unsigned int val;

    while(cin >> func){
        if(func == "INC"){
            cin >> val;
            v1.insert(val, 1);
        }else if(func == "REM") {
            cin >> val;
            v1.remove(val, 1);
        }else if(func == "SUC"){
            cin >> val;

            cout << func << " " << val << "\n";
            Element *e = v1.sucessor(val);
            if(e != NULL) cout << e->get_value() << "\n";
            else cout << "inf\n";

            delete e;
            e = NULL;
        }else if(func == "PRE"){
            cin >> val;
            cout << func << " " << val << "\n";
            v1.callPredecessor(val);
        }else if(func == "IMP"){
            cout << func << "\n";
            if(v1.get_min() != NULL) v1.print();
            else cout << "\n";
        }
    }

    if(v1.get_clusters() != NULL){
        delete v1.get_clusters();
        v1.set_clusters(NULL);
    }

    return 0;
}