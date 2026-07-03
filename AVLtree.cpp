#include "AVLtree.h"

using namespace std;


// Κατασκευάζει έναν κόμβο AVL δέντρου με δεδομένο ακέραιο κλειδί
AVLNode::AVLNode(int val)
{
    key=val;       // Ορίζει το κλειδί του κόμβου
    left=nullptr;  // Το αριστερό παιδί αρχικά δεν υπάρχει
    right=nullptr; // Το δεξί παιδί αρχικά δεν υπάρχει
    height=1;     // Το ύψος είναι 1 επειδή υπάρχει το φύλλο κόμβος
}

// Κατασκευάζει ένα κενό AVL δέντρο (χωρίς κόμβους)
AVLTree::AVLTree()
{
    root=nullptr;  // Η ρίζα του δέντρου αρχικά είναι κενή
}

// Δημιουργεί το AVL δέντρο διαβάζοντας ακέραιες τιμές από αρχείο (κάθε γραμμή = 1 αριθμός)
void AVLTree::buildTree(const string& filename)
{
    ifstream f(filename);  // Άνοιγμα αρχείου για ανάγνωση
    string line;  // Για να διαβάζουμε κάθε γραμμή
    int count = 0;   // Μετρητής στοιχείων που εισήχθησαν

    // Διαβάζει το αρχείο γραμμή-γραμμή
    while (getline(f, line))
    {
        int num = stoi(line); // Μετατρέπει το string σε ακέραιο
        insertNode(num); // Εισάγει τον αριθμό στο δέντρο
        count++; // Αυξάνει το μετρητή
    }
    f.close();  // Κλείνει το αρχείο
}

// Επιστρέφει το ύψος ενός κόμβου. Αν είναι null, επιστρέφει 0.
int AVLTree::height(AVLNode* node)
{
    if (node==nullptr)
    {
        return 0;
    }
    return node->height;
}

// Υπολογίζει τη διαφορά ύψους αριστερού - δεξιού υποδέντρου για έναν κόμβο
int AVLTree::getBalance(AVLNode* node)
{
    if(node==nullptr)
    {
        return 0;
    }
    else
    {
       return height(node->left)-height(node->right);
    }
}

// Ενημερώνει το ύψος ενός κόμβου με βάση τα υποδέντρα του
void AVLTree::updateHeight(AVLNode* node)
{
    int leftHeight=height(node->left);   // Ύψος αριστερού υποδέντρου
    int rightHeight=height(node->right); // Ύψος δεξιού υποδέντρου
    // Το νέο ύψος είναι 1 + το μέγιστο από τα δύο ύψη παιδιών
    if(leftHeight>rightHeight)
    {
        node->height=1+leftHeight;
    }
    else
    {
        node->height=1+rightHeight;  
    }
}

// Περιστροφή δεξιά (περίπτωση LL)
AVLNode* AVLTree::rotateRight(AVLNode* y)
{
    AVLNode* x=y->left; // Το νέο ριζικό στοιχείο (παιδί του y)
    AVLNode* temp=x->right; // Το δεξί παιδί του x θα γίνει το αριστερό του y
    x->right=y; // Το y γίνεται δεξί παιδί του x
    y->left=temp;   // Το T2 γίνεται αριστερό παιδί του y
    updateHeight(y); // Ενημέρωση ύψους του y (τώρα πιο κάτω)
    updateHeight(x); // Ενημέρωση ύψους του x (νέα ρίζα)
    return x; // Επιστρέφει τον νέο κόμβο-ρίζα του υποδέντρου
}
// Περιστροφή αριστερά (περίπτωση RR)
AVLNode* AVLTree::rotateLeft(AVLNode* x)
{
    AVLNode* y=x->right; // Το νέο ριζικό στοιχείο (παιδί του x)
    AVLNode* temp=y->left;  // Το αριστερό παιδί του y θα γίνει το δεξί του x
    y->left=x;  // Το x γίνεται αριστερό παιδί του y
    x->right=temp;  // Το T2 γίνεται δεξί παιδί του x
    updateHeight(x); // Ενημέρωση ύψους του x (πιο κάτω)
    updateHeight(y); // Ενημέρωση ύψους του y (νέα ρίζα)
    return y;  // Επιστρέφει τον νέο κόμβο-ρίζα του υποδέντρου
}

