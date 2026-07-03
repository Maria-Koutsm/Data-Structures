#ifndef MINHEAP_H
#define MINHEAP_H
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class MinHeap{
private:
    int* data; // ο αρχικός πίνακας του min Heap
    int size; // ο αριθμός των στοιχείων του min Heap
    int maxsize; // ο μέγιστος αριθμός στοιχείων του min Heap
    int* resizeArray(int* A,int oldSize,int newSize); //συνάρτηση για την αύξηση του μεγέθους του πίνακα data 
    void swap(int& a,int& b); //συνάρτηση για την αντιμετάθεση της θέσης δύο στοιχείων
    void heapify(int A[],int n,int i); //η συνάρτηση που βάζει τα στοιχεία με τη σωστή θέση στο min Heap.
public:
    MinHeap();
    ~MinHeap();
    void buildHeap(string filename); // Συνάρτηση για την δημιουργεία του min Heap
    int getSize(); // Συνάρτηση που επιστρέφει το πλήθος τω στοιχείων του min Heap
    int findMinHeap(); // Συνάρτηση που βρίσκει το μικρότερο στοιχείο του min Heap 
    void deleteMinHeap(); //Συνάρτηση που διαγράφει το μικρότερο στοιχείο του min Heap
    void insertMinHeap(int num); //Συνάρτηση που προσθέτει ένα στοιχείο στο min Heap
};



#endif