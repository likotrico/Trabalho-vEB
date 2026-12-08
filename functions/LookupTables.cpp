#include <cstdlib>

class LookupTables{

    private:
        int tables[4][256];

    public:
        LookupTables(){
            for(int i = 0; i < 4; i++){
                for(int j = 0; j < 256; j++){
                    tables[i][j] = rand();
                }
            }
        }
        int hash(unsigned int, int);
        int get_value(int, int);

};

int LookupTables::hash(unsigned int x, int m){
    //cout << "ok hash\n";
    int h = 0;
    int caractere;
    for(int i = 0; i < 4; i++){
        caractere = (x >> (8*i)) & (255);
        h ^= tables[i][caractere];
    }
    return h%m;
}

int LookupTables::get_value(int i, int j){
    return tables[i][j];
}

LookupTables lt;