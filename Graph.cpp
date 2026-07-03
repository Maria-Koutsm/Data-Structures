#include "Graph.h"
using namespace std;

// αρχικοποίηση με μηδενικά / nullptr
Graph::Graph()
{
    adjMatrix=nullptr;
    vertexExists=nullptr;
    size=0;
    numVertices=0;
    numEdges=0;
}
Graph::~Graph()
{
    if(adjMatrix){
        for(int i=0;i<size;++i)
            delete[] adjMatrix[i]; // διαγραφή κάθε πίνακα γραμμής
        delete[] adjMatrix; // διαγραφή πίνακα δεικτών
    }

    delete[] vertexExists; // διαγραφή πίνακα υπαρχουσών κορυφών
}
int Graph::getnumVertices()
{
    return numVertices;  
}
int Graph::getnumEdges()
{
    return numEdges;
}
void Graph::ensureSize(int newSize)
{
    if(newSize<=size)
        return; // ήδη αρκετό μέγεθος
    int **newMat = new int*[newSize]; // δημιουργία νέου πίνακα δεικτών γραμμών
    for(int i=0;i<newSize;++i){
        newMat[i]=new int[newSize]; // νέα γραμμή πίνακα
        for(int j=0;j<newSize;++j)
        {
            if (i<size && j<size)
                newMat[i][j]=adjMatrix[i][j];
            else
                newMat[i][j]=INF;
        }
    }
    bool *newExists = new bool[newSize];
    for (int i = 0; i < newSize; ++i)
    {
        newExists[i] = false; // νέος πίνακας bool με default false
    }
    for(int i=0;i<size;++i)
        newExists[i]=vertexExists[i]; // αντιγραφή παλιών τιμών
    // free παλιού πίνακα
    for(int i=0;i<size;++i)
        delete[] adjMatrix[i]; // διαγραφή παλιών γραμμών
    delete[] adjMatrix; // διαγραφή παλιού πίνακα δεικτών
    delete[] vertexExists; // διαγραφή παλιού πίνακα κορυφών

    adjMatrix=newMat;
    vertexExists=newExists;
    size=newSize; // ανανέωση με νέους πίνακες και μέγεθος
}

void Graph::buildGraph(const string& filename)
{
   
    ifstream f(filename); // άνοιγμα αρχείου
    int u,v,w;
    int maxIdx=-1;
    // 1ο πέρασμα: εύρεση μέγιστης κορυφής

    // υπολογισμός max index από u,v
    while (f>>u>>v>>w) // υπολογισμός max index από u,v
    {
        if (u>maxIdx)
            maxIdx=u;
        if (v>maxIdx)
            maxIdx=v;
}
    ensureSize(maxIdx+1); // μεγέθυνση πίνακα για να χωράει max index

    f.clear();
    f.seekg(0);  // Επαναφορά στην αρχή του αρχείου

    while(f>>u>>v>>w)
        insertEdge(u,v,w); // 2ο πέρασμα: εισαγωγή ακμών
    f.close(); // κλείσιμο αρχείου
}


void Graph::insertEdge(int u, int v, int w)
{
    if (u==v || w<0)
        return; // απόρριψη ακμών στον εαυτό και αρνητικού βάρους

    if (u > v)  // μεγέθυνση αν χρειάζεται
        ensureSize(u + 1);
    else
        ensureSize(v + 1);
       
    if (!vertexExists[u])
    {
        vertexExists[u]=true; // σηματοδότηση νέας κορυφής
        ++numVertices; // αύξηση πλήθους κορυφών
    }
    if (!vertexExists[v])
    {
        vertexExists[v]=true;
        ++numVertices;
    }

    // Αν δεν υπάρχει ήδη ακμή, αύξησε το πλήθος ακμών
    if (adjMatrix[u][v] == INF)
        ++numEdges; // αν νέα ακμή, αύξηση πλήθους ακμών
    adjMatrix[u][v] = adjMatrix[v][u] = w; // μη κατευθυνόμενο γράφημα, βάζω ίδιο βάρος και στις δύο κατευθύνσεις
}

void Graph::deleteEdge(int u,int v)
{
    if(u<size && v<size && (adjMatrix[u][v]!=INF || adjMatrix[v][u]!=INF))
    {
        adjMatrix[u][v]=adjMatrix[v][u]=INF; // διαγραφή ακμής με θέσπιση βάρους άπειρο
        --numEdges; // μείωση πλήθους ακμών
    }
}

void Graph::getGraphSize(int &numberofEdges, int &numberofVertices)
{
    numberofEdges=getnumEdges();
    numberofVertices=getnumVertices();
}

