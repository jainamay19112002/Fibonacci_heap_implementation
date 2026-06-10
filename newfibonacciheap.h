/* This is the header file which defines the nodes and the fibonacci heap classes.
 It is just used for defining the structure such as what data and functions the heap has.
*/
#include <iostream>
using namespace std;

class Node
{
public:
    int key;       //it is the value stored in the node
    int degree;    //number of children this node has
    bool mark;     //mostly used in the decrease key operation
    Node *parent;  //pointer to a parent node
    Node *child;   //pointer to a child node
    Node *left;    //pointer to a left sibling 
    Node *right;   //pointer to a right sibling
    Node(int val); //declaring a constructor
};

class FibonacciHeap
{
    //contains the helper functions that cannot be directly accessed by the other code or file.
private:
    Node *minNode;                            //pointer to a node with minimum key value
    int nodeCount;                            //total number of nodes in the heap
    void link(Node *y, Node *x);              //makes y child of x
    void consolidate();                       //combines tree with same degree
    void cut(Node *x, Node *y);               //cuts x from y's child list
    void cascading_cut(Node *y);              //repeatedly cuts parent 
    void print_tree(Node *node, int depth);   //helper function to print heap


  //contains the functions that can be directly accessed by the other code or file.
public:
    FibonacciHeap();
    Node *insert(int val);                        //inserts a value in the heap 
    Node *find_min();                             //finds the minimum in the heap
    Node *extract_min();                          //removes and return the minimum node
    void decrease_key(Node *x, int newKey);       //decreases the value or key of a node
    void delete_node(Node *x);                    //deletes or removes a node
    FibonacciHeap *union_heaps(FibonacciHeap *h1, FibonacciHeap *h2);  //merges two heaps
    int size();                                   //returns the total size
    void print_heap();                            //print all nodes
    void print_heap_detailed();                   //prints the tree structure
};