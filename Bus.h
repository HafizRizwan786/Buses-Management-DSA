#include<iostream>
#include<iomanip>
#include<list>
#include<vector>
#include<queue>
#include<fstream>
#include<sstream>
#include<limits>
#include<windows.h>
using namespace std;

/* ===================== BUS ENTITY ===================== */
class Bus
{
private:
    int id;
    string route;
    int capacity;
    int height;
    Bus* left;
    Bus* right;

public:
    Bus(int i, string r, int c)
    {
        id = i;
        route = r;
        capacity = c;
        height = 1;
        left = nullptr;
        right = nullptr;
    }

    int getId()
    {
        return id;
    }

    void setId(int i)
    {
        id = i;
    }

    string getRoute()
    {
        return route;
    }

    void setRoute(string r)
    {
        route = r;
    }

    int getCapacity()
    {
        return capacity;
    }

    void setCapacity(int c)
    {
        capacity = c;
    }

    int getHeight()
    {
        return height;
    }

    void setHeight(int h)
    {
        height = h;
    }

    Bus* getLeft()
    {
        return left;
    }

    void setLeft(Bus* l)
    {
        left = l;
    }

    Bus* getRight()
    {
        return right;
    }

    void setRight(Bus* r)
    {
        right = r;
    }
};

/* ===================== BUS AVL TREE ===================== */
class BusAVL
{
private:
    Bus* root;

    int height(Bus* node)
    {
        if(node == nullptr)
        {
            return 0;
        }
        return node->getHeight();
    }

    int getBalance(Bus* node)
    {
        if(node == nullptr)
        {
            return 0;
        }
        int leftHeight = height(node->getLeft());
        int rightHeight = height(node->getRight());
        if(leftHeight > rightHeight)
        {
            return leftHeight - rightHeight;
        }
        else
        {
            return leftHeight - rightHeight;
        }
    }

    int max(int a, int b)
    {
        if(a > b)
        {
            return a;
        }
        else
        {
            return b;
        }
    }

    Bus* rightRotate(Bus* y)
    {
        Bus* x = y->getLeft();
        Bus* T2 = x->getRight();

        x->setRight(y);
        y->setLeft(T2);

        int newHeightY = max(height(y->getLeft()), height(y->getRight())) + 1;
        y->setHeight(newHeightY);

        int newHeightX = max(height(x->getLeft()), height(x->getRight())) + 1;
        x->setHeight(newHeightX);

        return x;
    }

    Bus* leftRotate(Bus* x)
    {
        Bus* y = x->getRight();
        Bus* T2 = y->getLeft();

        y->setLeft(x);
        x->setRight(T2);

        int newHeightX = max(height(x->getLeft()), height(x->getRight())) + 1;
        x->setHeight(newHeightX);

        int newHeightY = max(height(y->getLeft()), height(y->getRight())) + 1;
        y->setHeight(newHeightY);

        return y;
    }

    Bus* insert(Bus* node, int id, string route, int cap)
    {
        if(node == nullptr)
        {
            Bus* newNode = new Bus(id, route, cap);
            return newNode;
        }

        if(id < node->getId())
        {
            node->setLeft(insert(node->getLeft(), id, route, cap));
        }
        else if(id > node->getId())
        {
            node->setRight(insert(node->getRight(), id, route, cap));
        }
        else
        {
            return node;
        }

        int leftH = height(node->getLeft());
        int rightH = height(node->getRight());
        int newHeight = max(leftH, rightH) + 1;
        node->setHeight(newHeight);

        int balance = getBalance(node);

        if(balance > 1 && id < node->getLeft()->getId())
        {
            return rightRotate(node);
        }

        if(balance < -1 && id > node->getRight()->getId())
        {
            return leftRotate(node);
        }

        if(balance > 1 && id > node->getLeft()->getId())
        {
            Bus* leftRotated = leftRotate(node->getLeft());
            node->setLeft(leftRotated);
            return rightRotate(node);
        }

        if(balance < -1 && id < node->getRight()->getId())
        {
            Bus* rightRotated = rightRotate(node->getRight());
            node->setRight(rightRotated);
            return leftRotate(node);
        }

        return node;
    }

