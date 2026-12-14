#include <iostream>
#include <iomanip>
#include <windows.h>
#include <string>
#include <fstream>

using namespace std;

// Global parallel arrays
int complaintIDs[100];
string roomNumbers[100];
string studentNames[100];
string issueTypes[100];
string statuses[100];

int totalComplaints = 0;
int pendingCount = 0;
int resolvedCount = 0;

// Function Prototypes
void setColor(int);
void header();
void menu();
void addComplaint();
void viewComplaints();
void searchByRoom();
void resolveComplaint();
void maintenanceReport();
void saveToFile();
void loadFromFile();


// Main Function
int main()
{
    SetConsoleTitleA("HostelFix - Maintenance Tracker");

    loadFromFile();
    menu();

    return 0;
}


// Console Color Function
void setColor(int color)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), color
    );
}


// Header Function
void header()
{
    setColor(11);

    cout << "\n=============================================\n";
    cout << "                 HOSTELFIX\n";
    cout << "   ROOM & MAINTENANCE COMPLAINT TRACKER\n";
    cout << "=============================================\n";

    setColor(7);
}


// Main Menu
void menu()
{
    int choice;

    do
    {
        system("cls");
        header();

        cout << "\n1. Register New Complaint";
        cout << "\n2. View All Complaints";
        cout << "\n3. Search Complaints by Room";
        cout << "\n4. Mark Complaint as Resolved";
        cout << "\n5. Maintenance Summary Report";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addComplaint();
                break;

            case 2:
                viewComplaints();
                break;

            case 3:
                searchByRoom();
                break;

            case 4:
                resolveComplaint();
                break;

            case 5:
                maintenanceReport();
                break;

            case 6:
                cout << "\nThank you for using HostelFix!\n";
                break;

            default:
                setColor(12);
                cout << "\nInvalid choice!";
                setColor(7);
                Sleep(1000);
        }

    } while(choice != 6);
}


// Save All Records to File
void saveToFile()
{
    ofstream outFile("complaints.txt");

    for(int i = 0; i < totalComplaints; i++)
    {
        outFile << complaintIDs[i] << " "
                << roomNumbers[i] << " "
                << studentNames[i] << " "
                << issueTypes[i] << " "
                << statuses[i] << endl;
    }

    outFile.close();
}


// Load Existing Records from File
void loadFromFile()
{
    ifstream inFile("complaints.txt");

    if(!inFile)
        return;

    while(totalComplaints < 100 &&
          inFile >> complaintIDs[totalComplaints]
                 >> roomNumbers[totalComplaints]
                 >> studentNames[totalComplaints]
                 >> issueTypes[totalComplaints]
                 >> statuses[totalComplaints])
    {
        if(statuses[totalComplaints] == "Resolved")
            resolvedCount++;
        else
            pendingCount++;

        totalComplaints++;
    }

    inFile.close();
}


// Register New Complaint
void addComplaint()
{
    system("cls");
    header();

    cout << "\nREGISTER NEW COMPLAINT\n";

    if(totalComplaints >= 100)
    {
        setColor(12);
        cout << "\nComplaint storage is full!\n";
        setColor(7);
        system("pause");
        return;
    }

    string room, name, issue;
    int typeChoice;

    cout << "\nEnter Room Number (e.g. B-204): ";
    cin >> room;

    cout << "Enter Student First Name: ";
    cin >> name;

    cout << "\nSelect Issue Category:\n";
    cout << "1. Electrical\n";
    cout << "2. Plumbing\n";
    cout << "3. Furniture\n";
    cout << "4. Wi-Fi\n";
    cout << "Enter category (1-4): ";
    cin >> typeChoice;

    while(typeChoice < 1 || typeChoice > 4)
    {
        setColor(12);
        cout << "Invalid option. Enter 1-4: ";
        setColor(7);
        cin >> typeChoice;
    }

    if(typeChoice == 1)
        issue = "Electrical";
    else if(typeChoice == 2)
        issue = "Plumbing";
    else if(typeChoice == 3)
        issue = "Furniture";
    else
        issue = "Wi-Fi";

    complaintIDs[totalComplaints] = 101 + totalComplaints;
    roomNumbers[totalComplaints] = room;
    studentNames[totalComplaints] = name;
    issueTypes[totalComplaints] = issue;
    statuses[totalComplaints] = "Pending";

    totalComplaints++;
    pendingCount++;

    saveToFile();

    setColor(10);
    cout << "\nComplaint Registered! ID: " << complaintIDs[totalComplaints - 1] << "\n";
    setColor(7);

    system("pause");
}


