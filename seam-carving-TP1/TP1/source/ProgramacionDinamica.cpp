#include "ProgramacionDinamica.h"
#include <vector>
#include <tuple>

using namespace std;

/*
5 6
9.0 3.0 1.0 2.0 8.0 7.0
5.0 2.0 0.5 4.0 6.0 3.0
7.0 1.0 2.0 0.8 5.0 4.0
3.0 4.0 1.5 1.0 2.0 6.0
8.0 2.0 3.0 1.5 1.0 5.0

9.0 3.0 1.0
5.0 2.0 0.5
7.0 1.0 2.0

12.0 4.0 1.0
6.0 3.0 1.2
7.0 1.0 2.0
{1.0, }
-1  -1  -1
-1  -1  -1
7.0 1.0 2.0

{2,3,3}
{3,3,2}
*/
tuple<double, int> minimum(const vector<tuple<double, int>>& v){
    if(v.size() == 2){
        if(v[0][0] < v[1][0]){
            return v[0];
        }else{
            return v[1];
        }
    }else{ // tiene 3 elementos
        if(v[0][0] <= v[1][0]){
            if(v[0][0] <= v[2][0]){
                return v[0];
            }else{
                return v[2];
            }
        }else{
            if(v[1][0]<=v[2][0]){
                return v[1];
            }else{
                return v[2];
            }
        }
    }
}



double encontrarSeamPD_aux(const vector<vector<double>>& energia, int fila, int columna, vector<vector<double>>& M) {
    int n = energia.size();     // n es cantidad de filas
    int m = energia[0].size();  // m es cantidad de columnas
    
    // Caso Base: llegamos a la última fila
    if(fila == n-1){
        return M[fila][columna];
    }else if(M[fila][columna] != -1){
        return M[fila][columna];
    }else{
        // Caso recursivo: probar los (hasta 3) vecinos validos en la fila siguiente
        vector<tuple<double, int>> vecinos_adyacentes;
        for(int columna_adyacente = -1; columna_adyacente <= 1; columna_adyacente++){
            int siguiente_columna = columna + columna_adyacente;
            if(siguiente_columna >= 0 && siguiente_columna < m){
                vecinos_adyacentes.push_back((encontrarSeamPD_aux(energia, fila+1, siguiente_columna, M), siguiente_columna));
            }
        }
        M[fila][columna] = energia[fila][columna] + minimum(vecinos_adyacentes)[0];

        return M[fila][columna];
    }
}


void reconstruccion_res(const vector<vector<double>>& energia, vector<vector<double>>& M){
    int n = energia.size();     // n es cantidad de filas
    int m = energia[0].size();  // m es cantidad de columnas

    double minima_energia = M[0][0];
    int indice = 0;
    for(int j=1;j<m;j++){
        if(minima_energia > M[0][j]){
            minima_energia = M[0][j];
            indice = j;
        }
    }
    res.push_back(indice); // {3,3,2}

    vector<tuple<<double, int>> vecinos_adyacentes;
    int nuevo_indice = indice;
    for(int i=1;i<n;i++){
        for(int columna_adyacente = -1; columna_adyacente <= 1; columna_adyacente++){
            int siguiente_columna = columna + columna_adyacente;
            if(siguiente_columna >= 0 && siguiente_columna < m){
                vecinos_adyacentes.push_back((M[i][siguiente_columna], siguiente_columna));
            }
        }
        nuevo_indice = nuevo_indice + minimum(vecinos_adyacentes)[1] - 1;
        res.push_back(nuevo_indice);
    }
    return;
}

vector<int> encontrarSeamPD(const vector<vector<double>>& energia){
    int n = energia.size();
    int m = energia[0].size();

    vector<vector<double>> M;
    for(int i=0;i<n;i++){
        if(i != n-1){
            vector<double> fila;
            for(int j=0;j<m;j++){
            fila.push_back(-1);
            }
            M.push_back(fila);
        }else{
        M.insert(M.end(), energia.back());
        
    }}
    
    for (int c = 0; c < m; c++) {
        encontrarSeamPD_aux(energia, 0, c, M);
    }
    
    vector<int> res;
    reconstruccion_res(energia, res);
    return res;
}