    Bus* search(Bus* node, int id)
    {
        if(node == nullptr)
        {
            return nullptr;
        }

        if(node->getId() == id)
        {
            return node;
        }

        if(id < node->getId())
        {
            return search(node->getLeft(), id);
        }

        return search(node->getRight(), id);
    }

    Bus* minValueNode(Bus* node)
    {
        Bus* current = node;
        while(current->getLeft() != nullptr)
        {
            current = current->getLeft();
        }
        return current;
    }

    Bus* remove(Bus* node, int id)
    {
        if(node == nullptr)
        {
            return nullptr;
        }

        if(id < node->getId())
        {
            node->setLeft(remove(node->getLeft(), id));
        }
        else if(id > node->getId())
        {
            node->setRight(remove(node->getRight(), id));
        }
        else
        {
            if(node->getLeft() == nullptr && node->getRight() == nullptr)
            {
                delete node;
                return nullptr;
            }

            if(node->getLeft() == nullptr)
            {
                Bus* temp = node->getRight();
                delete node;
                return temp;
            }

            if(node->getRight() == nullptr)
            {
                Bus* temp = node->getLeft();
                delete node;
                return temp;
            }

            Bus* temp = minValueNode(node->getRight());

            int tempId = temp->getId();
            string tempRoute = temp->getRoute();
            int tempCap = temp->getCapacity();

            node->setId(tempId);
            node->setRoute(tempRoute);
            node->setCapacity(tempCap);

            node->setRight(remove(node->getRight(), tempId));
        }

        int newHeight = max(height(node->getLeft()), height(node->getRight())) + 1;
        node->setHeight(newHeight);

        int balance = getBalance(node);

        if(balance > 1 && getBalance(node->getLeft()) >= 0)
        {
            return rightRotate(node);
        }

        if(balance > 1 && getBalance(node->getLeft()) < 0)
        {
            Bus* leftRotated = leftRotate(node->getLeft());
            node->setLeft(leftRotated);
            return rightRotate(node);
        }

        if(balance < -1 && getBalance(node->getRight()) <= 0)
        {
            return leftRotate(node);
        }

        if(balance < -1 && getBalance(node->getRight()) > 0)
        {
            Bus* rightRotated = rightRotate(node->getRight());
            node->setRight(rightRotated);
            return leftRotate(node);
        }

        return node;
    }

    void destroy(Bus* node)
    {
        if(node == nullptr)
        {
            return;
        }

        destroy(node->getLeft());
        destroy(node->getRight());
        delete node;
    }

    void inorder(Bus* node)
    {
        if(node == nullptr)
        {
            return;
        }

        inorder(node->getLeft());

        
        cout << "║ " << left << setw(11) << node->getId()
            << "║ " << left << setw(34) << node->getRoute()
            << "║ " << left << setw(11) << node->getCapacity()
            << "║" << endl;
        
        
        cout << "╠════════════╬═══════════════════════════════════╬════════════╣" << endl;
        
        inorder(node->getRight());
    }

public:
    BusAVL()
    {
        root = nullptr;
    }

    ~BusAVL()
    {
        destroy(root);
    }

    void addBus()
    {
        system("cls");

        int id;
        int cap;
        string route;

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║              ADD BUSES RECORD                ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        cout << "Enter Bus ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        if(search(root, id) != nullptr)
        {
            cout << "\nBus ID already exists!" << endl;
            system("pause");
            return;
        }

        cout << "Enter Route: ";
        getline(cin, route);

        cout << "Enter Capacity: ";
        cin >> cap;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        root = insert(root, id, route, cap); 

        cout << "\nBus added successfully!\n"; 
        system("pause");

        saveToFile(); 
    }



