
#ifndef JUEGO_H
#define JUEGO_H

#include "Jugador.h"
#include "Territorio.h"
#include "Continente.h"
#include <string>
#include <vector>
#include <list>
using namespace std;

struct DatosTerritorio { //Esta estructura nos va a servir para identificar el nombre y continente cuando lo leamos del archivo de texto
    string codigo;
    string nombre;
    string continente;
};

struct Fronteras
{
    string terrritorio1;
    string territorio2;
};


class Juego {

    private:
        void InicializarDesdeTexto(const string& archivo, const string& texto,
                                   bool validarUnidadesIniciales);
        
        vector<Jugador*> jugadores; //Indica los jugadores en una partida
        list<Territorio*> territorios; //Indica los territorios en una partida
        list<Continente> continentes; //Indica los continentes y sus territorios
        Jugador* jugadorActual; // Indica que jugador tiene el turno actual
        bool juegoInicializado; //Esta variable la vamos a usar para saber si el juego ya fue iniciado
        bool juegoTerminado; //Variable ideal para diferenciar de cuando se inicializo

    public:
        Juego(); //Constructor por defecto
        ~Juego(); //Libera jugadores y territorios creados con new
        void InicializarJuego(const string& archivo);
        void guardar(string nombre_archivo);
        void inicializar(string archivo_inicio);
        void guardar_comprimido(string nombre_archivo);
        string GenerarTextoPartida() const;
        void GuardarPartida(const string& nombreArchivo);
        void GuardarComprimido(const string& nombreArchivo);
        void AtacarTerritorio(const string& jugador, const string& territorio);
        void EliminarJugadorDeJuego(Jugador* jugadorAEliminar);
        void FortificarTerritorio(const string& jugador, const string& territorio);
        void CambiarTurno(const string& jugador);
        void EstadoJuego();

        bool VerificarGanador();

        Jugador* BuscarJugador(const string& nombre);
        Territorio* BuscarTerritorio(const string& nombre);
        Continente* BuscarContinente(const string& nombre);
        
        void ConfigurarFronteras();
        void ReclamarUnidades(const string& nombreJugador);

        bool DecodificarArchivoComprimido(const string& archivo, string& texto) const;
        void CostoConquista(const string& nombreJugador, const string& nombreTerritorio);
        void ConquistaMasBarata(const string& nombreJugador);

};

#endif
