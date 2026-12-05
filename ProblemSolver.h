#ifndef PROBLEM_SOLVER_H
#define PROBLEM_SOLVER_H

#include "ProblemInstance.h"
#include "ProblemSolution.h"

class ProblemSolver {
	public:
		//Distruttore
		virtual ~ProblemSolver() = default;
		//Metodo virtuale puro, ogni problema ha il suo specifico algoritmo
		virtual ProblemSolution* solve(const ProblemInstance* instance) = 0;
};

#endif
