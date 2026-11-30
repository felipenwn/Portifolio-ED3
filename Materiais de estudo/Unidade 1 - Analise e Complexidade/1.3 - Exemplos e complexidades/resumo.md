# Exemplos de algoritmos e suas complexidades

Acesso por índice: O(1). Uma passagem: O(n). Dois laços aninhados sobre n elementos: frequentemente O(n²). Reduzir o intervalo pela metade: O(log n). Dividir e combinar n itens em cada nível: O(n log n). Laços sequenciais somam custos; aninhados geralmente multiplicam.

## Exemplo C++ — busca binária

~~~cpp
#include <iostream>
#include <vector>
using namespace std;
int busca(const vector<int>& v, int x) { // vetor ordenado, O(log n)
    int l=0, r=(int)v.size()-1;
    while(l<=r) {
        int m=l+(r-l)/2;
        if(v[m]==x) return m;
        if(v[m]<x) l=m+1; else r=m-1;
    }
    return -1;
}
int main(){ vector<int> v{2,5,8,12,16,23}; cout<<busca(v,16)<<endl; }
~~~
