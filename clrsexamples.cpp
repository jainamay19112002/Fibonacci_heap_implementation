/*This includes few examples from the CLRS book which we have confined to our code testing*/

#include <iostream>
#include "newfibonacciheap.h"
using namespace std;

int main()
{
    // Figure 19.2 an example of the fibonacci heap

    //building the first heap
    FibonacciHeap *h1 = new FibonacciHeap();
    h1->insert(-1);
    Node *node18 = h1->insert(18);
    Node *node39 = h1->insert(39);
    Node *extractedNode = h1->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }

    //building the second heap
    FibonacciHeap *h2 = new FibonacciHeap();
    h2->insert(-1);
    Node *node38 = h2->insert(38);
    Node *node41 = h2->insert(41);
    extractedNode = h2->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }

    //union (merging) two heaps
    h1 = h1->union_heaps(h1, h2);
    delete h2;

    //making another heap h2 and then merging it again
    h2 = new FibonacciHeap();
    Node *node52 = h2->insert(52);
    h1 = h1->union_heaps(h1, h2);
    delete h2;

    //creating a new heap
    FibonacciHeap *heap = new FibonacciHeap();
    Node *node3 = heap->insert(3);
    node3->degree = 3;
    node3->child = node18;
    node18->parent = node3;
    node38->parent = node3;
    node52->parent = node3;
    delete h1;
    h1 = new FibonacciHeap();
    Node *node7 = h1->insert(7);
    heap = heap->union_heaps(heap, h1);
    delete h1;
    h1 = new FibonacciHeap();
    Node *node23 = h1->insert(23);
    heap = heap->union_heaps(heap, h1);
    delete h1;

    //adding another subtree in the fibonacci heap
    h1 = new FibonacciHeap();
    h1->insert(-1);
    Node *node26 = h1->insert(26);
    Node *node35 = h1->insert(35);
    extractedNode = h1->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }

    //similarly building another minheap
    h2 = new FibonacciHeap();
    h2->insert(-1);
    Node *node24 = h2->insert(24);
    Node *node46 = h2->insert(46);
    extractedNode = h2->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }
    h1 = h1->union_heaps(h1, h2);
    delete h2;
    h1->insert(-1);
    extractedNode = h1->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }
    heap = heap->union_heaps(heap, h1);
    node24->child = node26;

    //adding of the another subtree
    delete h1;
    h1 = new FibonacciHeap();
    h1->insert(-1);
    Node *node17 = h1->insert(17);
    Node *node30 = h1->insert(30);
    extractedNode = h1->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }
    heap = heap->union_heaps(heap, h1);
    delete h1;

    //marking the nodes
    node18->mark = true;
    node39->mark = true;
    node26->mark = true;

    //prints the heap in the tree structured format
    cout << "Figure 19.2:" << endl;
    heap->print_heap_detailed();

   //-----------------------------------------------------------------------------------------------------------------------------
    // figure 19.3
    //inserting the new node in the heap
    Node *node21 = heap->insert(21);
    cout << "Figure 19.3 after inserting 21:" << endl;
    heap->print_heap_detailed();

   //--------------------------------------------------------------------------------------------------------------------------
    // figure 19.4
    //extracting the minimum in the heap
    extractedNode = heap->extract_min();
    if (extractedNode)
    {
        delete extractedNode;
    }
    cout << "Figure 19.4 after extracting min:" << endl;
    heap->print_heap_detailed();

    //----------------------------------------------------------------------------------------------------------------------------
    // figure 19.5
    //for the decrease key operations
    heap->decrease_key(node46, 15);
    Node *node15 = node46; // node46's key is now 15
    cout << "Figure 19.5 after decreasing key of 46 to 15:" << endl;
    heap->print_heap_detailed();
    heap->decrease_key(node35, 5);
    Node *node5 = node35; // node35's key is now 5
    cout << "Figure 19.5 after decreasing key of 35 to 5:" << endl;
    heap->print_heap_detailed();
    return 0;
}