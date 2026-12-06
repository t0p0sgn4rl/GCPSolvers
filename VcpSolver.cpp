#include "VcpSolver.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

ProblemSolution* VcpSolver::solve(const ProblemInstance* instance) {
//Controllo integrità puntatore
	if(instance == nullptr) {
		throw std::invalid_argument("Errore: puntatore all'istanza nullo.");
	}	

	int n = instance->getNumVertexes();

//Creazione oggetto soluzione
	VcpSolution* solution = new VcpSolution(instance->getName(), n);

	if(n == 0) {
		return solution;
	}

//Vettore booleano per tenere traccia dei colori proibiti per il vertice corrente
	std::vector<bool> isColorForbidden(n + 1, false);

	int maxColorUsed = 0;
//Scorrimento del grafo da 1 a n
	for(int u = 1; u <= n; ++u) {
//Inizializziamo l'elenco dei colori proibiti per il vertice corrente
		std::fill(isColorForbidden.begin(), isColorForbidden.end(), false);
//Ispezioniamo tutti i vicini del vertice corrente
		for(int v = 1; v <= n; ++v) {
			if(u != v && instance->areAdjacent(u, v)){
				int neighborColor = solution->getColor(v);
//Se il vicino ha già ricevuto un colore valido, rendere colore proibito
				if (neighborColor > 0 && neighborColor <= n) {
					isColorForbidden[neighborColor] = true;
				}	
			}
		}
//Ricerca del primo colore disponibile
		int assignedColor = 1;
		while (assignedColor <=n && isColorForbidden[assignedColor]) {
			assignedColor++;
		}
//Assegnamento del colore trovato
		solution->setColor(u, assignedColor);
//Aggiornamento del massimo dei colori assegnati
		if (assignedColor > maxColorUsed) {
			maxColorUsed = assignedColor;
		}
	}
//Impostazione del valore massimo di colori usati
	solution->setTotalColorsUsed(maxColorUsed);
//Restituzione della soluzione
	return solution;
}
