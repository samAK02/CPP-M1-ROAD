#include<iostream>
#include<vector>
#include<string>
#include<limits>
#include <algorithm>
#include "Graph.hpp"


int main(int argc, char** argv) {

    if(argc == 1){
        cout<<"veuillez entrer le fichier de votre instance: "<<endl;
        return 1;
    } 

    string filename= argv[1];
    Graph g = readNetwork(filename);
    makeResidual(g);
    int maxflow = EdmondsKarp(g, g.s,g.t); // pour avoir un flot réalisable
    EliminationCircuit(g);  // pour éliminer les circuits de coûts négatifs
    int valid = validation(g); // vérification

    if (valid != -1) {
        cout << "Solution valide "<<endl;
        cout << "coût de la solution = " << valid << endl;
    }
    else {
        cout << "Solution INVALIDE";
    }

    

    return 0;
}
