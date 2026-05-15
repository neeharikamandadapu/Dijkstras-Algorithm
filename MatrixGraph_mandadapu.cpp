/*
Author: Neeharika Mandadapu
Class: Selgrad 310 MW 4:30 - 5:45pm 
Date: April 05 2024
decription: Defines the methods Matrix graph class so that they can be called in TestGraph 
*/

#include "MatrixGraph_mandadapu.h"
#include "minmaxheap_mandadapu.hpp"

#include "Queue_mandadapu.hpp"
#include <iostream>
#include  <iomanip>
#include <sstream>
#include <climits>
#include <algorithm>
#include <limits>


MatrixGraph::MatrixGraph(int Vertices, bool directed){  //graph constructor 
    //sets class variable to what was passed to avoid Out of range errors 
    numVertices = Vertices; 
    this->directed = directed;
    
    //Dynaic Allocation and for loop to set weight to 0
    adjacencyMatrix = new float *[numVertices]; 
    for (int i = 0; i < numVertices; ++i){
        adjacencyMatrix[i] = new float[numVertices];
        for (int j = 0; j < numVertices; ++j){
            adjacencyMatrix[i][j] = 0.0f;
            }
    }
}

MatrixGraph::~MatrixGraph(){ //deconstructor to clear everything
    for (int i = 0; i < numVertices; ++i){
        delete[] adjacencyMatrix[i];
    }
    delete[] adjacencyMatrix;
}

void MatrixGraph::addEdge(int start, int goal){
    if (start < 0 || start >= numVertices || goal < 0 || goal >= numVertices) {
        printf("Vertex index out of range");
    }
    //if directed only set start to goal edge
    adjacencyMatrix[start][goal] = 1.00; 
    if (!directed){ 
        //set the other way around if undirected.
        adjacencyMatrix[goal][start] = 1.00;
    }
}

void MatrixGraph::addEdge(int start, int goal, float weight){
    if (start < 0|| start >= numVertices || goal < 0|| goal > numVertices) {
       printf("Vertex index out of range");
    } //sets actual weight instead of 1.00 
    adjacencyMatrix[start][goal] = weight;
    if (!directed){
    adjacencyMatrix[goal][start] = weight;
    }
    
}

void MatrixGraph::removeEdge(int start, int goal){
    if (start < 1 || start > numVertices || goal < 1 || goal > numVertices) {
        printf("Vertex index out of range");
    }
    //removes edge by setting weight to 0
    adjacencyMatrix[start][goal] = 0.0;
    if (!directed) {
        adjacencyMatrix[goal][start] = 0.0;
    }
}
   
bool MatrixGraph::adjacent(int start, int goal) const{ //return adjacent edge
    if (start < 0 || start >= numVertices || goal < 0 || goal >= numVertices) {
        std::cerr << "Vertex index out of range" << std::endl;
        return false;
    }
    return adjacencyMatrix[start][goal] != 0;
}
   
float MatrixGraph::getEdgeWeight(int start, int goal) const{ //return weight to be used in path printing
    if (start < 0 || start >= numVertices || goal < 0 || goal >= numVertices) {
        std::cerr << "Vertex index out of range" << std::endl;
        throw std::out_of_range("Vertex index out of range");
    }
    //get the weight 
    float weight = adjacencyMatrix[start][goal];
    return weight;
}

void MatrixGraph::setEdgeWeight(int start, int goal, float weight){ //to change a edge's weight
    if (start < 0 || start >= numVertices || goal < 0 || goal >= numVertices) {
        std::cerr << "Vertex index out of range" << std::endl;
        return;
    }
    adjacencyMatrix[start][goal] = weight;
    if (!directed)
        adjacencyMatrix[goal][start] = weight;

}

std::string MatrixGraph::toString() const{
    std::stringstream ss;
    //iterate over vertices (rows)
    for (int i = 0; i < numVertices; ++i) { 
        ss << "[" << std::setw(2) << i + 1 << "]:"; // print the vertex index with padding
        //iterate over columns
        for (int j = 0; j < numVertices; ++j) { 
            if (adjacencyMatrix[i][j] != 0) {
                ss << "-->[" << std::setw(2) << i + 1 << "," << std::setw(2) << j + 1 << "::"
                    << std::setw(6) << std::fixed << std::setprecision(2) << adjacencyMatrix[i][j] << "]"; //print connection and adge weight
            }
        }
        ss << std::endl; //next line for next vertex.
    }
    return ss.str();
}


void MatrixGraph::printRaw() const{ //for case 9999
    std::cout << "Adjacency Matrix:" << "\n" << "\n";
    for (int i = 0; i < numVertices; ++i) {
        for (int j = 0; j < numVertices; ++j) {
            std::cout << std::right << std::setw(7) << std::fixed << std::setprecision(2) << adjacencyMatrix[i][j]; //print out the adjacency matrix
        }
        std::cout << std::endl;
    }

}

