#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 5;
const int MAX_LOG = 50;
const int TRANSFER_LIMIT = 100;

class BranchB;

class TransferRecord
{
private:
    string fromBranch;
    string toBranch;
    int itemCode;
    int quantity;

public:
    TransferRecord()
    {
        fromBranch = "";
        toBranch = "";
        itemCode = 0;
        quantity = 0;
    }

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

class TransferManager
{
private:
    static int totalTransfers;
    static int totalQuantityMoved;
    static TransferRecord log[MAX_LOG];

public:
    static void recordTransfer(string from, string to, int code, int qty)
    {
        if (totalTransfers < MAX_LOG)
        {
            log[totalTransfers] = TransferRecord(from, to, code, qty);
        }
        totalTransfers++;
        totalQuantityMoved = totalQuantityMoved + qty;
    }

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

    static void printStatistics()
    {
        cout << "\n----- Transfer Statistics -----" << endl;
        cout << "Total transfers done : " << totalTransfers << endl;
        cout << "Total quantity moved : " << totalQuantityMoved << endl;
    }
};

int TransferManager::totalTransfers = 0;
int TransferManager::totalQuantityMoved = 0;
TransferRecord TransferManager::log[MAX_LOG];

class BranchA
{
private:
    string name;
    int itemCode[MAX_ITEMS];
    int stock[MAX_ITEMS];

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

    friend void transferStock(BranchA &a, BranchB &b, int code, int qty, bool fromAtoB);
};

class BranchB
{
private:
    string name;
    int itemCode[MAX_ITEMS];
    int stock[MAX_ITEMS];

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

    friend void transferStock(BranchA &a, BranchB &b, int code, int qty, bool fromAtoB);
};

void transferStock(BranchA &a, BranchB &b, int code, int qty, bool fromAtoB)
{
    int posA = a.findItem(code);
    int posB = b.findItem(code);

    if (posA == -1 || posB == -1)
    {
        throw string("Unknown item code " + to_string(code));
    }

    if (qty <= 0)
    {
        throw string("Quantity must be greater than 0");
    }

    if (qty > TRANSFER_LIMIT)
    {
        throw string("Transfer limit exceeded (maximum " + to_string(TRANSFER_LIMIT) + " units at a time)");
    }

    if (fromAtoB)
    {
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
