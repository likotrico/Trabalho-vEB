#include <cstdlib>

//CLASSE QUE CRIA AS LOOKUPTABLES PARA CALCULAR A HASH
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
};

//FUNÇÃO QUE CALCULA A HASH DA ENTRADA 
int LookupTables::hash(unsigned int x, int m){
    int h = 0;
    int caractere;
    for(int i = 0; i < 4; i++){
        caractere = (x >> (8*i)) & (255);
        h ^= tables[i][caractere];
    }
    return h%m;
}

LookupTables lt; //CRIANDO A LOOKUPTABLE PARA AS HASHTABLES DOS VAN ENDE BOAS