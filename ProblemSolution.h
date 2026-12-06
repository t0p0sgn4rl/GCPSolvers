#ifndef PROBLEM_SOLUTION_H
#define PROBLEM_SOLUTION_H

#include <iostream>
#include <string>
#include <vector>

class ProblemSolution {
	private:
		std::string problemName; 
		std::string instanceName;
		int numVertexes;
		std::vector<int> colors;
	public:
//Costruttore
	ProblemSolution(const std::string& probName, const std::string& instName, int n)
		: problemName(probName), instanceName(instName), numVertexes(n), colors(n + 1, 0) {}
//Distruttore
	virtual ~ProblemSolution() = default;

//Metodi di accesso
	std::string getProblemName() const { return problemName; }
	std::string getInstanceName() const { return instanceName; }
	int getNumVertexes() const { return numVertexes; }
	int getColor(int vertex) const { 
		if(vertex >= 1 && vertex <= numVertexes) {
			return colors[vertex];
		}
		return 0; //nessun colore assegnato o vertice non valido
	}
//Metodo per impostare il colore di un vertice
	void setColor(int vertex, int color) {
		if(vertex >=1 && vertex <= numVertexes) {
			colors[vertex] = color;
		}
	}
//Stampa
	virtual std::ostream& print(std::ostream& os) const = 0;
};
//Override operatore << per integrare la soluzione nei cout
inline std::ostream& operator<<(std::ostream& os, const ProblemSolution& sol) {
	return sol.print(os);
}

#endif

