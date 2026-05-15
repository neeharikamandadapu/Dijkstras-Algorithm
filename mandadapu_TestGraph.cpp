/*
Author: Neeharika Mandadapu
Class: Selgrad 310 MW 4:30 - 5:45pm 
Date: April 05 2024
decription: Prints the User interface for implementing the graph and switches between cases while calling the required methods from matrix graph;
*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <climits>
#include "MatrixGraph_mandadapu.h" 

//methods kept out of main to have a clear code file
//print menu options
void printMenu(){
    std::cout << "Welcome to the Graph tester!" << std::endl;
    std::cout << "1) Print the graph" << std::endl;
    std::cout << "2) Find a BFS path" << std::endl;
    std::cout << "3) Find a Single Dijkstra Path" << std::endl;
    std::cout << "4) Find all Dijkstra Paths from a start" << std::endl;
    std::cout << "5) Start a file" << std::endl;
    std::cout << "6) Add a BFS path to the file" << std::endl;
    std::cout << "7) Add single Dijkstra Path to file" << std::endl;
    std::cout << "8) Add all Dijkstra Paths from a start" << std::endl;
    std::cout << "0) Quit" << std::endl;
}

void printGraph(const MatrixGraph& graph) { //calls to string method to print the graph in required format
    std::cout << graph.toString();
}

void findPath(MatrixGraph& graph) { 
    //asks user for vertices to find a path between them and prints it out along with total cost by iterating ober the pathfrom BFS method 
    int start, goal;
    std::cin >> start >> goal;

    if (graph.pathExists(start-1, goal-1)){ //if path exists get it with BFS method 
        std::vector<int> path = graph.getBFSPath(start-1, goal-1);
        std::cout << "BFS path from " << start << " to " << goal << " is:" << std::endl;
        std::cout << "[" << std::setw(2) << start << ":  0.00]";
        float totalCost = 0.0; 

        //iterate over each vertice in path and calculate edge weight between current and next vertex
        for (size_t i = 0; i < path.size() - 1; ++i) {
            float edgeWeight = graph.getEdgeWeight(path[i], path[i+1]);
            totalCost += edgeWeight; //add to totalcost
            std::cout << "==>[" << std::setw(2)<< path[i+1] + 1 << ":" << std::fixed << std::setprecision(2) << std::setw(6) << totalCost << "]" ;
            }
            std::cout << std::endl;
        }
        else {
            std::cout << "No BFS path from " << start << " to " << goal << "." << std::endl;
        }
}

void singleDijkstra(MatrixGraph& graph) {
    //user input
    int start, goal;
    std::cin >> start >> goal;
    std::vector<int> path = graph.getDijkstraPath(start - 1, goal - 1);

    //check if path empty
    if (path.empty()) {
        std::cout << "No DIJKSTRA path from " << start << " to " << goal << "." << std::endl;
    } else {
        std::cout << "DIJKSTRA path from " << start << " to " << goal << " is:" << std::endl;
        std::cout << "[" << std::setw(2) << start << ":  0.00]";
        float totalCost = 0.0f;

        // Iterate over each vertice in path and calculate edge weight between current and next vertex
        for (size_t i = 0; i < path.size() - 1; ++i) {
            //std::cout << "loop1" << std::endl;
            if (i + 1 < path.size()) { // Check if i+1 is within bounds
                //std::cout << "loop2" << std::endl;
                float edgeWeight = graph.getEdgeWeight(path[i], path[i+1]);
                totalCost += edgeWeight; // Add to total cost
                std::cout << "==>[" << std::setw(2)<< path[i+1] + 1 << ":" << std::fixed << std::setprecision(2) << std::setw(6) << totalCost << "]";
            }
        }
        std::cout << std::endl;
    }
}

void allDijkstra(MatrixGraph& graph) {
    int start;
    std::cin >> start;
    std::vector<std::vector<int>> paths = graph.getDijkstraAll(start - 1);

    for (size_t i = 0; i < paths.size(); ++i) {
        if (i != start - 1) { // to print Dijkstra Paths start as msg and to skip start vertex 
            std::vector<int>& path = paths[i];
            std::cout << std::setw(3) << "Path to " << i + 1 << ":" << std::setw(2);

            //almost same method as before
            if (path.empty()) {
                std::cout << " No DIJKSTRA path from " << start << " to " << i + 1 << std::endl;
            } else {
                float totalCost = 0.0f;
                std::cout << "[" << std::setw(2) << start << ":  0.00]";
                    
                for (size_t j = 0; j < path.size() - 1; ++j) {
                    float edgeWeight = graph.getEdgeWeight(path[j], path[j+1]);
                    totalCost += edgeWeight; // Add to total cost
                    std::cout << "==>[" << std::setw(2) << path[j+1] + 1 << ":" << std::fixed << std::setprecision(2) << std::setw(6) << totalCost << "]";
                }
                std::cout << std::endl;
            }
        }else{
        std::cout << "DIJKSTRA Paths start at Vertex " << start << std::endl;
        }
    }
}


int main(int argc, char* argv[]) {
    //reading from command line and assigning arguments numbers to determined if directed/undirected/weighted/unweigthed and the file to read graph from
    //implmenting the switch and calling above methods to implemnt user interface
    if (argc < 3 || argc > 4){
        std::cerr << "Usage: " << argv[0] << " {-u|-w} <file> [-ud]" << std::endl;
        return 1;
    }

    //check from command line if program must be run weighted or unweighted
    bool weighted = false;
    if(std::string(argv[1])== "-u"){
         weighted = false;
    } else if (std::string(argv[1]) == "-w"){
         weighted = true;
    } else{
        std::cerr << "Invalid option: " << argv[1] << std::endl;
        return 1;
    }

    //read filename
    std::string filename = argv[2]; 
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file " << filename << std::endl;
        return 1;
    }

    //check if directed or undirected
    bool directed = true; 
    if (argc == 4 && std::string(argv[3]) == "-ud"){
        directed = false;
    }
    
    //making the graph
    int numVertices, numEdges;
    file >> numVertices >> numEdges;
    //std::cout << numVertices  << " " << numEdges << std::cout;

    
    MatrixGraph graph(numVertices, directed);
    int v1, v2;
    float weight;

    //check if weighted and addEdge
    for (int i =0; i < numEdges; ++i){
        file >> v1 >> v2;
       // std::cout << v1 << " " << v2 <<" ";
    
        
        if (weighted) {
            file >> weight;
            //std::cout << weight <<std::endl;
            graph.addEdge(v1 - 1, v2 - 1, weight);
        } else {
            graph.addEdge(v1 - 1, v2 - 1);
        }
    }
    file.close();
    
    //some initalizations for methods implemented inside switch case because I needed them to be inside main 
    std::string Outputfilename = "";
    std::ofstream Outfile;
    std::stringstream out; //i am a waste fellow
    std::vector<int> dijpath;
    std::vector<std::vector<int>> allpaths;

    try {
        int choice;
        do {
            printMenu();
            std::cin >> choice;

            switch (choice) {
                case 1:
                    printGraph(graph);
                    break;
                case 2:
                    findPath(graph);
                    break;     
                case 3:
                    singleDijkstra(graph);
                    break; 
                case 4:
                    allDijkstra(graph);
                    break;
                case 5:
                //starting a file and printing same as inputfile
                    std::cin >> Outputfilename;
                    Outfile.open(Outputfilename);
                    if (!Outfile.is_open()) {
                        std::cerr << "Error: Unable to create file " << Outputfilename << std::endl;
                        break;
                    }
                    Outfile << graph.graphTofile();
                    Outfile.close();
                    break;
                case 6:
                 //AddBFSPathToFile
                    if (Outputfilename == ""){//check if file has been started using case 3
                    std::cout << "No file has been created yet." << std::endl;
                    break;
                    }

                    Outfile.open(Outputfilename);
                    if (!Outfile.is_open()) {
                        std::cerr << "Error: Unable to open file " <<  Outputfilename << std::endl;
                    break;
                    }
                    //asks for 2 intergers and if path exists between them uses almost the same method as findPath to add it the file instead of printing it out
                    //uses stringstream to write to file
                    int start, goal;
                    std::cin >> start >> goal;
                    if (graph.pathExists(start-1, goal-1)){
                        std::vector<int> path = graph.getBFSPath(start-1, goal-1);
                        out << "BFS path from " << start << " to " << goal << " is:" << std::endl;
                        out << "[" << std::setw(2) << start << ":  0.00]";
        
                        float totalCost = 0.0; 
                        for (size_t i = 0; i < path.size() - 1; ++i) {
                            float edgeWeight = graph.getEdgeWeight(path[i], path[i+1]);
                            totalCost += edgeWeight;
                            out << "==>[ " << path[i+1] + 1 << ":" << std::fixed << std::setprecision(2) << std::setw(6) << totalCost << "]";
                        }
                        out << std::endl;
                    }
                    else {
                        out << "No BFS path from " << start << " to " << goal << "." << std::endl;
                        }

                        Outfile << graph.graphTofile() << out.str();
                        Outfile.close();
                    
                    break;
                    
                case 7:
                //Add single Dijkstra
                    if (Outputfilename == ""){
                    std::cout << "No file has been created yet." << std::endl;
                    break;
                    }

                    Outfile.open(Outputfilename);
                    if (!Outfile.is_open()) {
                        std::cerr << "Error: Unable to open file " <<  Outputfilename << std::endl;
                    break;
                    }
                    std::cin >> start >> goal;
                    dijpath = graph.getDijkstraPath(start - 1, goal - 1);
                    if (dijpath.empty()) {
                        out << "No DIJKSTRA path from " << start << " to " << goal << "." << std::endl;
                    } else {
                        out << "DIJKSTRA path from " << start << " to " << goal << " is:" << std::endl;
                        out << "[" << std::setw(2) << start << ":  0.00]";
                        float totalCost = 0.0f;

                        // Iterate over each vertice in path and calculate edge weight between current and next vertex
                        for (size_t i = 0; i < dijpath.size() - 1; ++i) {
                            //std::cout << "loop1" << std::endl;
                            if (i + 1 < dijpath.size()) { // Check if i+1 is within bounds
                                //std::cout << "loop2" << std::endl;
                                float edgeWeight = graph.getEdgeWeight(dijpath[i], dijpath[i+1]);
                                totalCost += edgeWeight; // Add to total cost
                                out << "==>[" << std::setw(2)<< dijpath[i+1] + 1 << ":" << std::fixed << std::setprecision(2) << std::setw(6) << totalCost << "]";
                            }
                        }
                        out << std::endl;
                        
                    }
                    Outfile << graph.graphTofile() << out.str();
                    Outfile.close();

                    break;
                case 8:
                //Add allDijkstra
                    if (Outputfilename == ""){//check if file has been started using case 3
                        std::cout << "No file has been created yet." << std::endl;
                        break;
                        }

                        Outfile.open(Outputfilename);
                        if (!Outfile.is_open()) {
                            std::cerr << "Error: Unable to open file " <<  Outputfilename << std::endl;
                        break;
                    }
                    
                    std::cin >> start;
                    allpaths = graph.getDijkstraAll(start - 1);

                    for (size_t i = 0; i < allpaths.size(); ++i) {
                        if (i != start - 1) { // Skip the start vertex
                            std::vector<int>& path = allpaths[i];
                            out << std::setw(3) << "Path to " << i + 1 << ":" << std::setw(2);

                            if (path.empty()) {
                                out << " No DIJKSTRA path from " << start << " to " << i + 1 << std::endl;
                            } else {
                                float totalCost = 0.0f;
                                out << "[" << std::setw(2) << start << ":  0.00]";
                                    
                                for (size_t j = 0; j < path.size() - 1; ++j) {
                                    float edgeWeight = graph.getEdgeWeight(path[j], path[j+1]);
                                    totalCost += edgeWeight; // Add to total cost
                                    out << "==>[" << std::setw(2) << path[j+1] + 1 << ":" << std::fixed << std::setprecision(2) << std::setw(6) << totalCost << "]";
                                }
                                out << std::endl;
                            }
                        }else{
                        out << "DIJKSTRA Paths start at Vertex " << start << std::endl;
                        }
                        Outfile << graph.graphTofile() << out.str();
                        Outfile.close();
                    }
                    break;
                case 1111:
                    break;
                case 9999:
                    graph.printRaw();
                    break;
                case 0:
                    break;
                
                default:
                    std::cout << "Invalid choice. Please try again." << std::endl;
            }
        } while (choice != 0);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
};