bool MatrixGraph::pathExists(int start, int goal) const{
    // if start goal do not exist in given file
    if (start < 0 || start >= numVertices || goal < 0 || goal >= numVertices) {
        return false;
    }

    Queue <int>q;
    bool visited[numVertices];
    for(int i =0 ; i< numVertices ; i++){
        visited[i] = false;
    }

    q.enqueue(start); //push starting vertex
    visited[start] = true; //mark as visited as its pushed to queue

    while(!q.isEmpty()){
        int current = q.front(); //add the queue's front member 
        q.dequeue(); //then dequeue it 
    
        if (current == goal){ 
            return true; //true if the path exists
        } 
        for (int i = 0 ; i<numVertices; ++i){
            //go over the adjacent vertices as well
            if(adjacencyMatrix[current][i] != 0 && !visited[i]) { 
                q.enqueue(i);
                visited[i] = true;
            }
        }
    }
    return false;
}

std::vector<int> MatrixGraph::getBFSPath(int start, int goal) const{ 
    //BFS search to find shortest path between start and goal. queue to taverse graph and tracks parent vertices to reconstruct path once it is reached.

    std::vector<int> path;
    Queue<int> q;
    int parent[numVertices];
    for( int i =0; i<numVertices ; i++) {
        parent[i] = -1; //initialize all parent vertices as -1
    }

    //same thing as pathExists code
    q.enqueue(start);
    parent[start] = start;
    int current;

    while (!q.isEmpty()){
        current = q.front();
        q.dequeue();
        if (current == goal) {
            int node = current;
            while (node != start) {
                path.push_back(node);
                node = parent[node];
            }
            path.push_back(start);
            std::reverse(path.begin(), path.end());
            break;
        }
        for (int i = 0; i < numVertices; ++i) {
            if (adjacencyMatrix[current][i] != 0 && parent[i] == -1) {
               
                q.enqueue(i);
                parent[i] = current; // Set the parent of the adjacent vertex
            }
        }
    }
    return path;
    
}

std::string MatrixGraph::graphTofile() const {
    //generates string representation of graph
    std::stringstream s;
    s << std::fixed << std::setprecision(6); // Set precision for the entire stream

    // Count the number of edges for the first line of file
    int edgeCount = 0;
    for (int i = 0; i < numVertices; ++i) {
        for (int j = 0; j < numVertices; ++j) {
            if (adjacencyMatrix[i][j] != 0.0f) {
                edgeCount += 1; 
            }
        }
    }

    s << numVertices << " " << edgeCount << "\n";
    //iterate over rows and columns taking the edge's details and saving it to string stream
    for (int i = 0; i < numVertices; ++i) {
        for (int j = 0; j < numVertices; ++j) {
            if (adjacencyMatrix[i][j] != 0) {
                s << (i+1) << " " << (j+1) << " " << adjacencyMatrix[i][j] << "\n";
            }
        }
    }
    return s.str();
} 

std::vector<int> MatrixGraph::getDijkstraPath(int start, int goal){
    std::vector<int> path;
    bool* visited = new bool[numVertices];
    float* distances = new float[numVertices];
    int* previous = new int[numVertices];

    //intialize single source
    for (int i = 0; i < numVertices; ++i) {
        distances[i] = INT_MAX;
        visited[i] = false;
        previous[i] = -1;
    }

    distances[start] = 0;

    //minHeap to store vertices
    MinHeap<MyHeap> minHeap(numVertices);
    minHeap.enqueue({start, 0});

    //dijkstra's algorithm
    while (!minHeap.isEmpty()) {
        int u = minHeap.peek().vertices;//get vertex
        minHeap.dequeue(); //dequeue vertex
        visited[u] = true; //mark as visited
        

        //neighbors of vertex
        for (int v = 0; v < numVertices; ++v) {
            //if there is edge from u to neighbour that is not visited
            if (adjacencyMatrix[u][v] != 0 && !visited[v]) {
                float alternate = distances[u] + adjacencyMatrix[u][v];
                if (alternate < distances[v]) {
                    distances[v] = alternate;
                    previous[v] = u;
                    minHeap.enqueue(MyHeap(v, alternate));

                   
                }
            }
        }
    }
    // Construct the path
    if(previous[goal] != -1){

    // Construct the path
        while (goal != -1) {
            path.push_back(goal);
            goal = previous[goal];
            }
            std::reverse(path.begin(), path.end());
    }
    //clean up mempory for memeory leaks
    delete[] visited;
    delete[] distances;
    delete[] previous;
    return path;
}

    

    
std::vector<std::vector<int>> MatrixGraph::getDijkstraAll(int start){
    //to store all dikjstra paths
    std::vector<std::vector<int>> allPaths(numVertices);
    //iterate over everythign expect start
    for (int goal = 0; goal < numVertices; ++goal) {
        if (goal != start){
            std::vector<int> path = getDijkstraPath(start, goal);
            allPaths[goal] = path;

        }
    }
    return allPaths;

}



