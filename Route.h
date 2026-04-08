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



/* ===================== STOP ENTITY ===================== */
class Stop
{
private:
    string name;
    list<pair<int,int>> connectedStops; // pair<stopIndex, fare>

public:
    // Constructor
    Stop(string n = "")
    {
        name = n;
    }

    // Getter for name
    string getName()
    {
        return name;
    }

    // Setter for name
    void setName(string n)
    {
        name = n;
    }

    // Getter for connectedStops (read-only)
    const list<pair<int,int>>& getConnectedStops() const
    {
        return connectedStops;
    }

    // Getter for connectedStops (modifiable)
    list<pair<int,int>>& getConnectedStops()
    {
        return connectedStops;
    }

    // Add connected stop
    void addConnectedStop(int idx, int fare)
    {
        connectedStops.push_back(make_pair(idx, fare));
    }

    // Remove connected stop
    void removeConnectedStop(int idx)
    {
        for(auto it = connectedStops.begin(); it != connectedStops.end(); )
        {
            if(it->first == idx)
            {
                it = connectedStops.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

/* ===================== ROUTE MANAGER ===================== */
class RouteManager
{
private:
    vector<Stop> stops;

    /* ===================== findStopIndex ===================== */
    int findStopIndex(const string& name)
    {
        for(int i = 0; i < stops.size(); i++)
        {
            if(stops[i].getName() == name)
            {
                return i;
            }
        }
        return -1;
    }

public:
    /* ===================== addStop ===================== */
    void addStop()
    {
        system("cls");

        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string name;

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            ADD STOP RECORD                   ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        cout << "Enter Stop Name: ";
        getline(cin, name);

        int idx = findStopIndex(name);
        if(idx != -1)
        {
            cout << "Stop already exists!\n";
            system("pause");
            return;
        }

        Stop newStop(name);
        stops.push_back(newStop);

        saveToFile();

        cout << "Stop added successfully!\n";
        system("pause");
    }

    /* ===================== addRoute ===================== */
    void addRoute()
    {
        system("cls");

        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string from, to;
        int fare;

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            ADD ROUTE RECORD                  ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        cout << "From Stop: ";
        getline(cin, from);

        cout << "To Stop: ";
        getline(cin, to);

        do
        {
            cout << "Enter Fare (Positive value only): ";
            cin >> fare;

            if(fare <= 0)
                cout << "❌ Invalid Fare! Fare must be greater than zero.\n";

        } while(fare <= 0);


        int fromIdx = findStopIndex(from);
        int toIdx = findStopIndex(to);

        if(fromIdx == -1 || toIdx == -1)
        {
            cout << "One or both stops not found!\n";
            system("pause");
            return;
        }

        stops[fromIdx].addConnectedStop(toIdx, fare);

        saveToFile();

        cout << "Route added successfully!\n";
        system("pause");
    }

    /* ===================== viewStops ===================== */
    void viewStops()
    {
        system("cls");

        if(stops.empty())
        {
            cout << "\n\t\tNO STOPS FOUND\n";
            system("pause");
            return;
        }

        cout << "╔════════════════════╦═══════════════════════════════════╦═══════════════╗" << endl;
        cout << "║                      SMART BUS MANAGEMENT SYSTEM (DSA)                 ║" << endl;
        cout << "║                           ROUTE & STOP DETAILS                         ║" << endl;
        cout << "╠════════════════════╬═══════════════════════════════════╬═══════════════╣" << endl;
        cout << "║ STOP NAME          ║ CONNECTED STOP(S)                 ║ FARE          ║" << endl;
        cout << "╠════════════════════╬═══════════════════════════════════╬═══════════════╣" << endl;

        for(int i = 0; i < stops.size(); i++)
        {
            // Changed │ to ║ and adjusted setw to account for the leading space
            cout << "║ " << left << setw(19) << stops[i].getName();

            string connectedStr = "";
            string fareStr = "";

            for(auto &p : stops[i].getConnectedStops())
            {
                if(p.first >= 0 && p.first < stops.size())
                {
                    connectedStr += stops[p.first].getName() + " ";
                    fareStr += to_string(p.second) + " ";
                }
            }

            cout << "║ " << left << setw(34) << connectedStr;
            cout << "║ " << left << setw(14) << fareStr << "║" << endl;

            // Middle separator (only if it's not the last row)
            if(i < stops.size() - 1)
            {
                cout << "╠════════════════════╬═══════════════════════════════════╬═══════════════╣" << endl;
            }
        }

        cout << "╚════════════════════╩═══════════════════════════════════╩═══════════════╝" << endl;
        system("pause");
    }

    /* ===================== searchStop ===================== */
    void searchStop()
    {
        system("cls");

        cout << "\t\t╔══════════════════════════════════════════════╗" << endl;
        cout << "\t\t║              SEARCH STOP RECORD              ║" << endl;
        cout << "\t\t╚══════════════════════════════════════════════╝" << endl;

        string name;
        cout << "Enter Stop Name to search: ";
        getline(cin, name);

        int idx = findStopIndex(name);
        if(idx == -1)
        {
            cout << "Stop not found!\n";
            system("pause");
            return;
        }

        cout << "╔════════════════════╦═══════════════════════════════════╦═══════════════╗" << endl;
        cout << "║                          STOP SEARCH RESULTS                           ║" << endl;
        cout << "╠════════════════════╬═══════════════════════════════════╬═══════════════╣" << endl;
        cout << "║ STOP NAME          ║ CONNECTED STOP(S)                 ║ FARE          ║" << endl;
        cout << "╠════════════════════╬═══════════════════════════════════╬═══════════════╣" << endl;

        cout << "║ " << left << setw(19) << stops[idx].getName();

        string connectedStr = "";
        string fareStr = "";

        for(auto &p : stops[idx].getConnectedStops())
        {
            if(p.first >= 0 && p.first < stops.size())
            {
                connectedStr += stops[p.first].getName() + " ";
                fareStr += to_string(p.second) + " ";
            }
        }

        cout << "║ " << left << setw(34) << connectedStr;
        cout << "║ " << left << setw(14) << fareStr << "║" << endl;

        cout << "╚════════════════════╩═══════════════════════════════════╩═══════════════╝" << endl;
        system("pause");
    }

    /* ===================== updateStop ===================== */
    void updateStop()
    {
        system("cls");

        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            UPDATING STOP RECORD              ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        string oldName, newName;
        cout << "Enter Stop Name to update: ";
        getline(cin, oldName);

        int idx = findStopIndex(oldName);
        if(idx == -1)
        {
            cout << "Stop not found!\n";
            system("pause");
            return;
        }

        cout << "Enter new Stop Name: ";
        getline(cin, newName);

        int check = findStopIndex(newName);
        if(check != -1)
        {
            cout << "A stop with this name already exists!\n";
            system("pause");
            return;
        }

        stops[idx].setName(newName);

        saveToFile();

        cout << "Stop updated successfully!\n";
        system("pause");
    }

    /* ===================== deleteStop ===================== */
    void deleteStop()
    {
        system("cls");

        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║            DELETING STOP RECORD              ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        string name;
        cout << "Enter Stop Name to delete: ";
        getline(cin, name);

        int idx = findStopIndex(name);
        if(idx == -1)
        {
            cout << "Stop not found!\n";
            system("pause");
            return;
        }

        // Remove this stop from other stops' connections
        for(auto &s : stops)
        {
            s.removeConnectedStop(idx);
        }

        // Remove stop
        stops.erase(stops.begin() + idx);

        // Adjust indices
        for(auto &s : stops)
        {
            list<pair<int,int>> updatedConnections;
            for(auto &p : s.getConnectedStops())
            {
                if(p.first > idx)
                {
                    updatedConnections.push_back(make_pair(p.first - 1, p.second));
                }
                else
                {
                    updatedConnections.push_back(make_pair(p.first, p.second));
                }
            }
            s.getConnectedStops().swap(updatedConnections);
        }

        saveToFile();

        cout << "Stop deleted successfully!\n";
        system("pause");
    }


    /* ===================== updateFare ===================== */
    void updateFare()
    {
        system("cls");

        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║              UPDATE ROUTE FARE               ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;

        string from, to;
        int newFare;

        cout << "Enter From Stop: ";
        getline(cin, from);

        cout << "Enter To Stop: ";
        getline(cin, to);

        // Fare validation loop
        do
        {
            cout << "Enter New Fare (Positive value only): ";
            cin >> newFare;

            if(newFare <= 0)
            {
                cout << "❌ Invalid Fare! Fare must be greater than zero.\n";
            }

        } while(newFare <= 0);

        int fromIdx = findStopIndex(from);
        int toIdx   = findStopIndex(to);

        if(fromIdx == -1 || toIdx == -1)
        {
            cout << "\nError: One or both stops not found!\n";
            system("pause");
            return;
        }

        bool routeFound = false;

        for(auto &p : stops[fromIdx].getConnectedStops())
        {
            if(p.first == toIdx)
            {
                p.second = newFare;
                routeFound = true;
                break;
            }
        }

        if(!routeFound)
        {
            cout << "\nError: Route does not exist between these stops!\n";
            system("pause");
            return;
        }

        saveToFile();

        cout << "\n✅ Fare updated successfully!\n";
        system("pause");
    }


    /* ===================== shortestPath ===================== */
    void shortestPath()
    {
        system("cls");
        cout << "╔══════════════════════════════════════════════╗" << endl;
        cout << "║               SHORTEST ROUTE                 ║" << endl;
        cout << "╚══════════════════════════════════════════════╝" << endl;


        string source, dest;
        cout << " Enter Source Stop      : ";
        getline(cin, source);
        cout << " Enter Destination Stop : ";
        getline(cin, dest);

        int srcIdx = findStopIndex(source);
        int destIdx = findStopIndex(dest);

        if(srcIdx == -1 || destIdx == -1)
        {
            cout << "\n ERROR: One or both stops not found in system!\n";
            system("pause");
            return;
        }

        // --- Dijkstra's Algorithm Logic (Preserved) ---
        vector<int> dist(stops.size(), INT_MAX);
        vector<int> parent(stops.size(), -1);
        vector<bool> visited(stops.size(), false);
        dist[srcIdx] = 0;

        for(int count = 0; count < stops.size(); count++)
        {
            int u = -1;
            for(int i = 0; i < stops.size(); i++)
            {
                if(!visited[i] && (u == -1 || dist[i] < dist[u])) u = i;
            }
            if(dist[u] == INT_MAX) break;
            visited[u] = true;
            for(auto &p : stops[u].getConnectedStops())
            {
                int v = p.first;
                int fare = p.second;
                if(dist[u] + fare < dist[v])
                {
                    dist[v] = dist[u] + fare;
                    parent[v] = u;
                }
            }
        }

        if(dist[destIdx] == INT_MAX)
        {
            cout << "\n No path exists between " << source << " and " << dest << "\n";
            system("pause");
            return;
        }

        // Path Reconstruction
        vector<int> path;
        int crawl = destIdx;
        path.push_back(crawl);
        while(parent[crawl] != -1)
        {
            crawl = parent[crawl];
            path.insert(path.begin(), crawl);
        }

        // --- BEAUTIFIED DISPLAY ---
        cout << "\n╔══════════════════════════════════════════════╗" << endl;
        cout << "║             ROUTE CALCULATION                ║" << endl;
        cout << "╠══════════════════════════════════════════════╣" << endl;
        
        cout << "║ JOURNEY: " << left << setw(36) << (source + " to " + dest) << "║" << endl;
        cout << "╠══════════════════════════════════════════════╣" << endl;
        
        // Display the path step-by-step
        cout << "║ STOP-BY-STOP ROUTE:                          ║" << endl;
        for(int i = 0; i < path.size(); i++)
        {
            string stopName = "  " + to_string(i + 1) + ". " + stops[path[i]].getName();
            cout << "║ " << left << setw(45) << stopName << "║" << endl;
            if(i != path.size() - 1)
                cout << "║       │                                      ║" << endl;
        }

        cout << "╠══════════════════════╦═══════════════════════╣" << endl;
        cout << "║ TOTAL STOPS: " << left << setw(8) << path.size() 
            << "║ TOTAL FARE: " << left << setw(10) << dist[destIdx] << "║" << endl;
        cout << "╚══════════════════════╩═══════════════════════╝" << endl;

        system("pause");
    }

    /* ===================== saveToFile ===================== */
    void saveToFile()
    {
        ofstream file("routes_weighted.txt");
        if(!file.is_open())
        {
            cout << "Error opening file for writing\n";
            return;
        }

        for(int i = 0; i < stops.size(); i++)
        {
            for(auto &p : stops[i].getConnectedStops())
            {
                if(p.first >= 0 && p.first < stops.size())
                {
                    file << stops[i].getName() << "|" << stops[p.first].getName() << "|" << p.second << endl;
                }
            }
        }

        file.close();
    }

    /* ===================== loadFromFile ===================== */
    void loadFromFile()
    {
        ifstream file("routes_weighted.txt");
        if(!file.is_open())
        {
            cout << "No saved routes found\n";
            return;
        }

        stops.clear();
        string line;
        while(getline(file, line))
        {
            stringstream ss(line);
            string from, to, fareStr;
            getline(ss, from, '|');
            getline(ss, to, '|');
            getline(ss, fareStr);

            int fare = stoi(fareStr);

            int fromIdx = findStopIndex(from);
            if(fromIdx == -1)
            {
                stops.push_back(Stop(from));
                fromIdx = stops.size() - 1;
            }

            int toIdx = findStopIndex(to);
            if(toIdx == -1)
            {
                stops.push_back(Stop(to));
                toIdx = stops.size() - 1;
            }

            stops[fromIdx].addConnectedStop(toIdx, fare);
        }

        file.close();
    }
};
