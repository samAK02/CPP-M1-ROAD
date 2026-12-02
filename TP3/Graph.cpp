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
            const Arc& a = g.arcs[g.nodes[i][j]];   // j-Ã¨me arc incident Ã  i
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

// Ã  modifier 

int BellmanFord(Graph& g, vector<long long>& dist, vector<int>& pred){
    int n = g.nbNodes;
    dist.assign(n, 0);               // source fictive reliée à tous les sommets (coût 0)
    pred.assign(n, -1);
    vector<bool> inQueue(n, true);
    vector<int> nbRelax(n, 0);       // nb de ré-insertions de chaque sommet

    queue<int> L;
    for(int v = 0; v < n; v++) L.push(v);   // tous les sommets au départ

    while(!L.empty()){
        int u = L.front();
        L.pop();
        inQueue[u] = false;

        for(int idx : g.nodes[u]){
            const Arc& a = g.arcs[idx];
            if(a.capRes <= 0) continue;      // arc absent du résiduel
            int v = a.end;

            if(dist[v] > dist[u] + a.cost){
                dist[v] = dist[u] + a.cost;
                pred[v] = idx;               // indice de l'ARC (multigraphe)

                if(!inQueue[v]){
                    L.push(v);
                    inQueue[v] = true;
                    nbRelax[v]++;

                    // Sans circuit négatif, un sommet est ré-inséré au plus n-1 fois
                    if(nbRelax[v] >= n){
                        // on recule n fois dans pred : si on ne tombe jamais sur -1,
                        // on est forcément sur le circuit
                        int w = v;
                        bool ok = true;
                        for(int k = 0; k < n; k++){
                            if(pred[w] == -1){ ok = false; break; }
                            w = g.arcs[pred[w]].start;
                        }
                        if(ok) return w;     // w est sur un circuit négatif
                    }
                }
            }
        }
    }
    return -1;                               // aucun circuit négatif
}


