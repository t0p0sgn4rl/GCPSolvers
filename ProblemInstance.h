#ifndef PROBLEM_INSTANCE_H 
#define PROBLEM_INSTANCE_H

#include <string>
#include <vector>

//Classe base per rappresentare l'istanza generica di un problema
class ProblemInstance {
//loose coupling per l'accesso ai dati
    private:
        std::string name;                           //nome dell'istanza
        int numVertexes;                            //numero di vertici n
        std::vector<std::vector<bool>> adjMatrix;   //matrice di adiacenza
    public:
        //metodo di accesso ai dati da parte delle classi derivate
        void addEdge(int u, int v) {
        //boundary check
            if (u >= 1 && u <= numVertexes && v>=1 && v<=numVertexes) {
                adjMatrix[u][v] = true;
                adjMatrix[v][u] = true;                 //grafo non orientato
            }
        }
        //costruttore con constructor initializer list
        ProblemInstance(const std::string& instanceName, int n)
            : name(instanceName), numVertexes(n),
              adjMatrix(n + 1, std::vector<bool>(n + 1, false)) {}

        virtual ~ProblemInstance () = default;

        //accesso ai dati in sola lettura
        std::string getName() const { return name; }
        int getNumVertexes() const { return numVertexes; }
        
        bool areAdjacent(int u, int v) const {
            //boundary check
            if (u >=1 && u <= numVertexes && v >= 1 && v <= numVertexes) {
                return adjMatrix[u][v];
            }
        return false;
        }
};

#endif
