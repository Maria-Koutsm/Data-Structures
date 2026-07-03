#include "minHeap.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

MinHeap::MinHeap()
{
    data=new int[10]; //δημιουργεία ενός δυναμικού πίνακα data που θα αναπαριστά την δομή MinHeap
    maxsize=10; // Αρχικοποίησει του μεγέθους του πίνακα στο 10
    size=0; // Αρχικοποιώ το πλήθος των στοιχείων του minHeap στο 0
}

MinHeap::~MinHeap()
{
    delete[] data;
}

int* MinHeap::resizeArray(int* A,int oldSize,int newSize)//συνάρτηση για την αλλαγή του μεγέθους του πίνακα data 
{
    int i;
    int* newA=new int[newSize];//Δημιουργεία ενός νέου πίνακα με το διπλάσιο μέγεθος
    for (i=0;i<oldSize;i++)//Αντιγραφή των στοιχείων του παλιού πίνακα στο νέο 
    {
        newA[i]=A[i];
    }
    delete[] A; // Διαγραφή παλιού πίνακα
    return newA; //επιστροφή του νέου πίνακα
}
void MinHeap::swap(int& a,int& b)//Συνάστηση για την αντιμετάθεση δύο στοιχείων 
{
    int temp=a;
    a=b;
    b=temp;
}
void MinHeap::heapify(int A[],int n,int i) // Συνάστηση που βάζει τα στοιχεία με τη σωστή θέση στο min Heap
{
    int smallest=i;
    int left=2*i+1; // αριστερό παιδί
    int right=2*i+2; // δεξί παιδί
    
    if (left<n && A[left]<A[smallest])
        smallest=left;
    if (right<n && A[right]<A[smallest])
        smallest=right;
    
    if (smallest!=i) 
    {
        swap(A[i],A[smallest]);
        heapify(A,n,smallest);
    }
}
void MinHeap::buildHeap(string filename)
{
    ifstream f;
    f.open(filename,ios::in);//Ανοιγμα του αρχείου για ανάγνωση
    string line;

        //Βάζω τους αριθμούς του αρχείου σε έναν πίνακα
    while(getline(f,line)) 
    {
        if(size==maxsize)//Αν ο πίνακας έχει γενίσει δημιουργώ ένα καινούργιο με το διπλάσιο μέγεθος  
        {
            data=resizeArray(data,size,size*2);
            maxsize=2*maxsize;
        }
        int num;
        num=stoi(line);//Μετατροπή της συμβολοσειράς σε αριθμό
        data[size]=num;
        size++;
    }
        //Αλλάζω θέση τα στοιχεία ετσι ώστε να υλοποιούν την δομή του MinHeap
    for (int i=(size/2)-1;i>=0;i--)
        heapify(data,size,i);
        
    f.close();
}

int MinHeap::getSize()//Επιστέφει το πλήθος των στοιχείων του minHeap 
{
    return size;
}

int MinHeap::findMinHeap()//Επιστέφει το μικρότερο στοιχείο στο min Heap το οποίο βρίσκεται στην πρώτη θέση
{
    return data[0];
}

void MinHeap::deleteMinHeap()//Διαγράφει το μικρότερο στοιχείο απο το minHeap
{
    data[0]=data[size-1];//Βάζω στη θέση της ρίζας το τελευταίο στοιχείο 
    size--; //Μείνω το πλήθος των στοιχείων του  minHeap
    
    
    heapify(data,size,0); //Βάζω το στοιχείο της ρίζας στην σωστή του θέση στο minHeap
    
}
void MinHeap::insertMinHeap(int num)
{
    if(size==maxsize)//Αν ο πίνακας έχει γεμίσει δημιουργώ ένα καινούργιο με το διπλάσιο μέγεθος  
    {
        data=resizeArray(data,maxsize,2*maxsize);
        maxsize=2*size;
    }
    int i=size;
    data[size]=num;//Βαζω το καινούργιο στοιχείο στο τέλος του πίνακα
    size++;
    //βάζω το στοιχείο στη σωστή του θέση στο min Heap
    while(i!=0 && data[(i-1)/2]>data[i]) 
    {
        swap(data[i],data[(i-1)/2]);
        i=(i-1)/2;
    }
  
}
