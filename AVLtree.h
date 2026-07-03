#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include <fstream>
#include <string>

// Κλάση για τον κόμβο του AVL δέντρου
class AVLNode
{
public:
    int key; // Τιμή του κόμβου
    AVLNode* left; // Δείκτης στο αριστερό παιδί
    AVLNode* right; // Δείκτης στο δεξί παιδί
    int height; // Ύψος του κόμβου
    AVLNode(int val); // Κατασκευαστής
};

// Κλάση για το AVL δέντρο
class AVLTree
{
    private:
        AVLNode* root; // Ρίζα του δέντρου
        // Υπολογισμός ύψους ενός κόμβου
        int height(AVLNode* node);
        // Υπολογισμός του συντελεστή ισορροπίας
        int getBalance(AVLNode* node);
        // Ενημέρωση ύψους του κόμβου
        void updateHeight(AVLNode* node);
        // Περιστροφή προς τα δεξιά
        AVLNode* rotateRight(AVLNode* y);
        // Περιστροφή προς τα αριστερά
        AVLNode* rotateLeft(AVLNode* x);
        // Εύρεση και εφαρμογή κατάλληλης περιστροφής ανάλογα με την περίπτωση
        AVLNode* rotationCases(AVLNode* node);
        // Εισαγωγή κόμβου στο δέντρο με διατήρηση της ισορροπίας (αναδρομικά)
        AVLNode* insertNode(AVLNode* node, int key);
        // Διαγραφή κόμβου με διατήρηση της ισορροπίας (αναδρομικά)
        AVLNode* deleteNode(AVLNode* node, int key);
        // Εκτύπωση των στοιχείων σε αύξουσα σειρά (in-order traversal)
        void inorderPrint(AVLNode* node);
        // Βοηθητική για την εύρεση του πλήθους των κόμβων
        int countNodes(AVLNode* node);
        // Εναλλακτική in-order συνάρτηση
        void inOrder(AVLNode* node);
       
public:
    // Κατασκευαστής
    AVLTree();
    // Εισαγωγή τιμής στο δέντρο
    void insertNode(int key);
    // Αφαίρεση τιμής από το δέντρο
    void removed(int key);
    // Αναζήτηση τιμής στο δέντρο
    bool searchNode(int key);
    // Εύρεση ελάχιστης τιμής
    int findMinNode();
    // Επιστροφή του αριθμού των κόμβων του δέντρου
    int getTreeSize();
    // Κατασκευή δέντρου από αρχείο
    void buildTree(const std::string& filename);
};

#endif // AVLTREE_H