#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<stack>
#include<limits>
#include<queue>
#include <algorithm>
#include "Graph.hpp"


using namespace std;

Graph initGraph(int nbNodes, int nbArcs){

    Graph g;
    g.nbNodes = nbNodes;
    g.nbArcs = 0;
    g.nodes.resize(nbNodes);
    g.stockage.assign(nbNodes, 0);

    return g;
}

void addArc(Graph& g, int n1, int n2, int cost){
    if( (n1<0 || n1> (g.nbNodes -1) ) || ((n2<0 || n2> (g.nbNodes -1) ) )){
        cout<<"les sommets n'existent pas dans le graphe"<<endl;
        return;
    }
    Arc arc;
    arc.start = n1;
    arc.end = n2;
    arc.cost = cost;

    g.arcs.push_back(arc);
    g.nbArcs ++;
    g.nodes[n1].push_back(g.arcs.size()-1); 
    
}

void printGraph(Graph& g){

    cout<<"nombre de sommets du graphe: "<<g.nbNodes<< ", Nombre d'arcs du graphe: "<<g.nbArcs<<endl;
    
    cout<<"l'ensemble des sommets: "<<endl;
    for (int i = 0; i < g.nbNodes; i++){
        cout << "sommet " << i << " : ";
        for (size_t j = 0; j < g.nodes[i].size(); j++){
            const Arc& a = g.arcs[g.nodes[i][j]];   // j-ème arc incident à i
            cout << "(" << a.start << "->" << a.end << ", cost: " << a.cost << ") ";
        }
        cout << endl;
    }

    cout << "\nEnsemble des arcs (graphe + residuel) :" << endl;
    int n = g.arcs.size();
    for (int i = 0; i < n; i++){
        const Arc& a = g.arcs[i];
        cout << "[" << i << "] (" << a.start << "->" << a.end << ")"
             << " cost: " << a.cost
             << " cap: " << a.cap
             << " flow: " << a.flow
             << " capRes: " << a.capRes
             << " indx: " << a.indx
             << " isInv: " << (a.isInv ? "true" : "false");

            if (a.indx >= 0 && a.indx < n){
                    const Arc& inv = g.arcs[a.indx];
                    bool ok = (inv.start == a.end) && (inv.end == a.start) && (inv.indx == i);
                    if (!ok) cout << "   incoherence avec l'arc inverse";
                } else if (a.indx != -1) {
                    cout << "  indx hors limites";
                }
                cout << endl;
            }
}

Graph readGraph(string filename){ 
    fstream infile(filename);

    if(infile){
        int nbNodes, nbArcs;
        infile>> nbNodes >> nbArcs;

        Graph g = initGraph(nbNodes, nbArcs);
        

        for(int i =0; i<nbArcs; i++){
            int n1, n2, cost;
            infile>> n1 >> n2>> cost>> ws;
            addArc(g, n1, n2, cost);
        }

        return g;
        
    }else{
        cout<<endl;
        cout<<"fichier inexistant"<<endl;
        cout<<-1<<endl;
        abort();
    }
}

// à modifier 

int BellmanFord(Graph& g, int s, vector<float>& dist, vector<int>& pred){
    const float inf = std::numeric_limits<float>::max();
    int n = g.nbNodes;
    dist.assign(n, inf);
    pred.assign(n, -1);
    dist[s] = 0;
    vector<bool> temp(n,false) ;  


    queue<int> L;
    L.push(s);
    while(!L.empty()){
        int u = L.front();
        temp[u] = true;
        L.pop();
        temp[u] = false;

        for(int j =0; j<g.nodes[u].size(); j++){
            Arc& a = g.arcs[j];
            if(dist[j] > dist[u]+ a.cost){
                dist[j] = dist[u] + a.cost;
                pred[j] = u;
                if(temp[j] == false){
                    L.push(j);
                }
            }
        }
    }
    return -1;
}

