#ifndef CREATE_PROBLEM_INSTANCE_H 
#define CREATE_PROBLEM_INSTANCE_H 
#include <string>
#include "ProblemInstance.h"

// Prototipo / Dichiarazione della factory function
ProblemInstance* CreateProblemInstance(int problem, const std::string &filename);

#endif
