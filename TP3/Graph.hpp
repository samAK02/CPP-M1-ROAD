#ifndef GRAPH_HPP
#define GRAPH_HPP



#include<iostream>
#include<vector>
#include<fstream>
#include<string>


using namespace std;

struct Arc {
 int start, end;
 int cost;
 int cap, flow;
 int capRes, indx;
 bool isInv;
 int MinCap, MaxCap;


};

struct Graph{
 int nbNodes, nbArcs;
 vector<Arc> arcs;
 vector<vector<int>> nodes;
 vector<int> stockage; 
 int s, t; 

};

Graph initGraph(int nbNodes, int nbArcs);
void addArc(Graph& g, int n1, int n2, int cost);
void printGraph(Graph& g);
Graph readGraph(string filename);
int BellmanFord(Graph& g, int s, vector<float>& dist, vector<int>& pred);
void addNetworkArc(Graph& g, int start, int end, int MinCap, int MaxCap, int cost);
Graph readNetwork(string filename);
void makeResidual(Graph& g);
vector<int> reverseBfs(Graph& g, int t);
int computeDelta(Graph& g, int s, int t, vector<int>& pred);
void augmenteFlow(Graph& g, int s, int t, vector<int>& pred, int delta);
int findAdmissibleArc(Graph& g, vector<int>& dist, int i);
int EdmondsKarp(Graph& g,int s, int t);
void EliminationCircuit(Graph& g);
int validation(Graph& g);


#endif