void addNetworkArc(Graph& g, int start, int end, int MinCap, int MaxCap, int cost){
    
    if( (start<0 || start> (g.nbNodes -1) ) || ((end<0 || end> (g.nbNodes -1) ) )){
        cout<<"les sommets n'existent pas dans le graphe"<<endl;
        return;
    }
    Arc arc;
    arc.start = start;
    arc.end = end;
    arc.cap = MaxCap; // je ne vois pas d'autres solutions pour ça
    arc.MinCap = MinCap;
    arc.MaxCap = MaxCap;
    arc.cost = cost;
    arc.flow = 0;

    g.arcs.push_back(arc);
    g.nbArcs ++;

    g.nodes[start].push_back(g.arcs.size()-1);
}
Graph readNetwork(string filename){ 
    
    fstream infile(filename);
    if(infile){
        int nbNodes, nbArcs;
        infile>>nbNodes>>nbArcs>>ws;
        
        Graph network = initGraph(nbNodes +2, nbArcs);
        network.s = nbNodes;
        network.t = nbNodes +1;

        for(int i = 1; i<nbNodes +1; i++){
            int sommet, stock;
            infile >> sommet>>stock;
            network.stockage[sommet] = stock;
            if( stock > 0){
                addNetworkArc(network, network.s, sommet, 0, stock, 0);
            }else if(stock < 0){
                // ici nous mettrons " -stock" car  
                addNetworkArc(network, sommet, network.t, 0, -stock, 0);
            }   
        }

        for(int i =nbNodes; i<nbArcs; i++){
            int n1, n2, MinCap, MaxCap, cost;
            infile>> n1 >> n2>> MinCap >> MaxCap >> cost >> ws;
            addNetworkArc(network, n1, n2,  MinCap, MaxCap, cost); 
        }

        return network;   
    }else{
        cout<<endl;
        cout<<-1<<endl;
        cout<<"fichier inexistant"<<endl;
        abort();
    }
}

void makeResidual(Graph& g){ // à modifier
    int m = g.arcs.size();

    for(int i = 0; i < m; i++){
        g.arcs[i].isInv = false;
        g.arcs[i].indx = -1;
        g.arcs[i].capRes = g.arcs[i].cap - g.arcs[i].flow;
    }

    for(int i = 0; i < m; i++){
        if(g.arcs[i].indx != -1) continue;

        int s = g.arcs[i].start;
        int e = g.arcs[i].end;
  
        Arc inv;
        inv.start = e;
        inv.end = s;
        inv.cost = -g.arcs[i].cost;
        inv.cap = 0;
        inv.flow = 0;
        inv.capRes = g.arcs[i].flow; // 0 si le flot initial est nul
        inv.isInv = true;
        inv.indx = i;

        int newIdx = g.arcs.size();
        g.arcs.push_back(inv);
        g.nodes[e].push_back(newIdx);

        g.arcs[i].indx = newIdx; // isInv de l'arc initial reste false
        
    }
    g.nbArcs = g.arcs.size(); 

}



int computeDelta(Graph& g, int s, int t, vector<int>& pred){
    if (s < 0 || s >= g.nbNodes || t < 0 || t >= g.nbNodes){
        cout << "les sommets n'existent pas dans le graphe" << endl;
        return 0;
    }

    int delta = INT_MAX;
    int v = t;
    while (v != s){
        int idx = pred[v];          // indice de l'arc qui arrive en v
        if (idx == -1) return 0;    // pas de chemin jusqu'à s

        const Arc& a = g.arcs[idx];
        delta = min(delta, a.capRes);
        v = a.start;                // on remonte vers le prédécesseur
    }
    return delta;
}

// ATTENTION à comment l'utiliser parce que ici, on s'en fout de la capacité, mais il faudra faire gaffe à l'utiliser dans l'arc inverse qui possède le bon coût 
void augmenteFlow(Graph& g, int s, int t,  vector<int>& pred, int delta){

    int v = t;
    while(v!=s){
        int i = pred[v];
        Arc& a = g.arcs[i];
        Arc& inverse = g.arcs[a.indx];

        a.capRes -= delta; // si on envoie du flow via l'arc directe, sa capacité résiduelle va baisser
        inverse.capRes += delta; // et par conséquent, la capacité résiduelle de l'arc inverse augmente 

        if(!a.isInv){
            a.flow += delta;
            
        }else{
            inverse.flow -= delta;
        }
        
        v = a.start;
    }
}