void Graph::computeShortestPath(int s,int t,ofstream& out)
{

    int n=size; // n = μέγεθος πίνακα
    int *dist=new int[n];
    bool *vis=new bool[n]; // πίνακες αποστάσεων και επισκέψεων
    for (int i=0; i<n;++i)
    {
        vis[i] = false;  
    }
    for(int i=0;i<n;++i)
        dist[i]=INF; dist[s]=0; // αρχικοποίηση αποστάσεων

    for(int iter=0; iter<n; ++iter)
    {
        int u=-1,best=INF;
        for(int i=0;i<n;++i)
            if(!vis[i] && dist[i]<best)// εύρεση μη επισκέψιμης κορυφής με μικρότερη απόσταση
            {
                best=dist[i];
                u=i;
            }
        if(u==-1)
            break; // αν δεν βρέθηκε κορυφή, σταμάτα
        vis[u]=true; // σηματοδότηση επίσκεψης κορυφής
        for(int v=0;v<n;++v)
            if(adjMatrix[u][v]!=INF && dist[u]+adjMatrix[u][v]<dist[v]) // έλεγχος αν η καινούργια απόσταση είναι μικρότερη απο την παλία
                dist[v]=dist[u]+adjMatrix[u][v];
    }
    if(dist[t]==INF||dist[t]==0) // αν δεν υπάρχει μονοπάτι, τύπωσε NO PATH αλλιώς απόσταση
        out<<"NO PATH\n";
    else
        out<<"Shortest path:"<<dist[t]<<"\n";
    delete[] dist;
    delete[] vis; // απελευθέρωση μνήμης
}

struct Edge
{
    int u,v,w;
   
}; // δομή ακμής

int Graph::find(int* parent,int i)// DSU find με path compression
{
    if (parent[i]==i)
        return i;
    else
        return parent[i]=find(parent,parent[i]);
}

void Graph::unionSets(int* parent,int* rank,int x,int y)
{
    x=find(parent,x);
    y=find(parent,y);
    if(x==y)
        return; // ίδια ομάδα
    if(rank[x]<rank[y])
        parent[x]=y;
    else if(rank[x]>rank[y])
        parent[y]=x;
    else
    {
        parent[y]=x;
        rank[x]++;
       
    } // ένωση κατά rank
}

int Graph::computeSpanningTree()
{
    // συλλογή ακμών
    Edge *edges = new Edge[numEdges];
    int eCnt=0;
    for(int i=0;i<size;++i){
        if(vertexExists[i])
        {
            for(int j=i+1;j<size;++j)
                if(vertexExists[j] && adjMatrix[i][j]!=INF)
                    edges[eCnt++]={i,j,adjMatrix[i][j]}; // προσθήκη ακμής στη λίστα
        }
    }
    for (int i=1; i<eCnt; ++i) {
    Edge key=edges[i];
    int j=i-1;
    while (j>= 0 && edges[j].w>key.w) {
        edges[j+1]=edges[j];
        --j;
    }
    edges[j+1]=key;
    }
    int *parent=new int[size];
    int *rank=new int[size]{};
    for(int i=0;i<size;++i)
        parent[i]=i; // αρχικοποίηση DSU

    int used=0,total=0;
    for(int i=0;i<eCnt;++i)
    {
        if(find(parent,edges[i].u)!=find(parent,edges[i].v))// αν ανήκουν σε διαφορετικά σύνολα
        {
            unionSets(parent,rank,edges[i].u,edges[i].v); // ένωση συνόλων
            total+=edges[i].w; // προσθήκη βάρους ακμής στο MST
            ++used; // αύξηση μετρητή χρησιμοποιημένων ακμών
        }
    }
    delete[] edges;
    delete[] parent;
    delete[] rank; // απελευθέρωση μνήμης

    // Ένα MST συνδέει όλες τις ενεργές κορυφές αν used == numVertices-1
    if(used!=numVertices-1)
        return -1;
    else
        return total; // αν δεν συνδέονται όλες, εμφάνιση DISCONNECTED
}

void Graph::dfs(int v,bool* vis){
    vis[v]=true; // επίσκεψη κορυφής
    for(int i=0;i<size;++i)
        if(vertexExists[i] && adjMatrix[v][i]!=INF && !vis[i])
            dfs(i,vis); // αναδρομική επίσκεψη γειτονικών κορυφών
}

int Graph::findConnectedComponents()
{
    bool *vis=new bool[size]{};
    int cnt=0;
    for(int i=0;i<size;++i)
        if(vertexExists[i] && !vis[i]){
            dfs(i,vis); // DFS για εύρεση συνιστώσας
            ++cnt; // αύξηση πλήθους συνιστωσών
        }
    delete[] vis;
    return cnt; // απελευθέρωση μνήμης και επιστροφή πλήθους
}