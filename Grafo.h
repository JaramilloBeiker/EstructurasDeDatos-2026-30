#ifndef GRAFO_H
#define GRAFO_H

#include "Territorio.h"
#include "Jugador.h"
#include <vector>
#include <list>

using namespace std;

class Grafo {
private:
    int INF;
    vector<Territorio*> vertices;
    vector<vector<int>> matrizAdyacencia;

    int ObtenerIndice(Territorio* territorio) const;

public:
    Grafo();

    // Construye el grafo y calcula los pesos segun el jugador que este en ese momento
    void ConstruirDesdeJuego(const list<Territorio*>& listaTerritorios, Jugador* jugador);

    // Calcula el costo minimo y la ruta para conquistar un territorio
    bool CalcularCostoConquista(Jugador* jugador, Territorio* destino,int& costoTotal, vector<Territorio*>& ruta) const;
};

#endif