#include<iostream>
#include<vector>
#include<windows.h>
#include"Bus.h"
#include"Route.h"
#include"Emergency.h"
#include"Passenger.h"
using namespace std;


// Exit Function
void exitMessage() {
    system("cls");


    cout << "\n\n\n";
    cout << "\t   ╔═════════════════════════════════════════════════════════════════════════╗" << endl;
    cout << "\t   ║                                                                         ║" << endl;
    cout << "\t   ║    ✅  TRANSPORT MANAGEMENT SYSTEM : SHUTTING DOWN THE SYSTEM           ║" << endl;
    cout << "\t   ║                                                                         ║" << endl;
    cout << "\t   ╠═════════════════════════════════════════════════════════════════════════╣" << endl;
    cout << "\t   ║                                                                         ║" << endl;
    cout << "\t   ║ All records have been saved securely. Safe journeys until we meet again ║" << endl;
    cout << "\t   ║                Thank you for choosing our platform!                     ║" << endl;
    cout << "\t   ║                                                                         ║" << endl;
    cout << "\t   ╚═════════════════════════════════════════════════════════════════════════╝" << endl;

    cout << "\n";
    cout << "\t   [ STATUS: DISCONNECTED ]       [ DEVELOPED BY: Hafiz Rizwan/Ishmal Mehboob]" << endl;
    cout << "\n\n";

}


