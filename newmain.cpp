/* Hello Peeps, this is an interactive menu that we have created for letting you all to test the heap functionality */

#include "newfibonacciheap.h"
using namespace std;

int main()
{
    FibonacciHeap heap;
    Node *nodePtrs[100]; // store pointers to inserted nodes
    int nodeCount = 0;

    //Displaying all the choices repeatedly...Go for any of the choices
    while (true)
    {
        cout << "\n=== Fibonacci Heap Menu ===\n";
        cout << "1. Insert\n";
        cout << "2. Find Min\n";
        cout << "3. Extract Min\n";
        cout << "4. Decrease Key\n";
        cout << "5. Delete Node\n";
        cout << "6. Print Root List\n";
        cout << "7. Print Detailed Heap\n";
        cout << "8. Size\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";

        int userChoice;
        cin >> userChoice;

        if (userChoice == 1)
        {
            int value;
            cout << "Enter value to insert: ";
            cin >> value;
            nodePtrs[nodeCount++] = heap.insert(value);
            cout << "Inserted " << value << endl;
        }
        //-------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 2)
        {
            heap.find_min();
        }
        //--------------------------------------------------------------------------------------------------------------------
         else if (userChoice == 3)
        {
            heap.extract_min();
        } 
        //---------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 4)
        {
            int idx, newKey;
            cout << "Enter index of node (0 to " << nodeCount - 1 << "): ";
            cin >> idx;
            cout << "Enter new key: ";
            cin >> newKey;
            heap.decrease_key(nodePtrs[idx], newKey);
        }
        //-----------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 5)
        {
            int idx;
            cout << "Enter index of node (0 to " << nodeCount - 1 << "): ";
            cin >> idx;
            heap.delete_node(nodePtrs[idx]);
        }
        //-------------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 6)
        {
            heap.print_heap();
        }
        //--------------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 7)
        {
            heap.print_heap_detailed();
        }
        //--------------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 8)
        {
            cout << "Heap size: " << heap.size() << endl;
        }
        //--------------------------------------------------------------------------------------------------------------------------
        else if (userChoice == 9)
        {
            cout << "Exiting the program, GoodBye !!!!!" << endl;
            break;
        }
        //---------------------------------------------------------------------------------------------------------------------------
        else
        {
            cout << "Sorry but that was a invalid choice!" << endl;
        }
    }
    return 0;
}
