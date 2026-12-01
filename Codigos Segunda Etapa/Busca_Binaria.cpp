#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Evento {
    int dist;
    string tipo;
    int valor; // Usado apenas para "Fuel consumption"
};

// Função de simulação (predicado monotônico para a busca binária)
bool consegueChegar(double capacidade, const vector<Evento>& eventos) {
    double tanque = capacidade;
    int distAnterior = 0;
    double consumoPorKm = 0.0;
    int vazamentos = 0;

    for (const auto& ev : eventos) {
        int deltaDist = ev.dist - distAnterior;
        // Desconta o combustível gasto pelo motor e pelos vazamentos no trecho
        tanque -= deltaDist * (consumoPorKm + vazamentos);

        if (tanque < -1e-9) return false; // Ficou sem combustível antes do evento

        if (ev.tipo == "Fuel") {
            consumoPorKm = ev.valor / 100.0; // n litros por 100 km
        } else if (ev.tipo == "Leak") {
            vazamentos++; // Cada vazamento perde 1 litro/km
        } else if (ev.tipo == "Gas") {
            tanque = capacidade; // Enche o tanque até o limite
        } else if (ev.tipo == "Mechanic") {
            vazamentos = 0; // Conserta todos os vazamentos
        } else if (ev.tipo == "Goal") {
            break; // Chegou ao destino
        }

        distAnterior = ev.dist;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d, n;
    string palavra1, palavra2;

    while (cin >> d >> palavra1) {
        vector<Evento> eventos;

        if (palavra1 == "Fuel") {
            cin >> palavra2 >> n; // Lê "consumption" e o valor n
            if (d == 0 && n == 0) break; // Condição de parada: "0 Fuel consumption 0"
            eventos.push_back({d, "Fuel", n});
        }

        // Lê os demais eventos do caso de teste até encontrar "Goal"
        while (cin >> d >> palavra1) {
            if (palavra1 == "Fuel") {
                cin >> palavra2 >> n;
                eventos.push_back({d, "Fuel", n});
            } else if (palavra1 == "Gas") {
                cin >> palavra2; // Lê "station"
                eventos.push_back({d, "Gas", 0});
            } else if (palavra1 == "Leak" || palavra1 == "Mechanic") {
                eventos.push_back({d, palavra1, 0});
            } else if (palavra1 == "Goal") {
                eventos.push_back({d, "Goal", 0});
                break;
            }
        }

        // Busca Binária na Resposta (ponto flutuante com 100 iterações fixas)
        double lo = 0.0, hi = 10000.0;
        for (int i = 0; i < 100; i++) {
            double mid = lo + (hi - lo) / 2.0;
            if (consegueChegar(mid, eventos)) {
                hi = mid; // Capacidade suficiente; tenta um tanque menor
            } else {
                lo = mid; // Faltou combustível; precisa de um tanque maior
            }
        }

        cout << fixed << setprecision(3) << hi << "\n"; // Saída com 3 casas decimais
    }

    return 0;
}