/* ===================== MAIN FUNCTION  ===================== */
int main()
{
    SetConsoleOutputCP(CP_UTF8); // Set console output to UTF-8
    SetConsoleCP(CP_UTF8);       // Set console input to UTF-8
    system("cls");

    BusAVL buses;
    buses.loadFromFile();

    RouteManager routes;
    routes.loadFromFile();

    PassengerQueue passengers;
    passengers.loadFromFile();

    EmergencyManager emergencies;
    emergencies.loadFromFile();

    int choice;

    do
    {
        system("cls");
        cout << "\n";
        cout << "╔══════════════════════════════════════════════╗\n";
        cout << "║        🚍 TRANSPORT MANAGEMENT SYSTEM 🚍     ║\n";
        cout << "╠══════════════════════════════════════════════╣\n";
        cout << "║ 1. Bus Management                            ║\n";
        cout << "║ 2. Route/Stop Management                     ║\n";
        cout << "║ 3. Passenger Management                      ║\n";
        cout << "║ 4. Emergency Management                      ║\n";
        cout << "║ 0. Exit                                      ║\n";
        cout << "╚══════════════════════════════════════════════╝\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choice)
        {
            /* ===================== BUS MENU ===================== */
            case 1:
            {
                int ch;
                do
                {
                    system("cls");
                    cout << "╔══════════════════════════╗\n";
                    cout << "║        BUS MENU          ║\n";
                    cout << "╠══════════════════════════╣\n";
                    cout << "║ 1. Add Bus               ║\n";
                    cout << "║ 2. View Buses            ║\n";
                    cout << "║ 3. Search Bus            ║\n";
                    cout << "║ 4. Update Bus            ║\n";
                    cout << "║ 5. Delete Bus            ║\n";
                    cout << "║ 0. Back                  ║\n";
                    cout << "╚══════════════════════════╝\n";
                    cout << "Enter choice: ";
                    cin >> ch;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch(ch)
                    {
                        case 1: buses.addBus(); break;
                        case 2: buses.viewBuses(); break;
                        case 3: buses.searchBus(); break;
                        case 4: buses.updateBus(); break;
                        case 5: buses.deleteBus(); break;
                        case 0: break;
                        default: cout << "\n❌ Invalid choice! Try again.\n"; system("pause"); break;
                    }

                } while(ch != 0);
                break;
            }

            /* ===================== ROUTE/STOP MENU ===================== */
            case 2:
            {
                int ch;
                do
                {
                    system("cls");
                    cout << "╔════════════════════════════╗\n";
                    cout << "║     ROUTE / STOP MENU      ║\n";
                    cout << "╠════════════════════════════╣\n";
                    cout << "║ 1. Add Stop                ║\n";
                    cout << "║ 2. Add Route               ║\n";
                    cout << "║ 3. View Stops              ║\n";
                    cout << "║ 4. Search Stop             ║\n";
                    cout << "║ 5. Update Stop             ║\n";
                    cout << "║ 6. Delete Stop             ║\n";
                    cout << "║ 7. shortestPath            ║\n";
                    cout << "║ 8. Update Fare             ║\n";
                    cout << "║ 0. Back                    ║\n";
                    cout << "╚════════════════════════════╝\n";
                    cout << "Enter choice: ";
                    cin >> ch;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch(ch)
                    {
                        case 1: routes.addStop(); break;
                        case 2: routes.addRoute(); break;
                        case 3: routes.viewStops(); break;
                        case 4: routes.searchStop(); break;
                        case 5: routes.updateStop(); break;
                        case 6: routes.deleteStop(); break;
                        case 7: routes.shortestPath(); break;
                        case 8: routes.updateFare(); break;
                        case 0: break;
                        default: cout << "\n❌ Invalid choice! Try again.\n"; system("pause"); break;
                    }

                } while(ch != 0);
                break;
            }

            /* ===================== PASSENGER MENU ===================== */
            case 3:
            {
                int ch;
                do
                {
                    system("cls");
                    cout << "╔════════════════════════════╗\n";
                    cout << "║     PASSENGER MENU         ║\n";
                    cout << "╠════════════════════════════╣\n";
                    cout << "║ 1. Add Passenger           ║\n";
                    cout << "║ 2. Serve Passenger         ║\n";
                    cout << "║ 3. View Passengers         ║\n";
                    cout << "║ 4. Search Passenger        ║\n";
                    cout << "║ 5. Update Passenger        ║\n";
                    cout << "║ 6. Delete Passenger        ║\n";
                    cout << "║ 0. Back                    ║\n";
                    cout << "╚════════════════════════════╝\n";
                    cout << "Enter choice: ";
                    cin >> ch;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch(ch)
                    {
                        case 1: passengers.addPassenger(); break;
                        case 2: passengers.servePassenger(); break;
                        case 3: passengers.viewPassengers(); break;
                        case 4: passengers.searchPassenger(); break;
                        case 5: passengers.updatePassenger(); break;
                        case 6: passengers.deletePassenger(); break;
                        case 0: break;
                        default: cout << "\n❌ Invalid choice! Try again.\n"; system("pause"); break;
                    }

                } while(ch != 0);
                break;
            }

            /* ===================== EMERGENCY MENU ===================== */
            case 4:
            {
                int ch;
                do
                {
                    system("cls");
                    cout << "╔════════════════════════════╗\n";
                    cout << "║     EMERGENCY MENU         ║\n";
                    cout << "╠════════════════════════════╣\n";
                    cout << "║ 1. Add Emergency           ║\n";
                    cout << "║ 2. Serve Emergency         ║\n";
                    cout << "║ 3. View Emergencies        ║\n";
                    cout << "║ 4. Update Emergency        ║\n";
                    cout << "║ 5. Delete Emergency        ║\n";
                    cout << "║ 0. Back                    ║\n";
                    cout << "╚════════════════════════════╝\n";
                    cout << "Enter choice: ";
                    cin >> ch;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch(ch)
                    {
                        case 1: emergencies.addEmergency(); break;
                        case 2: emergencies.serveEmergency(); break;
                        case 3: emergencies.viewEmergencies(); break;
                        case 4: emergencies.updateEmergency(); break;
                        case 5: emergencies.deleteEmergency(); break;
                        case 0: break;
                        default: cout << "\n❌ Invalid choice! Try again.\n"; system("pause"); break;
                    }

                } while(ch != 0);
                break;
            }

            case 0:
                system("cls");
                exitMessage();
                break;

            default:
                cout << "\n❌ Invalid choice! Try again.\n";
                system("pause");
        }

    } while(choice != 0);

    return 0;
}
