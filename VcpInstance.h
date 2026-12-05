#ifndef VCP_INSTANCE_H 
#define VCP_INSTANCE_H 
#include "ProblemInstance.h" 
class VcpInstance : public ProblemInstance { 
	public: 
//Costruttore
		VcpInstance(const std::string&amp; name, int n) : ProblemInstance(name, n) {} 
// Metodo pubblico specifico per caricare gli archi durante il parsing del file 
		void insertEdge(int u, int v) { 
// Chiama la funzione protetta ereditata dal genitore 
			addEdge(u, v); 
		} 
}; 
#endif
