// it is the main implementation file that is used for describing how each function works inside the fibonacci heap

#include "newfibonacciheap.h"
using namespace std;

// constant for representing "negative infinity" in delete_node
const int FIBO_NEG_INF = -2147483648; // largest negative safe value

// helper: compute floor(log2(n)) in integer form
int intLog2(int n)
{
    int res = 0;
    while (n >>= 1)
        res++;
    return res;
}

// helper: compute safe upper bound for max degree
int computeDMax(int n)
{
    if (n <= 1)
        return 1;

    int res = intLog2(n);
    // +1 to ensure we never underestimate
    int dMax = ((res + 1) * 144) / 100 + 1;
    return dMax;
}

// just a node constructor
Node::Node(int val)
{
    key = val;
    degree = 0;
    mark = false;
    parent = child = nullptr;
    left = right = this;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
// this constructor is just used for creating an empty heap
FibonacciHeap::FibonacciHeap()
{
    minNode = nullptr;
    nodeCount = 0;
}
//-------------------------------------------------------------------------------------------------------------------------------------------------------
// inserting in a heap
Node *FibonacciHeap::insert(int val)
{
    Node *node = new Node(val);
    if (!minNode)
    {
        minNode = node;
    }
    else
    {
        node->right = minNode;
        node->left = minNode->left;
        minNode->left->right = node;
        minNode->left = node;
        if (node->key < minNode->key)
            minNode = node;
    }
    nodeCount++;
    return node;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
// finding the minimum in a heap
Node *FibonacciHeap::find_min()
{
    if (!minNode)
    {
        cout << "Heap is empty" << endl;
        return nullptr;
    }
    cout << "Minimum element is: " << minNode->key << endl;
    return minNode;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------
// a function call for merging two heaps
FibonacciHeap *FibonacciHeap::union_heaps(FibonacciHeap *heap1, FibonacciHeap *heap2)
{
    FibonacciHeap *heap = new FibonacciHeap();
    heap->minNode = heap1->minNode;
    if (heap1->minNode && heap2->minNode)
    {
        Node *heap1Min = heap1->minNode;
        Node *heap2Min = heap2->minNode;
        Node *heap1MinRight = heap1Min->right;
        Node *heap2MinLeft = heap2Min->left;
        heap1Min->right = heap2Min;
        heap2Min->left = heap1Min;
        heap2MinLeft->right = heap1MinRight;
        heap1MinRight->left = heap2MinLeft;
    }
    if ((!heap1->minNode) || (heap2->minNode && heap2->minNode->key < heap1->minNode->key))
    {
        heap->minNode = heap2->minNode;
    }
    heap->nodeCount = (heap1->nodeCount) + (heap2->nodeCount);
    return heap;
}
//--------------------------------------------------------------------------------------------------------------------------------------------------------
// a function call for extracting the minimum in a heap
Node *FibonacciHeap::extract_min()
{
    Node *z = minNode;
    Node *newMinNode;
    if (z != nullptr)
    {
        newMinNode = z->right;
        if (z->child != nullptr)
        {
            Node *child_list_start = z->child;
            Node *child_list_end = child_list_start->left;
            Node *root_list_start = minNode->right;
            minNode->right = child_list_start;
            child_list_start->left = minNode;
            child_list_end->right = root_list_start;
            root_list_start->left = child_list_end;
            Node *current_child = child_list_start;
            do
            {
                current_child->parent = nullptr;
                current_child = current_child->right;
            } while (current_child != child_list_start);
        }
        z->left->right = z->right;
        z->right->left = z->left;
        if (z == z->right)
        {
            minNode = nullptr;
        }
        else
        {
            minNode = newMinNode;
            consolidate();
        }
        nodeCount = nodeCount - 1;
    }
    return z;
}
//--------------------------------------------------------------------------------------------------------------------------------------------------------
// linking the child
void FibonacciHeap::link(Node *y, Node *x)
{
    y->left->right = y->right;
    y->right->left = y->left;

    y->parent = x;
    if (!x->child)
    {
        x->child = y;
        y->left = y->right = y;
    }
    else
    {
        y->left = x->child;
        y->right = x->child->right;
        x->child->right->left = y;
        x->child->right = y;
    }
    x->degree++;
    y->mark = false;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------
// after removing the minimum node we merge the trees with same degree
void FibonacciHeap::consolidate()
{
    if (!minNode)
        return;
    cout << "Before consolidation:" << endl;
    find_min();
    print_heap_detailed();

    int dMax = computeDMax(nodeCount);
    Node **degreeArr = new Node *[dMax + 1];
    for (int i = 0; i <= dMax; i++)
    {
        degreeArr[i] = nullptr;
    }

    int numRoots = 0;
    if (minNode)
    {
        Node *temp = minNode;
        do
        {
            numRoots++;
            temp = temp->right;
        } while (temp != minNode);
    }

    Node **rootList = new Node *[numRoots];
    if (minNode)
    {
        Node *w = minNode;
        for (int i = 0; i < numRoots; i++)
        {
            rootList[i] = w;
            w = w->right;
        }
    }

    for (int i = 0; i < numRoots; i++)
    {
        Node *x = rootList[i];
        int d = x->degree;
        while (degreeArr[d] != nullptr)
        {
            cout << "current node: " << x->key << ", degree: " << d << endl;
            cout << "Conflict with node: " << degreeArr[d]->key << ", degree: " << d << endl;
            Node *y = degreeArr[d];
            if (x->key > y->key)
                swap(x, y);
            if (x->key < minNode->key)
                minNode = x;
            link(y, x);
            degreeArr[d] = nullptr;
            for (int j = 0; j < dMax; j++)
            {
                cout << "degreeArr[" << j << "] = " << (degreeArr[j] ? to_string(degreeArr[j]->key) : "nullptr") << endl;
            }
            print_heap_detailed();
            d++;
        }
        degreeArr[d] = x;
    }

    delete[] rootList;

    minNode = nullptr;
    for (int i = 0; i <= dMax; i++)
    {
        Node *node = degreeArr[i];
        if (node)
        {
            node->left = node->right = node;
            if (!minNode)
            {
                minNode = node;
            }
            else
            {
                node->left = minNode;
                node->right = minNode->right;
                minNode->right->left = node;
                minNode->right = node;
                if (node->key < minNode->key)
                    minNode = node;
            }
        }
    }
    delete[] degreeArr;
}
//---------------------------------------------------------------------------------------------------------------------------------------------------
// a function that reduces the nodes key(value)
void FibonacciHeap::decrease_key(Node *x, int newKey)
{
    if (!x)
        return;
    if (newKey > x->key)
    {
        cout << "New key is greater than current key" << endl;
        return;
    }
    x->key = newKey;
    Node *y = x->parent;
    if (y && x->key < y->key)
    {
        cut(x, y);
        cascading_cut(y);
    }
    if (x->key < minNode->key)
        minNode = x;
}
//----------------------------------------------------------------------------------------------------------------------------------------------------------
// it removes the node from the parent's child list and adds it to the root list (used in decrease-key operation)
void FibonacciHeap::cut(Node *x, Node *y)
{
    if (x->right == x)
    {
        y->child = nullptr;
    }
    else
    {
        x->left->right = x->right;
        x->right->left = x->left;
        if (y->child == x)
            y->child = x->right;
    }
    y->degree--;
    x->right = minNode;
    x->left = minNode->left;
    minNode->left->right = x;
    minNode->left = x;
    x->parent = nullptr;
    x->mark = false;
}
//------------------------------------------------------------------------------------------------------------------------------------------------
// if a node has already lost one child, it also cuts and moves up recursively (used in decrease-key operation)
void FibonacciHeap::cascading_cut(Node *y)
{
    Node *z = y->parent;
    if (z)
    {
        if (!y->mark)
            y->mark = true;
        else
        {
            cut(y, z);
            cascading_cut(z);
        }
    }
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
// deletes the node from the heap
void FibonacciHeap::delete_node(Node *x)
{
    if (!x)
        return;
    decrease_key(x, FIBO_NEG_INF);
    extract_min();
}
//------------------------------------------------------------------------------------------------------------------------------------------------------
// return the size of the heap
int FibonacciHeap::size()
{
    return nodeCount;
}
//--------------------------------------------------------------------------------------------------------------------------------------------------------
// it prints all the nodes in the root form
void FibonacciHeap::print_heap()
{
    if (!minNode)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    cout << "Heap (Root List): ";
    Node *curr = minNode;
    do
    {
        cout << "[" << curr->key << "] ";
        curr = curr->right;
    } while (curr != minNode);
    cout << endl;
}
//--------------------------------------------------------------------------------------------------------------------------------------------------------------
// it prints all the nodes in the tree form
void FibonacciHeap::print_tree(Node *node, int depth)
{
    if (!node)
        return;
    Node *curr = node;
    do
    {
        for (int i = 0; i < depth; i++)
            cout << "  ";
        cout << "[" << curr->key << "]" << endl;
        if (curr->child)
        {
            print_tree(curr->child, depth + 1);
        }
        curr = curr->right;
    } while (curr != node);
}
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------
// it is used for printing the tree structured heap
void FibonacciHeap::print_heap_detailed()
{
    if (!minNode)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    cout << "=== Fibonacci Heap (Tree View) ===" << endl;
    print_tree(minNode, 0);
}