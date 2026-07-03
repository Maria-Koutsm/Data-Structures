#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <chrono>

#include "minHeap.h"
#include "maxHeap.h"
#include "AVLtree.h"
#include "hashtable.h"
#include "Graph.h"

using namespace std;
int main()
{
    clock_t t; // Ορισμός αντικειμένου χρόνου 
    // Ορισμός αντικειμένων κλάσεων
    MinHeap minHeap; 
    MaxHeap maxHeap;
    AVLTree avltree;
    Hashtable hashtable;
    Graph graph;
    
    ifstream input("commants.txt"); // Άνοιγμα αρχείου για δίαβασμα
    ofstream output("output.txt"); // Άνοιγμα αρχείου για εγγραφή
    string line;
    if (!output.is_open()) { // Έλεγχος επιτυχίας ανοίγματος αρχείου output.txt
        output<<"Could not open output file"<<endl;
        return 1;
    }
    if (!input.is_open()) // Έλεγχος επιτυχίας ανοίγματος αρχείου input.txt
    { 
        output<<"Could not open file"<<endl; 
        return 1;
    } 
    
    else
    {
        while(getline(input,line)) //Ελέγχει αν δεν έχει φτάσει στο τέλος του αρχείου
        {
            stringstream word(line); // Παίρνει τις λέξεις απο την γραμμή
            string command,structure,filename,number,number1,number2;
             
            word>>command>>structure; // Παίρνει την πρώτη και την δεύτερη λέξη απο το αρχείο
            // Ελέγχει με ποια εντολή αντιστοιχεί η πρώτη λέξη και εκτελεί την ανάλογη περίπτωση 
            if(command =="BUILD") 
            {
                t=clock(); // Έναρξη μέτρησης χρόνου
                word>>filename; // Παίρνει την τρίτη λέξη απο το αρχείο 
                // Ελέγχει σε ποια δομή αντιστοιχεί η δεύτερη λέξη και εκτελεί την ανάλογη περίπτωση
                if(structure=="MINHEAP") 
                {
                    minHeap.buildHeap(filename); // Η τρίτη λέξη μπαίνει ως όρισμα της συνάρτησης
                    output<<"The build was executed on the Min Heap."<<endl; // Εκτυπώνεται το ανάλογο μήνυμα
                } 
                else if (structure=="MAXHEAP")
                {
                    maxHeap.buildHeap(filename);
                    output<<"The build was executed on the Max Heap."<<endl;
                    
                }
                else if (structure=="AVLTREE")
                {
                    avltree.buildTree(filename);
                    output<<"The build was executed on the AVL. "<<endl;
                    
                 }
                 else if (structure=="GRAPH")
                 {
                    graph.buildGraph(filename);
                    output<<"The build was executed on the graph. "<<endl;
                    
                    
                 }
                 else if(structure=="HASHTABLE")
                 {
                    hashtable.builtHashtable(filename);
                    output<<"The build was executed on the hashtable."<<endl;
                    
                 }
                 t=clock()-t; // Τέλος μέτρησης χρόνου
                 output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if (command=="DELETEMIN")
            {
                    t=clock();
                    if(structure=="MINHEAP")
                    {
                        minHeap.deleteMinHeap();
                        output<<"The delete was executed on the Min Heap."<<endl;
                    }
                    t=clock()-t;
                    output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="DELETEMAX")
            {
                t=clock();
                if(structure=="MAXHEAP")
                {
                        maxHeap.deleteMaxHeap();
                        output<<"The delete was executed on the Max Heap."<<endl;
                        
                }
                t=clock()-t;
                 output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="DELETE")
            {
                t=clock();
                 if(structure=="AVLTREE")
                 {
                    word>>number;
                    int num=stoi(number);
                    
                    output<<"The delete was executed on the AVL. "<<endl;
                    avltree.removed(num);
                 }
                 else if(structure=="GRAPH")
                 {
                    word >> number1 >> number2;
                    int num1=stoi(number1);
                    int num2=stoi(number2);
                    graph.deleteEdge(num1, num2);
                    output<<"The delete was executed on the Graph."<<endl;
                }
                t=clock()-t;
                output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="INSERT")
            {
                    t=clock();
                    word>>number;
                    int num=stoi(number);
                    if(structure=="MINHEAP")
                    {
                        minHeap.insertMinHeap(num);
                        output<<"The insert was executed on the Min Heap."<<endl;
                        
                    }
                    else if(structure=="MAXHEAP")
                    {
                        maxHeap.insertMaxHeap(num);
                        output<<"The insert was executed on the Max Heap."<<endl;
                    }
                    else if(structure=="AVLTREE")
                    {
                        avltree.insertNode(num);
                        output<<"The insert was executed on the AVL tree."<<endl;
                        
                    }
                    else if(structure=="HASHTABLE")
                    {
                        hashtable.insert(num);
                        output<<"The insert was executed on the hashtable."<<endl;
                        
                    }
                    else if(structure=="GRAPH"){
                        word >> number1 >> number2;
                        int v = stoi(number1);
                        int w = stoi(number2);
                        graph.insertEdge(num, v, w);
                        output<<"The insert was executed on the graph."<<endl;
                    }

                    t=clock()-t;
                    output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="GETSIZE")
            {
                t=clock();
                if(structure=="MINHEAP")
                    output << "Minheap size: "<<minHeap.getSize()<< endl;
                else if(structure=="MAXHEAP")
                    output << "Maxheap size: "<<maxHeap.getSize()<< endl;
                else if(structure=="AVLTREE")
                    output << "Tree size: "<<avltree.getTreeSize()<< endl;
                else if(structure=="HASHTABLE")
                    output << "hashtable size: "<<hashtable.getSize()<< endl;
                else if(structure=="GRAPH")
                {
                    int numberofEdges=0;
                    int numberofVertices=0;
                    graph.getGraphSize(numberofEdges, numberofVertices);
                    output << "Graph number of Vertices: "<< numberofVertices << endl;
                    output<< "Graph number of Edges: "<< numberofEdges << endl;
                } 
                t=clock()-t;
                output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="FINDMIN")
            {
                t=clock();
                 if(structure=="MINHEAP")
                    output<<"Min: "<<minHeap.findMinHeap()<<endl;
                else if(structure=="AVLTREE")
                    output<<"FINDMIN: "<<avltree.findMinNode()<<endl;
                t=clock()-t;
                output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="FINDMAX")
            {
                t=clock();
                if(structure=="MAXHEAP")
                    output<<"Max: "<<maxHeap.findMaxHeap()<<endl;
                t=clock()-t;
                output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="SEARCH")
            {
                t=clock();
                word>>number;
                int num=stoi(number);

                if(structure=="AVLTREE")
                {
                    if (avltree.searchNode(num)) output<<"SUCCESS"<<endl;
                    else output<<"FAILURE"<<endl;
                }
                else if(structure=="HASHTABLE")
                {
                    output<<hashtable.search(num)<<endl;
                }
                t=clock()-t;
                output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="COMPUTESHORTESTPATH")
            {
                t=clock();
                word>>number1>>number2;
                int num1=stoi(number1);
                int num2=stoi(number2);
                if(structure=="GRAPH") graph.computeShortestPath(num1, num2, output);
                
                t=clock()-t;
                output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="COMPUTESPANNINGTREE")
            {
                t=clock();
                int CST=graph.computeSpanningTree();
                if(structure=="GRAPH"){
                    if (CST==-1) output << "DISCONNECTED" << endl;
                    else output <<"Spanning Tree:"<< CST << endl;
                    
                } 
                t=clock()-t;
                 output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
            else if(command=="FINDCONNECTEDCOMPONENTS")
            {
                t=clock();
                if(structure=="GRAPH") output <<"Connected components:"<< graph.findConnectedComponents() << endl;
                t=clock()-t;
                 output<<"Time: "<<(double)t/CLOCKS_PER_SEC<<" sec"<<endl;
            }
        }
       
    }
     input.close(); // Κλείσιμο αρχείου
     output.close(); // Κλείσιμο αρχείου
     return 0;
  }