int findAdmissibleArc(Graph& g, vector<int>& dist, int i){

    for(int indx: g.nodes[i]){
        const Arc a = g.arcs[indx];
        if(a.capRes > 0 && dist[i] == dist[a.end] +1){
            return indx;
        }
    }
    return -1; // si on trouve rien 
}


int EdmondsKarp(Graph& g,int s, int t){
    int n = g.nbNodes;
    vector<int> dist = reverseBfs(g, t);
    vector<int> pred(n, -1);
    vector<int> admissiblePath;

    // sommets qui n'atteignent pas t, on leur donne une distance de "n"
    for (int v = 0; v < n; v++) {
        if (dist[v] == -1){
            dist[v] = n;
        } 
    }


    int x = 0;
    int i = s;
    while(dist[s] <n ){
        int j = findAdmissibleArc(g, dist, i);
        if(j != -1){
            int v = g.arcs[i].end;
            pred[v] = j;
            i = v;
            if( i == t){
                int delta = computeDelta(g, s, t, pred);
                augmenteFlow(g, s, t, pred, delta);
                x+=delta;
                i =s;
            }
        }else{
            int mn = n;
            for(int idx : g.nodes[i]){
                const Arc& a = g.arcs[idx];
                if(a.capRes > 0) mn = min(mn, dist[a.end] + 1);
            }
            dist[i] = mn;
           
            if(i != s){
                i = g.arcs[pred[i]].start;
            }
        }
    } 
    return x;
}

vector<int> reverseBfs(Graph& g, int t){
    if (t > g.nbNodes - 1 || t < 0){
        cout << "Sommet inexistant dans le graphe! " << endl;
        return {};
    }
    vector<bool> visited(g.nbNodes, false);
    vector<int> dist(g.nbNodes, -1);
    queue<int> q;
    dist[t] = 0;
    q.push(t);

     while (!q.empty()){
        int u = q.front();
        q.pop();
        for (int i : g.nodes[u]){
            const Arc& a = g.arcs[i];
            if (a.isInv && dist[a.end] == -1){
                dist[a.end] = dist[u] + 1;
                q.push(a.end);
            }
        }
    }
    return dist;
}

void EliminationCircuit(Graph& g){
    makeResidual(g); // on part du principe qu'on a pas déjà de graphes résiduels, mais qu'on ai juste un graphe, donc on lui créer son graphe résiduel
    vector<int> pred;
    vector<float> dist;
    int s = g.s;
    int t = g.t;

    //on va identidier les circuits de coûts négatifs
    int x = BellmanFord(g,s,dist, pred);
    while(x != -1){
        vector<int> circuit;
        circuit.push_back(x);
        for(int y = pred[x]; y != x; y = pred[y]){
            circuit.push_back(y);
        }
        reverse(circuit.begin(), circuit.end());
        circuit.push_back(x);
        
        // on va éliminer le circuit de coût négatif dans G[x] A MODIFIER PARCE QUE CIRCUIT.FRONT NE VA RIEN DONNER IDEM POUR BACK
        int delta = computeDelta(g,circuit.front(), circuit.back(), pred);
        // màj du Graph résiduel 
        augmenteFlow(g,circuit.front(), circuit.back(), pred, delta);
    }
}

// cette fonction retourne le coût de la solution si c'est réalisable et -1 si ça ne l'est pas
int validation(Graph& g){
    int total_cost = 0;

    // il faut faire la partie où on vérifie la contrainte de conservation de flot

    // vérification si le flot est réalisable, flot max de S vers T, doit saturer tous les arcs de S
    int totalProd = 0;
    for(int v = 0; v < g.nbNodes; v++){
        if(g.stockage[v] > 0) {
            totalProd += g.stockage[v];
        }
    } 
    int maxflow = EdmondsKarp(g, g.s, g.t);
    if(maxflow != totalProd){
        cout << "Pas de flot realisable (flot max = " << maxflow << ", production = " << totalProd << ")" << endl;
        return -1 ;
    }


    // vérification que les contraintes de capacité
    for(const Arc& a : g.arcs){
        if(a.flow < a.MinCap || a.flow > a.MaxCap){
            cout<<"La capacité n'est pas respectée dans l'arc" << a.start << "-> " << a.end <<endl;
            return -1;
        }

        total_cost += a.flow * a.cost; 
    }

    return total_cost;


}

