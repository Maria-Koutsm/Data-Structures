#ifndef MAXHEAP_H
#define MAXHEAP_H
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class MaxHeap{
private:
    int* data;// ο πίνακας του max Heap
    int size;// το πλήθος των στοιχείων του max Heap
    int maxsize; // ο μέγιστος αριθμός στοιχείων του max Heap
    int* resizeArray(int* A, int oldSize, int newSize); // συνάσρτηση για την αύξηση του μεγέθους του πίνακα data
    void swap(int& a,int& b);  //συνάρτηση για την αντιμετάθεση της θέσης δύο στοιχείων
    void heapify(int A[], int n, int i); //η συνάρτηση που βάζει τα στοιχεία με τη σωστή σειρά έτσι ώστε να υλοποιήται το max Heap.
public:
    MaxHeap();
    ~MaxHeap();
    void buildHeap(string filename); // συνάρτηση που δημιουργεί το max Heap  
    int getSize();// συνάρτηση που επιστρέφει το πλήθος των στοιχείων του max Heap
    int findMaxHeap();// συνάρτηση που βρίσκει το μεγαλύτερο στοιχείο του max Heap
    void deleteMaxHeap(); //συνάρτηση που διαγράφει το μεγαλύτερο στοιχείο του max Heap
    void insertMaxHeap(int num);// συνάρτηση που προσθέτει ένα στοιχείο στο max Heap
};



#endif