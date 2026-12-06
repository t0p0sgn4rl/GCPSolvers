#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include "ProblemInstance.h"
#include "ProblemSolution.h"
#include "ProblemSolver.h"
#include "VcpSolver.h"
#include "CreateProblemInstance.h"

//funzione per stampare il menu
void printMenu() {
	std::cout << "\n========================================================\n";
	std::cout << "			GRAPH COLORING SOLVER - MENU		\n";
	std::cout << "\n========================================================\n";
	std::cout << "1. Seleziona il problema\n";
	std::cout << "2. Carica istanza da file\n";
	std::cout << "3. Risolvi istanza corrente\n";
	std::cout << "4. Visualizza soluzione a video\n";
	std::cout << "5. Esporta soluzione su file\n";
	std::cout << "0. Esci\n";
	std::cout << "----------------------------------------------------------\n";
	std::cout << "Scelta: ";
}

int main() {
	int currentProblemType = 1; //Default: 1 = Vertex Coloring Problem (VCP)
	ProblemInstance* currentInstance = nullptr;
	ProblemSolver* 	 currentSolver	 = new VcpSolver();
	ProblemSolution* currentSolution = nullptr;

	int choice = -1;
//Stampa del menu e inserimento scelta
	while (choice != 0) {
		printMenu();
		if(!(std::cin >> choice)) {
			std::cout << "\n";
			std::cin.clear();
			std::string dummy;
			std::cin >> dummy;
			continue;
		}
	

		switch (choice) {

			case 1: {
//Scelta del problema
				std::cout << "\nSeleziona il problema\n";
				std::cout << "1. Vertex Coloring Problem (VCP)\n";
				//std::cout << "2. Robust Graph Coloring Problem (RGCP)\n";
				std::cout << "Scelta: ";
				int probChoice;
				std::cin >>probChoice;
				
				if (probChoice == 1) {
//Impostazione del problema
					currentProblemType = 1;
					delete currentSolver;
					currentSolver = new VcpSolver();

//Reset della vecchia istanza e soluzione
					delete currentInstance;
					currentInstance = nullptr;
					delete currentSolution;
					currentSolution = nullptr;
					std::cout << "Problema impostato su: Vertex Coloring Problem. \n";
				} else {
					std::cout << "Scelta non valida o problema non ancora supportato.\n";
				}
				break;
			}

			case 2: {
//Caricamento istanza di problema da file
				std::cout << "Inserisci il nome/percorso del file .col.\n";
				std::string filename;
				std::cin >> filename;
				
				try {
//Reset della vecchia istanza e soluzione
					delete currentInstance;
					currentInstance = nullptr;
					delete currentSolution;
					currentSolution = nullptr;

					currentInstance = CreateProblemInstance(currentProblemType, filename);
					std::cout << "Istanza '" << currentInstance->getName()
					<< "' caricata con successo ("
					<< currentInstance->getNumVertexes()
					<< " vertici).\n";
				} catch (const std::exception& e) {
					std::cout << "ERRORE: " << e.what() << "\n";
				}
				break;
			}

			case 3: {
//Soluzione dell'istanza corrente del problema selezionato
//Controllo che il file sia stato caricato
				if(currentInstance == nullptr) {
					std::cout << "ATTENZIONE: Nessuna istanza caricata! Seleziona prima l'opzione 2.\n";
					break;
				}

				try {
					delete currentSolution;
					currentSolution = nullptr;
					std::cout << "Risoluzione in corso con euristica greedy...\n";
					currentSolution = currentSolver->solve(currentInstance);
					
					std::cout << "Risoluzione completata con successo!\n";
				} catch (const std::exception& e) {
					std::cout << "ERRORE durante la risoluzione: " << e.what() << "\n";
				}
				break;
			}

			case 4: {
//Visualizzazione a video del problema
				if (currentSolution == nullptr) {
					std::cout << "ATTENZIONE: Nessuna soluzione disponibile! Esegui prima l'opzione 3.\n";
					break;
				}
				std::cout << *currentSolution;
				break;
			}

			case 5: {
//Esporta soluzione su file
				if (currentSolution == nullptr){
					std::cout << "ATTENZIONE: Nessuna soluzione disponibile da esportare!\n";
					break;
				}
				std::cout << "Inserisci il nome del file su cui salvare (es. output.txt) ";
				std::string outFilename;
				std::cin >> outFilename;

				std::ofstream outFile(outFilename);
				if(!outFile.is_open()) {
					std::cout << "ERRORE: Impossibile creare il file di output. \n";
				} else {
					outFile << *currentSolution; 
					outFile.close();
					std::cout << "Soluzione esportata correttamente su '" << outFilename << "'.\n";
				}
				break;
			}

			case 0:
//Uscita dal programma
				std::cout << "Chiusura del programma in corso... \n";
				break;

			default:
				std::cout << "Opzione non valida, riprova.\n";
				break;

		}
	}
//Rilascio risorse
	delete currentInstance;
	delete currentSolver;
	delete currentSolution;

	std::cout << "Programma terminato.\n";

	return 0;
}