    void viewBuses()
    {
        system("cls");

        if(root == nullptr)
        {
            cout << "\n\t\tNO BUS RECORD FOUND\n" << endl;
            system("pause");
            return;
        }

        // Header Title
        cout << "╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                    SHOWING BUSES RECORD                    ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;

        // Table Header
        cout << "╔════════════╦═══════════════════════════════════╦════════════╗" << endl;
        cout << "║ " << left << setw(10) << "BUS ID" 
            << " ║ " << setw(33) << "ROUTE" 
            << " ║ " << setw(10) << "CAPACITY" << " ║" << endl;
        cout << "╠════════════╬═══════════════════════════════════╬════════════╣" << endl;

        inorder(root);

        // Bottom Border
        cout << "╚════════════╩═══════════════════════════════════╩════════════╝" << endl;
        system("pause");
    }

    void searchBus()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║              SEARCHING BUS RECORD            ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        int id;
        cout << "Enter Bus ID: ";
        cin >> id;

        Bus* b = search(root, id);

        if(b == nullptr)
        {
            cout << "Bus not found!" << endl;
            system("pause");
            return;
        }

        // Table Header
        cout << "╔════════════╦═══════════════════════╦═════════════╗" << endl;
        cout << "║ BUS ID     ║ ROUTE                 ║ CAPACITY    ║" << endl;
        cout << "╠════════════╬═══════════════════════╬═════════════╣" << endl;

        // Bus Details
        cout << "║ " 
            << setw(10) << left << b->getId() << " "
            << "║ " << setw(21) << left << b->getRoute() << " "
            << "║ " << setw(11) << left << b->getCapacity() << " ║" << endl;

        // Table Footer
        cout << "╚════════════╩═══════════════════════╩═════════════╝" << endl;

        system("pause");
    }


    void updateBus()
    {
        system("cls");

        int id;
        int cap;
        string route;
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            UPDATING BUS RECORD               ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        cout << "Enter Bus ID: ";
        cin >> id;

        Bus* b = search(root, id);

        if(b == nullptr)
        {
            cout << "Bus not found!" << endl;
            system("pause");
            return;
        }

        cin.ignore();
        cout << "Enter new Route: ";
        getline(cin, route);

        cout << "Enter new Capacity: ";
        cin >> cap;

        b->setRoute(route);
        b->setCapacity(cap);

        saveToFile();

        cout << "Bus updated successfully!" << endl;
        system("pause");
    }

    void deleteBus()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            DELETING BUS RECORD               ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        int id;
        cout << "Enter Bus ID to delete: ";
        cin >> id;

        if(search(root, id) == nullptr)
        {
            cout << "Bus not found!" << endl;
            system("pause");
            return;
        }

        root = remove(root, id);
        saveToFile();

        cout << "Bus deleted successfully!" << endl;
        system("pause");
    }

    void saveToFile()
    {
        ofstream file("buses.txt");

        if(file.is_open() == false)
        {
            return;
        }

        if(root == nullptr)
        {
            file.close();
            return;
        }

        queue<Bus*> q;
        q.push(root);

        while(q.empty() == false)
        {
            Bus* t = q.front();
            q.pop();

            file << t->getId() << "|"
                 << t->getRoute() << "|"
                 << t->getCapacity() << endl;

            if(t->getLeft() != nullptr)
            {
                q.push(t->getLeft());
            }

            if(t->getRight() != nullptr)
            {
                q.push(t->getRight());
            }
        }

        file.close();
    }

    void loadFromFile()
    {
        ifstream file("buses.txt");

        if(file.is_open() == false)
        {
            return;
        }

        root = nullptr;

        string line;
        while(getline(file, line))
        {
            stringstream ss(line);
            string idStr, route, capStr;

            getline(ss, idStr, '|');
            getline(ss, route, '|');
            getline(ss, capStr);

            int id = stoi(idStr);
            int cap = stoi(capStr);

            root = insert(root, id, route, cap);
        }

        file.close();
    }
};

