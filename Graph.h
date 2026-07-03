#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <fstream>
using namespace std;
const int INF = 1e9; // «άπειρο» βάρος

class Graph {
private:
    int **adjMatrix; // δυναμική τετραγωνική μήτρα γειτνίασης
    bool *vertexExists; // true η κορυφή i χρησιμοποιείται
    int size; // τρέχον μέγεθος πίνακα (rows/cols)
    int numVertices; // πλήθος ενεργών κορυφών
    int numEdges; // πλήθος ακμών

    int getnumVertices();
    int getnumEdges();
    void ensureSize(int newSize); // μεγαλώνει τους πίνακες μέχρι newSize
    int find(int* parent,int i); // DSU‑find
    void unionSets(int* parent,int* rank,int x,int y); // DSU‑union
    void dfs(int v,bool* visited); // αναδρομική DFS

public:
    Graph(); // constructor
    ~Graph(); // destructor

    void buildGraph(const string& file); // κατασκευή γράφου από αρχείο
    void insertEdge(int u,int v,int w); // εισαγωγή ακμής με βάρος w
    void deleteEdge(int u,int v); // διαγραφή ακμής

    void getGraphSize(int &numberofEdges, int &numberofVertices);
    void computeShortestPath(int s,int t, ofstream& out); // εύρεση συντομότερης διαδρομής
    int computeSpanningTree(); // εύρεση ελάχιστου καλυπτικού δέντρου
    int findConnectedComponents(); // υπολογισμός πλήθους συνεκτικών συνιστωσών
};


#endif // GRAPH_H