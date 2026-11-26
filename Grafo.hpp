#ifndef GRAFO_HPP
#define GRAFO_HPP

#include "Grafo.h"

Grafo::Grafo() {
    INF = 99999999;
}

int Grafo::ObtenerIndice(Territorio* territorio) const {
    for (size_t i = 0; i < vertices.size(); i++) {
        if (vertices[i] == territorio) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Grafo::ConstruirDesdeJuego(const list<Territorio*>& listaTerritorios, Jugador* jugador) {
    vertices.clear();
    for (Territorio* t : listaTerritorios) {
        vertices.push_back(t);
    }

    int n = static_cast<int>(vertices.size());
    matrizAdyacencia.assign(n, vector<int>(n, INF));

    for (int i = 0; i < n; i++) {
        matrizAdyacencia[i][i] = 0;
        const list<Territorio*>& vecinos = vertices[i]->ObtenerTerritoriosAdyacentes();

        for (Territorio* vecino : vecinos) {
            int j = ObtenerIndice(vecino);
            if (j != -1) {
                // Importante: Si el territorio vecino ya pertenece al jugador, cruzarlo cuesta 0 pero si pertenece a otro jugador, 
                //conquistarlo cuesta sus unidades actuales.
                if (vecino->ObtenerDueno() == jugador) {
                    matrizAdyacencia[i][j] = 0;
                } else {
                    matrizAdyacencia[i][j] = vecino->ObtenerUnidades();
                }
            }
        }
    }
}

bool Grafo::CalcularCostoConquista(Jugador* jugador, Territorio* destino, int& costoTotal, vector<Territorio*>& ruta) const {
    ruta.clear();
    costoTotal = INF;

    int n = static_cast<int>(vertices.size());
    int indiceDestino = ObtenerIndice(destino);
    if (n == 0 || indiceDestino == -1 || jugador == nullptr) {
        return false;
    }

    vector<int> dist(n, INF);
    vector<bool> visitado(n, false);
    vector<int> padre(n, -1);

    // Todos los territorios del jugador empiezan en costo 0
    for (int i = 0; i < n; i++) {
        if (vertices[i]->ObtenerDueno() == jugador) {
            dist[i] = 0;
        }
    }

    // Ciclo principal de Dijkstra
    for (int paso = 0; paso < n; paso++) {
        int u = -1;
        int menorDistancia = INF;

        for (int i = 0; i < n; i++) {
            if (!visitado[i] && dist[i] < menorDistancia) {
                menorDistancia = dist[i];
                u = i;
            }
        }

        if (u == -1) {
            break;
        }

        visitado[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visitado[v] && matrizAdyacencia[u][v] != INF) {
                int nuevoCosto = dist[u] + matrizAdyacencia[u][v];
                if (nuevoCosto < dist[v]) {
                    dist[v] = nuevoCosto;
                    padre[v] = u;
                }
            }
        }
    }

    if (dist[indiceDestino] == INF) {
        return false;
    }

    costoTotal = dist[indiceDestino];

    // Reconstruir el camino desde el destino hasta el territorio origen del jugador
    vector<Territorio*> caminoInvertido;
    int actual = indiceDestino;
    while (actual != -1) {
        caminoInvertido.push_back(vertices[actual]);
        actual = padre[actual];
    }

    for (int i = static_cast<int>(caminoInvertido.size()) - 1; i >= 0; i--) {
        ruta.push_back(caminoInvertido[i]);
    }
    return true;
}

#endif