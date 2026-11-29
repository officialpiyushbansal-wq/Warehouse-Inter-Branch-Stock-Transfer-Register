// ------------------------------------------------------------
// Project P35 : Warehouse Inter-Branch Stock Transfer Register
// Subject     : Object Oriented Programming Lab (C++)
// Concepts    : Friend Function, Static Members (primary)
//               Classes & Objects, Constructors,
//               Exception Handling, Array of Objects (supporting)
// ------------------------------------------------------------

#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 5;         // number of items stored in each branch
const int MAX_LOG = 50;          // maximum number of transfers kept in the log
const int TRANSFER_LIMIT = 100;  // maximum quantity allowed in ONE transfer

class BranchB;  // forward declaration (BranchA needs to know BranchB exists)

// ------------------------------------------------------------
// Class TransferRecord : stores the details of ONE transfer
// ------------------------------------------------------------
class TransferRecord
{
private:
    string fromBranch;
    string toBranch;
    int itemCode;
    int quantity;

public:
    // Default constructor (needed to create an array of objects)
    TransferRecord()
    {
        fromBranch = "";
        toBranch = "";
        itemCode = 0;
        quantity = 0;
    }

    // Parameterized constructor
    TransferRecord(string from, string to, int code, int qty)
    {
        fromBranch = from;
        toBranch = to;
        itemCode = code;
        quantity = qty;
    }

    void display()
    {
        cout << fromBranch << " -> " << toBranch
             << "   Item code: " << itemCode
             << "   Quantity: " << quantity << endl;
    }
};

// ------------------------------------------------------------
// Class TransferManager : keeps the transfer log and the totals
// All its members are STATIC, so they belong to the class and
// are shared by every transfer.
// ------------------------------------------------------------
class TransferManager
{
private:
    static int totalTransfers;                 // total number of transfers
    static int totalQuantityMoved;             // total quantity moved
    static TransferRecord log[MAX_LOG];        // array of objects (transfer log)

public:
    // Called after every successful transfer
    static void recordTransfer(string from, string to, int code, int qty)
    {
        if (totalTransfers < MAX_LOG)
        {
            log[totalTransfers] = TransferRecord(from, to, code, qty);
        }
        totalTransfers++;
        totalQuantityMoved = totalQuantityMoved + qty;
    }

    // Prints all the transfers done so far
    static void printLog()
    {
        cout << "\n----- Transfer Log -----" << endl;
        if (totalTransfers == 0)
        {
            cout << "No transfers done yet." << endl;
            return;
        }
        for (int i = 0; i < totalTransfers && i < MAX_LOG; i++)
        {
            cout << (i + 1) << ". ";
            log[i].display();
        }
    }

    // Static function that prints the statistics
    static void printStatistics()
    {
        cout << "\n----- Transfer Statistics -----" << endl;
        cout << "Total transfers done : " << totalTransfers << endl;
        cout << "Total quantity moved : " << totalQuantityMoved << endl;
    }
};

// Static data members must be defined (and given a value) outside the class
int TransferManager::totalTransfers = 0;
int TransferManager::totalQuantityMoved = 0;
TransferRecord TransferManager::log[MAX_LOG];

// ------------------------------------------------------------
// Class BranchA : first warehouse branch
// ------------------------------------------------------------
class BranchA
{
private:
    string name;
    int itemCode[MAX_ITEMS];   // private stock arrays
    int stock[MAX_ITEMS];

    // Returns the position of an item code, or -1 if it is not found
    int findItem(int code)
    {
        for (int i = 0; i < MAX_ITEMS; i++)
        {
            if (itemCode[i] == code)
            {
                return i;
            }
        }
        return -1;
    }

public:
    // Constructor : sets the branch name and the starting stock
    BranchA()
    {
        name = "Branch A";
        itemCode[0] = 101;  stock[0] = 50;
        itemCode[1] = 102;  stock[1] = 30;
        itemCode[2] = 103;  stock[2] = 80;
        itemCode[3] = 104;  stock[3] = 20;
        itemCode[4] = 105;  stock[4] = 60;
    }

    void display()
    {
        cout << "\n" << name << " stock:" << endl;
        for (int i = 0; i < MAX_ITEMS; i++)
        {
            cout << "  Item " << itemCode[i] << " : " << stock[i] << endl;
        }
    }

    // Friend function : can use the private members of BranchA
    friend void transferStock(BranchA &a, BranchB &b, int code, int qty, bool fromAtoB);
};

