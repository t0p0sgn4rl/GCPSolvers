#include "ProblemInstance.h"
#include "VcpInstance.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

ProblemInstance* CreateProblemInstance(int problem, const std::string &filename) {
//Apertura del file
    std::ifstream file(filename);
    if(!file.is_open()) {
        throw std::runtime_error("Errore: Impossibile aprire il file specificato");
    }
//Lettura della parola VERTEXES e del numero di vertici
    std::string tag;
    int numVertexes = 0;

    if(!(file >> tag >> numVertexes) || tag != "VERTEXES") {
        throw std::runtime_error("Errore: formato file non valido. Attesa intestazione \"VERTEXES\".");
    }

//Fabbricazione dell'oggetto corretto
    ProblemInstance* instance = nullptr;

//Selezione del problema e assegnazione della classe derivata corretta.
    switch(problem) {
        case 1:
            instance = new VcpInstance(filename, numVertexes);
            break;
        default:
            throw std::runtime_error("Errore: identificatore del problema non valido.");
    }
//Lettura delle adiacenze
    if(!(file >> tag) || tag != "ADJACENCIES") {
        delete instance;
        throw std::runtime_error("Errore atteso blocco \"ADJACENCIES\".");
    }
    
//Popolamento del grafo
    for(int i = 1; i<= numVertexes; ++i) {
        for(int j = i + 1; j <= numVertexes; ++j) {
            int hasEdge = 0;
            if(!(file >> hasEdge)) {
                delete instance;
                throw std::runtime_error("Errore nella lettura della matrice delle adiacenze.");
            }
            if(hasEdge == 1){
                instance->addEdge(i, j);
            }
        }
    }
    file.close();
    return instance;
}