// Ελέγχει αν ένας κόμβος χρειάζεται περιστροφή και εφαρμόζει την κατάλληλη
AVLNode* AVLTree::rotationCases(AVLNode* node)
{
    int balance=getBalance(node); // Υπολογισμός ισορροπίας
    // Περίπτωση LL Έλεγχος περιστρόφής Αριστερά-Αριστερά
    if (balance>1 && getBalance(node->left)>=0)
        return rotateRight(node);

    // Περίπτωση LR Έλεγχος περιστρόφής Αριστερά-Δεξιά
    if (balance> 1 && getBalance(node->left)<0)
    {
        node->left=rotateLeft(node->left);  // Πρώτα αριστερή στο παιδί
        return rotateRight(node);  // Μετά δεξιά στον κόμβο
    }

    // Περίπτωση RR  Έλεγχος περιστρόφής Δεξιά-Δεξιά
    if (balance<-1 && getBalance(node->right)<=0)
        return rotateLeft(node);

    // Περίπτωση RL Έλεγχος περιστρόφής Δεξιά-Αριστερά
    if (balance<-1 && getBalance(node->right) > 0)
    {
        node->right=rotateRight(node->right); // Πρώτα δεξιά στο παιδί
        return rotateLeft(node); // Μετά αριστερή στον κόμβο
    }
    // Αν το δέντρο είναι ήδη ισορροπημένο
    return node;
}

// Εισάγει αναδρομικά νέο κόμβο στο υποδέντρο και διατηρεί την ισορροπία
AVLNode* AVLTree::insertNode(AVLNode* node, int key)
{
   
    if (!node)
    {
        return new AVLNode(key); // Δημιουργεί νέο κόμβο αν δεν υπάρχει
    }
    // Αναδρομική εισαγωγή στο κατάλληλο υποδέντρο
    if (key<node->key)
        node->left=insertNode(node->left,key);
    else if (key>node->key)
        node->right=insertNode(node->right,key);
    else
        return node; // Δεν επιτρέπονται διπλότυπα κλειδιά
    updateHeight(node); // Ενημέρωση ύψους μετά την εισαγωγή
    return rotationCases(node); // Επιστροφή ισορροπημένου κόμβου
}
// Δημόσια συνάρτηση εισαγωγής (χρησιμοποιεί τη ρίζα)
void AVLTree::insertNode(int key)
{
    root=insertNode(root, key);
}

// Διαγράφει κόμβο με το δοσμένο κλειδί από το υποδέντρο και διατηρεί την ισορροπία
AVLNode* AVLTree::deleteNode(AVLNode* node, int key)
{
    if (!node)
    {
        return node; // Αν δεν βρεθεί, επιστρέφει null
    }
    if (key<node->key)
        node->left=deleteNode(node->left,key);
    else if (key>node->key)
        node->right=deleteNode(node->right,key);
    else
    {
        // Βρέθηκε ο κόμβος προς διαγραφή
        if (!node->left || !node->right)
        {
            // Έχει 0 ή 1 παιδί
            //AVLNode* temp = node->left ? node->left : node->right;
            AVLNode* temp;
            if(node->left)
            {
                temp=node->left;
            }
            else
            {
                temp=node->right;
            }
            if(!temp)
            {
                temp=node;  // Φύλλο κόμβος
                node=nullptr;
            }
            else
            {
                *node=*temp; // Αντιγράφει το περιεχόμενο του παιδιού
            }
            delete temp; // Διαγράφει τον αρχικό κόμβο
        }
        else
        {
            // Έχει δύο παιδιά — βρίσκει τον in-order διάδοχο
            AVLNode *temp=node->right;
            while(temp->left)
            {
                temp=temp->left;
            }
            node->key=temp->key; // Αντιγράφει το κλειδί του διαδόχου
            node->right=deleteNode(node->right,temp->key); // Διαγράφει τον διάδοχο
        }
    }

    if (!node)
    {
        return node; // Αν ο κόμβος έγινε null, επιστρέφεται
    }
    updateHeight(node); // Ενημερώνει το ύψος του κόμβου
    return rotationCases(node); // Επιστρέφει ισορροπημένο κόμβο
}

// Δημόσια συνάρτηση διαγραφής (ξεκινά από τη ρίζα)
void AVLTree::removed(int key)
{
    root=deleteNode(root,key);
}

// Αναζητά αν υπάρχει κόμβος με το συγκεκριμένο κλειδί
bool AVLTree::searchNode(int key)
{
    AVLNode* current=root;
    // Επαναληπτικά κινείται προς τα αριστερά ή δεξιά μέχρι να βρει ή να εξαντληθεί το δέντρο
    while(current)
    {
        if (key==current->key)
            return true;
        if (key<current->key)
            current=current->left;
        else
            current=current->right;
    }
    return false; // Δεν βρέθηκε
}

// Βρίσκει το ελάχιστο στοιχείο στο AVL δέντρο (πιο αριστερό φύλλο)
int AVLTree::findMinNode()
{
    if (!root)
    {
        cerr<<"Tree is empty"<<endl;
        return -1;
    }
    AVLNode* current=root;
    while (current->left)
    {
        current=current->left;
    }
    return current->key;
}

// Υπολογίζει αναδρομικά το πλήθος των κόμβων του δέντρου
int AVLTree::countNodes(AVLNode* node)
{
    if(node==nullptr)
    {
        return 0;
    }
    else
    {
        return 1+countNodes(node->left)+countNodes(node->right);
    }
}

// Επιστρέφει τον συνολικό αριθμό κόμβων του AVL δέντρου
int AVLTree::getTreeSize()
{
    return countNodes(root);
}