// ------------------------------------------------------------
// Class BranchB : second warehouse branch
// ------------------------------------------------------------
class BranchB
{
private:
    string name;
    int itemCode[MAX_ITEMS];   // private stock arrays
    int stock[MAX_ITEMS];

    // Returns the position of an item code, or -1 if it is not found
    int findItem(int code)
    {
        for (int i = 0; i < MAX_ITEMS; i++)
        {
            if (itemCode[i] == code)
            {
                return i;
            }
        }
        return -1;
    }

public:
    // Constructor : sets the branch name and the starting stock
    BranchB()
    {
        name = "Branch B";
        itemCode[0] = 101;  stock[0] = 40;
        itemCode[1] = 102;  stock[1] = 10;
        itemCode[2] = 103;  stock[2] = 25;
        itemCode[3] = 104;  stock[3] = 70;
        itemCode[4] = 105;  stock[4] = 15;
    }

    void display()
    {
        cout << "\n" << name << " stock:" << endl;
        for (int i = 0; i < MAX_ITEMS; i++)
        {
            cout << "  Item " << itemCode[i] << " : " << stock[i] << endl;
        }
    }

    // Friend function : can use the private members of BranchB
    friend void transferStock(BranchA &a, BranchB &b, int code, int qty, bool fromAtoB);
};

// ------------------------------------------------------------
// Friend function : moves stock between the two branches
//   fromAtoB = true  -> A to B
//   fromAtoB = false -> B to A
// It throws an exception (with the reason) if the transfer fails.
// ------------------------------------------------------------
void transferStock(BranchA &a, BranchB &b, int code, int qty, bool fromAtoB)
{
    // Find the item in both branches (private function, allowed for a friend)
    int posA = a.findItem(code);
    int posB = b.findItem(code);

    // 1. Unknown item code
    if (posA == -1 || posB == -1)
    {
        throw string("Unknown item code " + to_string(code));
    }

    // 2. Invalid quantity
    if (qty <= 0)
    {
        throw string("Quantity must be greater than 0");
    }

    // 3. Transfer limit
    if (qty > TRANSFER_LIMIT)
    {
        throw string("Transfer limit exceeded (maximum " + to_string(TRANSFER_LIMIT) + " units at a time)");
    }

    if (fromAtoB)
    {
        // 4. Availability check in Branch A
        if (a.stock[posA] < qty)
        {
            throw string("Insufficient stock in " + a.name + " (available " +
                         to_string(a.stock[posA]) + ", requested " + to_string(qty) + ")");
        }
        a.stock[posA] = a.stock[posA] - qty;
        b.stock[posB] = b.stock[posB] + qty;
        TransferManager::recordTransfer(a.name, b.name, code, qty);
    }
    else
    {
        // 4. Availability check in Branch B
        if (b.stock[posB] < qty)
        {
            throw string("Insufficient stock in " + b.name + " (available " +
                         to_string(b.stock[posB]) + ", requested " + to_string(qty) + ")");
        }
        b.stock[posB] = b.stock[posB] - qty;
        a.stock[posA] = a.stock[posA] + qty;
        TransferManager::recordTransfer(b.name, a.name, code, qty);
    }
}

// ------------------------------------------------------------
// main : simple menu
// ------------------------------------------------------------
int main()
{
    BranchA branchA;
    BranchB branchB;

    int choice;
    int code, qty;

    cout << "=== Warehouse Inter-Branch Stock Transfer Register ===" << endl;

    do
    {
        cout << "\n1. Show stock of both branches" << endl;
        cout << "2. Transfer stock from Branch A to Branch B" << endl;
        cout << "3. Transfer stock from Branch B to Branch A" << endl;
        cout << "4. Show transfer log" << endl;
        cout << "5. Show transfer statistics" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            branchA.display();
            branchB.display();
            break;

        case 2:
        case 3:
            cout << "Enter item code: ";
            cin >> code;
            cout << "Enter quantity: ";
            cin >> qty;

            try
            {
                // choice == 2 is true for A to B, false for B to A
                transferStock(branchA, branchB, code, qty, choice == 2);
                cout << "Transfer successful." << endl;
            }
            catch (string reason)
            {
                cout << "Transfer failed: " << reason << endl;
            }
            break;

        case 4:
            TransferManager::printLog();
            break;

        case 5:
            TransferManager::printStatistics();
            break;

        case 6:
            cout << "Program ended." << endl;
            break;

        default:
            cout << "Invalid choice, please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}
