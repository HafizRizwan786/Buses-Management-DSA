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


/* ===================== PASSENGER ENTITY ===================== */
class Passenger
{
private:
    int id;
    string name;

public:
    // Constructors
    Passenger()
    { 
        id = 0; 
        name = ""; 
    }
    Passenger(int i, string n)
    { 
        id = i;
        name = n; 
    }

    // Getter
    int getId()
    { 
        return id; 
    }
    string getName()
    { 
        return name; 
    }

    // Setter
    void setId(int i)
    { 
        id = i; 
    }
    void setName(string n)
    { 
        name = n; 
    }
};

/* ===================== PASSENGER QUEUE MANAGEMENT ===================== */
class PassengerQueue
{
private:
    queue<Passenger> q;

public:

    /* ===================== addPassenger ===================== */
    void addPassenger()
    {
        system("cls");

        int id;
        string name;

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            ADD PASSENGER RECORD              ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        cout << "Enter Passenger ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Passenger Name: ";
        getline(cin, name);

        q.push(Passenger(id, name));
        saveToFile();

        cout << "\nPassenger added successfully!\n";
        system("pause");
    }


    /* ===================== servePassenger ===================== */
    void servePassenger()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗\n";
        cout << "║                SERVE PASSENGER               ║\n";
        cout << "╠══════════════════════════════════════════════╣\n";

        if(q.empty())
        {
            cout << "║ Status: No passengers are waiting!           ║\n";
            cout << "╚══════════════════════════════════════════════╝\n";
            system("pause");
            return;
        }

        Passenger p = q.front(); 
        q.pop();                 

        
        cout << "║ Passenger served successfully!               ║\n";
        cout << "╠══════════════╦═══════════════════════════════╣\n";
        cout << "║ FIELD        ║ DATA                          ║\n";
        cout << "╠══════════════╬═══════════════════════════════╣\n";

        cout << "║ ID           ║ " << left << setw(30) << p.getId()   << "║\n";
        cout << "║ Name         ║ " << left << setw(30) << p.getName() << "║\n";
        cout << "╚══════════════╩═══════════════════════════════╝\n";

        saveToFile(); 
        
        system("pause");
    }

   /* ===================== viewPassengers ===================== */
    void viewPassengers()
    {
        system("cls");

        if(q.empty())
        {
            cout << "\n\t\tNO PASSENGERS AVAILABLE\n";
            system("pause");
            return;
        }

        // Header
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║       SMART BUS MANAGEMENT SYSTEM (DSA)      ║" << endl;
        cout << "║              PASSENGER DETAILS               ║" << endl;
        cout << "╠════════════╬═════════════════════════════════╣" << endl;
        cout << "║ ID         ║ NAME                            ║" << endl;
        cout << "╠════════════╬═════════════════════════════════╣" << endl;

        queue<Passenger> temp = q;
        while(!temp.empty())
        {
            // Body - using ║ to match the header exactly
            cout << "║ " << left << setw(11) << temp.front().getId()
                << "║ " << left << setw(32) << temp.front().getName() << "║" << endl;
            
            temp.pop();
            
            // Only print a separator if there are more passengers
            if (!temp.empty()) {
                cout << "╠════════════╬═════════════════════════════════╣" << endl;
            }
        }

        // Footer
        cout << "╚════════════╩═════════════════════════════════╝" << endl;
        system("pause");
    }

    /* ===================== searchPassenger ===================== */
    void searchPassenger()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║           SEARCHING PASSENGER RECORD         ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        if(q.empty())
        {
            cout << "\n\t\tNO PASSENGERS AVAILABLE\n";
            system("pause");
            return;
        }

        int id;
        cout << "Enter Passenger ID to search: ";
        cin >> id;

        queue<Passenger> temp = q;
        bool found = false;

        while(!temp.empty())
        {
            if(temp.front().getId() == id)
            {
                cout << "\n╔══════════════════════════════════════════════╗" << endl;
                cout << "║            PASSENGER SEARCH RESULT           ║" << endl;
                cout << "╠════════════╦═════════════════════════════════╣" << endl;
                cout << "║ ID         ║ NAME                            ║" << endl;
                cout << "╠════════════╬═════════════════════════════════╣" << endl;

                // Aligned Row
                cout << "║ " << left << setw(11) << temp.front().getId()
                    << "║ " << left << setw(32) << temp.front().getName() << "║" << endl;
                
                cout << "╚════════════╩═════════════════════════════════╝" << endl;

                found = true;
                break;
            }
            temp.pop();
        }

        if(!found)
            cout << "\nPassenger not found!\n";
            system("pause");
        
        system("pause");
    }

    /* ===================== updatePassenger ===================== */
    void updatePassenger()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║           UPDATING PASSENGER RECORD          ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        if(q.empty())
        {
            cout << "\n\t\tNO PASSENGERS AVAILABLE\n";
            system("pause");
            return;
        }

        int id;
        cout << "Enter Passenger ID to update: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        queue<Passenger> temp;
        bool found = false;

        while(!q.empty())
        {
            Passenger p = q.front(); q.pop();

            if(p.getId() == id)
            {
                string newName;
                cout << "Enter new name: ";
                getline(cin, newName);
                p.setName(newName);
                found = true;
            }

            temp.push(p);
        }

        q = temp;

        if(found)
        {
            saveToFile();
            cout << "\nPassenger updated successfully!\n";
            system("pause");
        }
        else
        {
            cout << "\nPassenger not found!\n";
            system("pause");
        }
        
    }

    /* ===================== deletePassenger ===================== */
    void deletePassenger()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║           DELETING PASSENGER RECORD          ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        if(q.empty())
        {
            cout << "\n\t\tNO PASSENGERS AVAILABLE\n";
            system("pause");
            return;
        }

        int id;
        cout << "Enter Passenger ID to delete: ";
        cin >> id;

        queue<Passenger> temp;
        bool found = false;

        while(!q.empty())
        {
            Passenger p = q.front(); q.pop();

            if(p.getId() == id)
            {
                found = true;
                continue;
            }

            temp.push(p);
        }

        q = temp;

        if(found)
        {
            saveToFile();
            cout << "\nPassenger deleted successfully!\n";
            system("pause");
        }
        else
        {
            cout << "\nPassenger not found!\n";
            system("pause");
        }
        
    }

    /* ===================== saveToFile ===================== */
    void saveToFile()
    {
        ofstream file("passengers.txt");
        if(!file.is_open())
        {
            cout << "Error opening passengers file\n";
            return;
        }

        queue<Passenger> temp = q;
        while(!temp.empty())
        {
            file << temp.front().getId() << "|" << temp.front().getName() << endl;
            temp.pop();
        }

        file.close();
    }

    /* ===================== loadFromFile ===================== */
    void loadFromFile()
    {
        ifstream file("passengers.txt");
        if(!file.is_open()) return;

        while(!q.empty()) q.pop();

        string line;
        while(getline(file, line))
        {
            stringstream ss(line);
            string idStr, name;
            getline(ss, idStr, '|');
            getline(ss, name);
            int id = stoi(idStr);
            q.push(Passenger(id, name));
        }

        file.close();
    }
};

