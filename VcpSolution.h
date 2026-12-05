#ifndef VCP_SOLUTION_H
#define VCP_SOLUTION_H

#include "ProblemSolution.h"

class VcpSolution : public ProblemSolution {
	private :
		int totalColorsUsed; //max colori utilizzati per raggiungere la soluzione
//Costruttore derivato da ProblemSolution
	public :
		VcpSolution(const std::string& instName, int n, int colorsUsed = 0) : ProblemSolution("Vertex Coloring Problem", instName, n), totalColorsUsed(colorsUsed) {}
		void setTotalColorsUsed(int count) {
			totalColorsUsed = count;
		}

		int getTotalColorsUsed() const {
			return totalColorsUsed;
		}

//Stampa effettiva della soluzione
	std::ostream& print(std::ostream& os) const override {
		os << "===============================================\n";
		os << "Problema: " << getProblemName() << "\n";
		os << "Istanza: "; << getInstanceName() << "\n";
		os << "Numero di vertici: " << getNumVertexes() << "\n";
		os << "Colori utilizzati (Obiettivo): " << totalColorsUsed << "\n";
		os << "-----------------------------------------------\n";
		for(int v = 1; v <= getNumVertexes(); ++v) {
			os << " Vertice " << v << " : Colore  " << getColor(v) << "\n";
		}
		os << "===============================================\n";
		return os;
	}
};

#endif
