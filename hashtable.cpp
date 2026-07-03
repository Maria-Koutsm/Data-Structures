#include "hashtable.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

Hashtable::Hashtable()
{
    size=0;
    maxsize=0;
    hashdata=nullptr;//Αρχικοποίηση του πίνακα hashdata σε nullptr
    boolArray=nullptr;//Aρχικοποίηση του πίνακα boolArray σε false
}

Hashtable::~Hashtable()
{
    delete[] hashdata;
    delete[] boolArray;
}
int Hashtable::hash(int key)// Η συνάρτηση κατακερματισμού βάση της οποίας μπαίνουν τα στοιχεία στο Hashtable
{
    return key%maxsize;
}
int Hashtable::getSize()//H  συνάρτηση επιστέφει το πλήθος των στοιχείων του Hashtable
{
    return size;
}
void Hashtable::resizeArray(int*& A,int oldSize,int newSize)//συνάρτηση για την αύξηση του μεγέθους του πίνακα data 
{
    int i;
    int* newA=new int[newSize];// δημιουργεία ενός νέου πίνακα που έχει το διπλ΄΄ασιο μέγεθος απο τον προηγούμενο
    for (i=0;i<oldSize;i++) //Αντιγραγεί τον στοιχείων του παλιού πίνακα στο καινούργιο
    {
        newA[i]=A[i];
    }
    delete[] A; // Διαγραφή παλιού πίνακα
    A=newA; //επιστρέφεται ο νέος πίνακας
}
    

void Hashtable::insert(int number)//συνάρτηση που προσθέτει ένα στοιχείο στο Hashtable
{
    //Αν το στοιχείο υπάρχει ήδη μην το ξαναβάζεις
    if (search(number) == "SUCCESS")
        return;
    if(size+1>maxsize/2)// Έλεγχος αν το πλήθος τον στοιχείων του Hashtable είναι μεγαλύτερο απο το μισό του μεγέθους του πίνακα προκειμένου να διπλασιαστεί το μεγεθός του 
    {
        int oldmaxsize=maxsize;
        bool *oldboolArray;
        oldboolArray=new bool[size];
        int *data;
        data=new int[maxsize];
        for(int i=0;i<maxsize;i++)//Αντιγραφεί του hashdata σε ένα αλλο πίνακα data
        {
            data[i]=hashdata[i];
        }
        delete[] hashdata;
        for(int i=0;i<maxsize;i++)//Αντιγραφεί του πίνακα boolArray σε ένα άλλο πίνακα oldboolArray
        {
            oldboolArray[i]=boolArray[i];
        }
        delete[] boolArray;
        maxsize=maxsize*2;
        hashdata=new int[maxsize];//Δημιουργεί ένα καινούργιο Hashtable με διπλάσιο μέγεθος από το προηγούμενο
        boolArray=new bool[maxsize];//Δημιουργεί ένα καινούργιο boolArray με διπλάσιο μέγεθος από το προηγούμενο
        for(int i=0;i<maxsize;i++)//Αρχικοποιέι τον boolArray σε false και τον καινουργιο Hashtable σε 0
        {
            boolArray[i]=false;
            hashdata[i]=0;
        }
        size=0;//κανω το size 0 αφου το καινούργιο Hashtable είναι άδειο
        for (int i=0;i<oldmaxsize;i++) 
        {
            if (oldboolArray[i])//ελεγχω αν η θεση i του πίνακα oldboolArray είναι 1 προκειμένου να προσθέσω το στοιχείο που είναι αποθηκευμένη σε αυτή στο νεο Hashtable
            {
                insert(data[i]);//βάζει το στοιχείο data[i] στην σωστή του θέση στον καινούργιο Hashtable
                
            }
        }
        delete[] data;
        delete[] oldboolArray;
    }
    
    int address=hash(number);//βρίσκει την διεύθυνση του αριθμού στο Hashtable
    while (boolArray[address]) //ελέγχει αν η διεύθυνση που πρέπει να μπεί το στοιχείο είναι κατειλημμένη και αν είναι το βάζει στην αμέσως επόμενη διαθέσιμη
    {
        address=address+1;
    }
    hashdata[address]=number;// ο αριθμός μπαίνει στην σωστή θέση στο Hashtable
    boolArray[address]=true; // η αντίστοιχει θέση στον παράλληλο πίνακα γίνεται true
    size++;//αυξάνεται το πλήθος των στοιχείων του Hashtable
    
}
void Hashtable::builtHashtable(string filename)
{
    ifstream f;
    f.open(filename,ios::in);//Aνοιγμα τπυ αρχείου για ανάγνωση
    string line;
    
    int count=0;//ο μετρητής μετράει πόσα στοιχεία διαβάστικαν απο το αρχείο
    int sizedata=10;//Αρχικά το μέγεθος του πίνακα που θα μπουν τα στοιχεί απο το αρχείο είναι 10
    int*data=new int[sizedata];
    size=0;//το πλήθος των στοιχείων του Hashtable
        
    while(getline(f,line)) //Βάζω τους αριθμούς του αρχείου σε έναν πίνακα 
    {
        int num;
        num=stoi(line); //κανει το line ακέραιο αριθμό
        if(count==sizedata)//Αν το πλήθος των αριθμών που βρ΄σκονται στο αρχείο γίνουν ίσοι με το μέγεθος του πίνακα το μέγεθος του πίνακα διπλασιάζεται 
        {
            resizeArray(data,count,count*2);
            sizedata=sizedata*2;
        }
        data[count]=num;
        count++;
    }
        maxsize=2*count;
        hashdata=new int [maxsize];//δημιουργώ τον Hashtable με μεγεθος διπλάσιο απο τα στοιχεία που διάβασα από το αρχείο
        boolArray=new bool[maxsize];//δημιουργώ έναν παράλληλο πίνακα με τον hashtable ο οποίος ελέγχει αν έχει προστεθεί ένα στοιχείο στην αντίστοιχει θέση του hashtable
        
        for(int i=0;i<maxsize;i++)
        {
            boolArray[i]=false;//αρχικοποιώ όλα τα στοιχεία του πίνακα σε false
        }
        
        for(int i=0;i<count;i++)
        {
            insert(data[i]);//προσθέτω τα στοιχεία στον Hashtable
        }

        delete[] data;
    
    f.close();
}

string Hashtable::search(int number)
{
    int address=hash(number);//βρίσκω την διεύθυνση του στοιχείου που ψαχνω στο Hashtable 
    int i=0;
    while(boolArray[address] && i<maxsize)//όσο η διεύθυνση είναι κατειλημμένη και δεν έχω ελέγξει όλο τον πινακα 
    {
        if(hashdata[address]==number)//Ελεγχος για το αν υπάρχει το στοιχείο 
        {
            return "SUCCESS";
        }
        address=address+1;//παω σε άλλη διεύθυνσει για να ελεγξω τις συγκρούσεις
        i++;
    }
 
     return "FAILURE";

}