// View All Complaints
void viewComplaints()
{
    system("cls");
    header();

    cout << "\nALL MAINTENANCE COMPLAINTS\n\n";

    if(totalComplaints == 0)
    {
        cout << "No complaints recorded yet.\n";
    }
    else
    {
        cout << left
             << setw(8)  << "ID"
             << setw(12) << "ROOM"
             << setw(16) << "STUDENT"
             << setw(14) << "ISSUE"
             << setw(12) << "STATUS" << endl;

        cout << "------------------------------------------------------------\n";

        for(int i = 0; i < totalComplaints; i++)
        {
            cout << left
                 << setw(8)  << complaintIDs[i]
                 << setw(12) << roomNumbers[i]
                 << setw(16) << studentNames[i]
                 << setw(14) << issueTypes[i];

            if(statuses[i] == "Resolved")
                setColor(10);
            else
                setColor(14);

            cout << setw(12) << statuses[i] << endl;
            setColor(7);
        }
    }

    cout << "\n";
    system("pause");
}


// Search Complaints by Room
void searchByRoom()
{
    string targetRoom;
    bool found = false;

    system("cls");
    header();

    cout << "\nSEARCH COMPLAINTS BY ROOM\n";
    cout << "\nEnter Room Number: ";
    cin >> targetRoom;

    cout << "\n";

    for(int i = 0; i < totalComplaints; i++)
    {
        if(roomNumbers[i] == targetRoom)
        {
            if(!found)
            {
                cout << left
                     << setw(8)  << "ID"
                     << setw(16) << "STUDENT"
                     << setw(14) << "ISSUE"
                     << setw(12) << "STATUS" << endl;
                cout << "------------------------------------------------\n";
            }

            cout << left
                 << setw(8)  << complaintIDs[i]
                 << setw(16) << studentNames[i]
                 << setw(14) << issueTypes[i]
                 << setw(12) << statuses[i] << endl;

            found = true;
        }
    }

    if(!found)
    {
        setColor(12);
        cout << "No complaints found for Room " << targetRoom << ".\n";
        setColor(7);
    }

    cout << "\n";
    system("pause");
}


// Mark Complaint as Resolved
void resolveComplaint()
{
    int targetID;
    bool found = false;

    system("cls");
    header();

    cout << "\nMARK COMPLAINT AS RESOLVED\n";
    cout << "\nEnter Complaint ID: ";
    cin >> targetID;

    for(int i = 0; i < totalComplaints; i++)
    {
        if(complaintIDs[i] == targetID)
        {
            found = true;

            if(statuses[i] == "Resolved")
            {
                setColor(14);
                cout << "\nComplaint #" << targetID << " is already resolved.\n";
            }
            else
            {
                statuses[i] = "Resolved";
                pendingCount--;
                resolvedCount++;
                saveToFile();

                setColor(10);
                cout << "\nComplaint #" << targetID << " marked as RESOLVED!\n";
            }
            setColor(7);
            break;
        }
    }

    if(!found)
    {
        setColor(12);
        cout << "\nComplaint ID not found.\n";
        setColor(7);
    }

    system("pause");
}


// Maintenance Summary Report
void maintenanceReport()
{
    double resolutionRate = 0;

    system("cls");
    header();

    cout << "\nMAINTENANCE SUMMARY REPORT\n\n";

    cout << "Total Complaints : " << totalComplaints << endl;
    cout << "Pending Issues   : " << pendingCount << endl;
    cout << "Resolved Issues  : " << resolvedCount << endl;

    if(totalComplaints > 0)
    {
        resolutionRate = (resolvedCount * 100.0) / totalComplaints;
    }

    cout << fixed << setprecision(1);
    cout << "Resolution Rate  : " << resolutionRate << "%\n";

    cout << "\nBacklog Status   : ";
    if(pendingCount <= 3)
    {
        setColor(10);
        cout << "LOW (Under Control)\n";
    }
    else if(pendingCount <= 8)
    {
        setColor(14);
        cout << "MODERATE (Needs Attention)\n";
    }
    else
    {
        setColor(12);
        cout << "HIGH (Urgent Action Required)\n";
    }

    setColor(7);
    cout << "\n";
    system("pause");
}