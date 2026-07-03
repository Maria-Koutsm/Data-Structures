#include "maxHeap.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

MaxHeap::MaxHeap()
{
    data=new int[10]; //δημιουργεία ενός δυναμικού πίνακα data που θα αναπαριστά την δομή MinHeap
    maxsize=10; // Αρχικοποίησει του μεγέθους του πίνακα στο 10
    size=0; //Αρχικοποιησει του πλήθους των στοιχείων του max Heap στο 0
}

MaxHeap::~MaxHeap()
{
    delete[] data;
}
int* MaxHeap::resizeArray(int* A,int oldSize,int newSize)//συνάρτηση για την αύξηση αλλαγή του μεγέθους του πίνακα data 
{
    int i;
    int* newA=new int[newSize];// δημιουργεία ενός νέου πίνακα που έχει το διπλ΄΄ασιο μέγεθος απο τον προηγούμενο
    for (i=0;i<oldSize;i++) //Αντιγραγεί τον στοιχείων του παλιού πίνακα στο καινούργιο
    {
        newA[i]=A[i];
    }
    delete[] A; // Διαγραφή παλιού πίνακα
    return newA; //επιστρέφεται ο νέος πίνακας
}
void MaxHeap::swap(int& a,int& b)
{
    int temp=a;
    a=b;
    b=temp;
}
void MaxHeap::heapify(int A[],int n,int i) //Συνάρτηση που βάζει τα στοιχεία με τη σωστή θέση στο max Heap
{
    int biggest=i;
    int left=2*i+1; // αριστερό παιδί
    int right=2*i+2; // δεξί παιδί

    if (left<n && A[left]>A[biggest])
        biggest=left;
    if (right<n && A[right]>A[biggest])
        biggest=right;

    if (biggest!=i) 
    {
        swap(A[i],A[biggest]);
        heapify(A,n,biggest);
    }
}

void MaxHeap::buildHeap(string filename)
{
    ifstream f;
    f.open(filename,ios::in);//Ανοιγμα του αρχείου για ανάγνωση
    string line;

    while(getline(f,line)) //Βάζω τους αριθμούς του αρχείου σε έναν πίνακα
        {
        if(size==maxsize) //Αν ο πίνακας έχει γενίσει δημιουργώ ένα καινούργιο με το διπλάσιο μέγεθος
        {
            data=resizeArray(data,size,size*2);
            maxsize=2*maxsize; 
        }
        int num;
        num=stoi(line);//Μετατροπή της συμβολοσειράς σε αριθμό
        data[size]=num;
        size++;
            //Αλλάζω θέση τα στοιχεία ετσι ώστε να υλοποιούν την δομή του MaxHeap
        for (int i=(size/2)-1;i>=0;i--)
            heapify(data,size,i);
        }
    f.close();
}

int MaxHeap::getSize() //Επιστέφει το πλήθος των στοιχείων του max Heap 
{
    return size;
}

int MaxHeap::findMaxHeap()//Επιστέφει το μεγαλύτερο στοιχείο στο max Heap το οποίο βρίσκεται στην πρώτη θέση
{
    return data[0];
}

void MaxHeap::deleteMaxHeap()//Διαγράφει το μεγαλύτερο στοιχείο απο το max Heap
{
    data[0]=data[size-1];//Βάζω στη θέση της ρίζα το τελευταίο στοιχείο
    size--;//Μείνω το πλήθος των στοιχείων του max Heap
    heapify(data, size, 0);//Βάζω το στοιχείο της ρίζας στην σωστή του θέση στο max Heap
    
}

void MaxHeap::insertMaxHeap(int num)
{
    if(size==maxsize)//Αν ο πίνακας έχει γεμίσει δημιουργώ ένα καινούργιο με το διπλάσιο μέγεθος 
    {
        data=resizeArray(data,maxsize,2*maxsize);
        maxsize=2*size;
    }
    int i=size;
    data[size]=num;//Βαζω το καινούργιο στοιχείο στο τέλος του πίνακα
    size++;
    //βάζω το στοιχείο στη σωστή του θέση στο max Heap 
    while(i!=0 && data[(i-1)/2] < data[i])
    {
        swap(data[i],data[(i-1)/2]);
        i=(i-1)/2;
    }   
}