void addNetworkArc(Graph& g, int start, int end, int MinCap, int MaxCap, int cost){
    
    if( (start<0 || start> (g.nbNodes -1) ) || ((end<0 || end> (g.nbNodes -1) ) )){
        cout<<"les sommets n'existent pas dans le graphe"<<endl;
        return;
    }
    Arc arc;
    arc.start = start;
    arc.end = end;
    arc.cap = MaxCap; // je ne vois pas d'autres solutions pour Ã§a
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

        for(int i = 0; i<nbArcs; i++){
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

void  makeResidual(Graph& g){ // Ã  modifier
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

    int delta = numeric_limits<int>::max();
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

// ATTENTION Ã  comment l'utiliser parce que ici, on s'en fout de la capacitÃ©, mais il faudra faire gaffe Ã  l'utiliser dans l'arc inverse qui possÃ¨de le bon coÃ»t 
void augmenteFlow(Graph& g, int s, int t,  vector<int>& pred, int delta){

    int v = t;
    while(v!=s){
        int i = pred[v];
        Arc& a = g.arcs[i];
        Arc& inverse = g.arcs[a.indx];

        a.capRes -= delta; // si on envoie du flow via l'arc directe, sa capacitÃ© rÃ©siduelle va baisser
        inverse.capRes += delta; // et par consÃ©quent, la capacitÃ© rÃ©siduelle de l'arc inverse augmente 

        if(!a.isInv){
            a.flow += delta;
            
        }else{
            inverse.flow -= delta;
        }
        
        v = g.arcs[i].start;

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
            int v = g.arcs[j].end;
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
            const Arc& rev = g.arcs[a.indx];   // arc a.end -> u
            if (rev.capRes > 0 && dist[a.end] == -1){
                dist[a.end] = dist[u] + 1;
                q.push(a.end);
            }
        }
    }
    return dist;
}

void EliminationCircuit(Graph& g){

    vector<int> pred;
    vector<long long > dist;
    int s = g.s;
    int t = g.t;

    //on va identidier les circuits de coûts négatif
    int x = BellmanFord(g,dist, pred);
    // on va d'abord identifier ces circuits
    while(x != -1){
        vector<int> circuit;
        for(int i =0; i<g.nbNodes; i++){
            x = g.arcs[pred[x]].start;
        }
        
        int y = x;
        // on fait un do while car il faut au moins lancer l'exécution une fois, sinon le circuit sera vide
        do{
            int idx = pred[y];
            circuit.push_back(idx);
            y = g.arcs[idx].start;
        }while(y != x);

        // on va éliminer les circuits 
        int delta = numeric_limits<int>::max();
        /* 
        ça serait logique de se dire qu'on utilisera "ComputeDelta" mais cette fonction démarre d'un sommet T vers un sommet S différents 
        or, nous avons un cycle, le sommet d'arrivé est le sommet de départ, ça briserai la condition v != s et la boucle ne se lancera pas 
        d'où le fait qu'on va utiliser l'algorithme du cours 
        */
        for(int idx : circuit){
            delta = min(delta, g.arcs[idx].capRes);
        } 
        // màj du Graph résiduel
        /*
        On aurait pu ici aussi se dire qu'on augmente le flow via la fonction augmenteFlow
        mais nous aurons le même problème que pour computeDelta, car nous avons besoin d'une source et destinatino distinctes 
        on ne rentrera jamais dans la boucle " while(v!= s)" et la fonction ne s'execute pas
        on va donc prendre un code très similaire mais spécifique au circuit et non au chemin 
        */
        for(int idx : circuit){
            Arc& a = g.arcs[idx];
            Arc& inverse = g.arcs[a.indx];
            a.capRes -= delta;
            inverse.capRes += delta;
            if(!a.isInv){
                a.flow += delta;
            } 
            else{
                inverse.flow -= delta;
            }        
        }

        x = BellmanFord(g,dist, pred);
    }
}

// cette fonction retourne le coût de la solution si c'est réalisable et -1 si Ã§a ne l'est pas
int validation(Graph& g){
    long long total_cost = 0;

    //  conservation du flot (hors s et t), sur les arcs directs uniquement
    vector<long long> verif(g.nbNodes, 0);
    for (const Arc& a : g.arcs) {
        if (a.isInv) continue;
        verif[a.start] -= a.flow;
        verif[a.end]   += a.flow;
    }
    for (int v = 0; v < g.nbNodes; v++) {
        if (v == g.s || v == g.t) continue;
        if (verif[v] != 0) {
            cout << "Conservation du flot non respectee au sommet " << v << endl;
            return -1;
        }
    }

    // verification de  production / consommation
    long long prod = 0, cons = 0;
    for (int v = 0; v < g.nbNodes - 2; v++) {
        if (g.stockage[v] > 0) prod += g.stockage[v];
        else cons -= g.stockage[v];
    }
    if (prod != cons) {
        cout << "Instance infaisable : production (" << prod << ") != consommation (" << cons << ")" << endl;
        return -1;
    }

    // le flot sortant de s doit valoir prod (tous les arcs de s saturés)
    long long sortant = 0;
    for (const Arc& a : g.arcs)
        if (!a.isInv && a.start == g.s) sortant += a.flow;
    if (sortant != prod) {
        cout << "Pas de flot realisable (flot sortant de s = " << sortant
             << ", production = " << prod << ")" << endl;
        return -1;
    }

    // capacités + coût, arcs directs uniquement
    for (const Arc& a : g.arcs) {
        if (a.isInv) continue;
        if (a.flow < a.MinCap || a.flow > a.MaxCap) {
            cout << "Capacite non respectee sur l'arc " << a.start << " -> " << a.end << endl;
            return -1;
        }
        total_cost += (long long)a.flow * a.cost; // à voir si on peut se débarasser du (long long)a.flow 
    }
    return (int)total_cost;
}
