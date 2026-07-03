#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Hashtable{
private:
    int size;//τα στοιχεία hashtable
    int maxsize;// το μέγεθος του hashtable
    int *hashdata;//πινακας hashtable
    bool *boolArray;//πίνακας με τον οποίο ελέγχω αν έχει προστεθεί ένα στοιχείο στον hashtablehashtable
    int hash(int key);//Συνάρτηση που τοποθετεί τα στοιχεία στον hashtable
    void resizeArray(int*& A,int oldSize,int newSize);//Συνάσρτηση που διπλασιάζει το μέγεθος του πίνακα 
public:
    Hashtable();
    ~Hashtable();
    void builtHashtable(string filename);// Συνάρτηση για την δημιουργεία του hashtable
    int getSize(); //Συνάρτηση που επιστρέφει το πλήθος τω στοιχείων του hashtable
    void insert(int number);//Συνάρτηση που προσθέτει ένα στοιχείο στο hashtable
    string search(int number);//Συνάρτηση που αναζητά ε΄ναν αριθμό στο hashtable

    
};

#endif