#ifndef VCP_SOLVER_H
#define VCP_SOLVER_H

#include "ProblemSolver.h"
#include "VcpSolution.h"

class VcpSolver : public ProblemSolver {
	public:
		VcpSolver() = default;
		virtual ~VcpSolver() = default;

		ProblemSolution* solve(const ProblemInstance* instance) override;
};

#endif
