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


/* ===================== EMERGENCY ENTITY ===================== */
class Emergency
{
private:
    string type;
    int priority;

public:
    Emergency(string t = "", int p = 0)
    {
        type = t;
        priority = p;
    }

    // Getters
    string getType() const
    {
        return type;
    }

    int getPriority() const
    {
        return priority;
    }

    // Setters
    void setType(string t)
    {
        type = t;
    }

    void setPriority(int p)
    {
        priority = p;
    }
};

/* ===================== EMERGENCY PRIORITY COMPARATOR ===================== */
class EmergencyCompare
{
public:
    bool operator()(const Emergency &a, const Emergency &b) const
    {
        return a.getPriority() > b.getPriority(); // lower number = higher priority
    }
};

/* ===================== EMERGENCY MANAGER ===================== */
class EmergencyManager
{
private:
    priority_queue<Emergency, vector<Emergency>, EmergencyCompare> pq;

public:
    /* ===================== addEmergency ===================== */
    void addEmergency()
    {
        if (cin.fail()) {
            cin.clear();
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        system("cls");

        string type;
        int priority;

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            ADD EMERGENCY RECORD              ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        cout << "Enter Emergency Type: ";
        getline(cin, type);

        cout << "Enter Priority (1 = High, 5 = Low): ";
        if (!(cin >> priority)) { // Check if user entered a non-integer
            cout << "\n[!] Error: Please enter a numeric value.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("pause");
            return;
        }

        if(priority <= 0)
        {
            cout << "\n[!] Invalid priority! Must be greater than 0.\n";
            system("pause");
            return;
        }

        pq.push(Emergency(type, priority));
        saveToFile();

        cout << "\n[✔] Emergency added successfully!\n";
        system("pause");
    }

    /* ===================== serveEmergency ===================== */
    void serveEmergency()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║               SERVED EMERGENCY               ║" << endl;
        cout << "╠══════════════════════════════════════════════╣" << endl;

        if(pq.empty())
        {
            cout << "║ Status: No emergencies waiting!              ║" << endl;
            cout << "╚══════════════════════════════════════════════╝" << endl;
            system("pause");
            return;
        }

        // Logic preserved: Access the top element (highest priority)
        Emergency e = pq.top();
        pq.pop();

        // Tabular display using your specific line characters
        cout << "║ Emergency served successfully!               ║" << endl;
        cout << "╠══════════════╦═══════════════════════════════╣" << endl;
        cout << "║ FIELD        ║ DATA                          ║" << endl;
        cout << "╠══════════════╬═══════════════════════════════╣" << endl;

        // setw(30) ensures the right border '║' stays aligned
        cout << "║ Type         ║ " << left << setw(30) << e.getType()     << "║" << endl;
        cout << "║ Priority     ║ " << left << setw(30) << e.getPriority() << "║" << endl;
        cout << "╚══════════════╩═══════════════════════════════╝" << endl;

        saveToFile(); // Logic preserved

        cout << "\nFile updated." << endl;
        system("pause");
    }

    /* ===================== viewEmergencies ===================== */
    void viewEmergencies() const
    {
        system("cls");

        if(pq.empty())
        {
            cout << "\nNo emergencies available!\n";
            system("pause");
            return;
        }

        priority_queue<Emergency, vector<Emergency>, EmergencyCompare> temp = pq;

        cout << "╔════════════════════════════════════════╗" << endl;
        cout << "║           EMERGENCY MANAGEMENT         ║" << endl;
        cout << "╠════════════════════════╬═══════════════╣" << endl;
        cout << "║ Emergency Type         ║ Priority      ║" << endl;
        cout << "╠════════════════════════╬═══════════════╣" << endl;

        while(!temp.empty())
        {
            cout << "║ " << left << setw(23) << temp.top().getType()
                << "║ " << left << setw(14) << temp.top().getPriority() << "║" << endl;
            
            temp.pop();

            if(!temp.empty())
            {
                cout << "╠════════════════════════╬═══════════════╣" << endl;
            }
        }

        cout << "╚════════════════════════╩═══════════════╝" << endl;
        system("pause");
    }

    /* ===================== updateEmergency ===================== */
    void updateEmergency()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            UPDATING EMERGENCY RECORD         ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        if(pq.empty())
        {
            cout << "\nNo emergencies available!\n";
            system("pause");
            return;
        }

        // cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string oldType;
        cout << "Enter Emergency Type to update: ";
        getline(cin, oldType);

        vector<Emergency> tempVec;
        bool found = false;

    
        while(!pq.empty())
        {
            tempVec.push_back(pq.top());
            pq.pop();
        }

        for(Emergency &e : tempVec)
        {
            if(!found && e.getType() == oldType) 
            {
                string newType;
                int newPriority;

                cout << "Enter new Emergency Type: ";
                getline(cin, newType);

                cout << "Enter new Priority: ";
                cin >> newPriority;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                e.setType(newType);
                e.setPriority(newPriority);
                found = true;
            }
            pq.push(e); 
        }

        if(found)
        {
            saveToFile();
            cout << "\nEmergency updated successfully!\n";
        }
        else
        {
            cout << "\nEmergency not found!\n";
        }
        system("pause");
    }

    /* ===================== deleteEmergency ===================== */
    void deleteEmergency()
    {
        system("cls");

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            DELETING EMERGENCY RECORD         ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        if(pq.empty())
        {
            cout << "\nNo emergencies available!\n";
            system("pause");
            return;
        }

        // cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string type;
        cout << "Enter Emergency Type to delete: ";
        getline(cin, type);

        vector<Emergency> tempVec;
        bool found = false;

       
        while(!pq.empty())
        {
            tempVec.push_back(pq.top());
            pq.pop();
        }

        for(Emergency &e : tempVec)
        {
           
            if(!found && e.getType() == type)
            {
                found = true;
                continue; 
            }
            pq.push(e);
        }

        if(found)
        {
            saveToFile();
            cout << "\nEmergency deleted successfully!\n";
        }
        else
        {
            cout << "\nEmergency not found!\n";
        }
        system("pause");
    }


    /* ===================== saveToFile ===================== */
    void saveToFile() 
    {
        ofstream file("emergencies.txt");

        if(!file.is_open())
        {
            cout << "Error opening emergencies file\n";
            return;
        }

        priority_queue<Emergency, vector<Emergency>, EmergencyCompare> temp = pq;

        while(!temp.empty())
        {
            file << temp.top().getType() << "|" << temp.top().getPriority() << "\n";
            temp.pop(); 
        }

        file.close();
    }

    /* ===================== loadFromFile ===================== */
    void loadFromFile()
    {
        ifstream file("emergencies.txt");

        if(!file.is_open())
            return;

        while(!pq.empty())
            pq.pop();

        string line;
        while(getline(file, line))
        {
            stringstream ss(line);
            string typeStr, priorityStr;

            getline(ss, typeStr, '|');
            getline(ss, priorityStr);

            int priority = stoi(priorityStr);

            pq.push(Emergency(typeStr, priority));
        }

        file.close();
    }
};


