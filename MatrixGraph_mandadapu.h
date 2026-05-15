/*
Author: Neeharika Mandadapu
Date: April 05 2024
Class: Selgrad 310 MW 4:30 - 5:45pm 
decription: declares the Matrix graph class and initalizes the required variables
*/

#ifndef MATRIXGRAPH_MANDADAPU_H
#define MATRIXGRAPH_MANDADAPU_H
#include <sstream>
#include <vector>
#include <string>


class MatrixGraph{
private:
    float** adjacencyMatrix; //for matrix graph
    int numVertices;
    bool directed;

public:
    MatrixGraph(int numVertices, bool directed);
    ~MatrixGraph();
    void addEdge(int start, int goal);
    void addEdge(int start, int goal, float weight);
    void removeEdge(int start, int goal);
    bool adjacent(int start, int goal) const;
    float getEdgeWeight(int start, int goal) const;
    void setEdgeWeight(int start, int goal, float weight);
    std::string toString() const;
    void printRaw() const;
    bool pathExists(int start, int goal) const;
    std::vector<int> getBFSPath(int start, int goal) const;
    std::string graphTofile() const; //method to change the graph back to format of inputfile
    //Dijkstra
    std::vector<int> getDijkstraPath(int start, int goal);
    std::vector<std::vector<int>> getDijkstraAll(int start);
    void relax(int u, int v, int* distance, int* parent);
    


};

#endif 
