// main.cpp
// Purpose: Starts the program, loads the data files in order, and runs the Final menu.
// Author: Team (shared)

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "Stringutils.h"
#include "Fileloader.h"
#include "Facilitydatabase.h"
#include "buildings_walkways.h"
#include "department_hierarchy.h"
 
using namespace std;
 
// Prompts and reads a whole line. Returns false if input has ended.
bool readLine(const string& prompt, string& result)
{
    cout << prompt;
    if (!getline(cin, result))
    {
        return false;
    }
    result = trim(result);
    return true;
}
 
// Reads a menu choice. Returns -1 for invalid input, -2 if input has ended.
int readMenuChoice()
{
    string text;
    if (!readLine("Enter your choice: ", text))
    {
        return -2;
    }
    if (text.empty() || text.size() > 2)
    {
        return -1;
    }
    for (size_t i = 0; i < text.size(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return -1;
        }
    }
    return stoi(text);
}
 
// Menu option 9: asks for the department name (and parent if needed) and adds it.
void addDepartmentFromMenu(DepartmentTree& departments)
{
    string name;
    readLine("Enter new department name: ", name);
    if (name.empty())
    {
        cout << "Error: the department name cannot be blank." << endl;
        return;
    }
    if (departments.hasDepartment(name))
    {
        cout << "Error: department '" << name << "' already exists." << endl;
        return;
    }
 
    // The first department becomes the root, so no parent is asked.
    if (departments.isEmpty())
    {
        departments.addDepartment(name, "NONE");
        cout << "Added '" << name << "' as the root department." << endl;
        return;
    }
 
    string parent;
    readLine("Enter parent department name: ", parent);
    if (parent.empty())
    {
        cout << "Error: the parent name cannot be blank." << endl;
    }
    else if (!departments.hasDepartment(parent))
    {
        cout << "Error: parent department '" << parent << "' does not exist." << endl;
    }
    else if (departments.addDepartment(name, parent))
    {
        cout << "Added '" << name << "' under '" << parent << "'." << endl;
    }
}
 
// Prints the Final menu.
void printMenu()
{
    cout << "\n===== Campus Menu =====" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "0. Exit" << endl;
}

// Optional argument 1 = data directory (default "data").
int main(int argc, char* argv[])
{
    string dataDir = "data";
    if (argc > 1)
    {
        dataDir = argv[1];
    }
 
    // Load the files in the required order.
    vector<string> buildingList = loadBuildings(dataDir);
    vector<vector<string> > connectionList = loadConnections(dataDir, buildingList);
    FacilityDatabase facilities;
    facilities.loadFromFile(dataDir, buildingList);
    DepartmentTree departments;
    departments.loadDepartments(dataDir + "/departments.txt");
 
    CampusGraph graph(buildingList, connectionList);
 
    // Repeat the menu until the user chooses Exit.
    bool running = true;
    while (running)
    {
        printMenu();
        int choice = readMenuChoice();
        string text;
 
        if (choice == -2 || choice == 0)
        {
            cout << "Goodbye." << endl;
            running = false;
        }
        else if (choice == 1)
        {
            facilities.displayAll();
        }
        else if (choice == 2)
        {
            readLine("Enter facility ID: ", text);
            facilities.searchById(text);
        }
        else if (choice == 3)
        {
            readLine("Enter facility name: ", text);
            if (text.empty())
            {
                cout << "Error: the facility name cannot be blank." << endl;
            }
            else
            {
                facilities.searchByName(text);
            }
        }
        else if (choice == 4)
        {
            readLine("Enter facility category: ", text);
            if (text.empty())
            {
                cout << "Error: the category cannot be blank." << endl;
            }
            else
            {
                facilities.searchByCategory(text);
            }
        }
        else if (choice == 5)
        {
            graph.DisplayGraph();
        }
        else if (choice == 6)
        {
            graph.DisplayInfo();
        }
        else if (choice == 7)
        {
            graph.FindReachable();
        }
        else if (choice == 8)
        {
            graph.FindShortestPath();
        }
        else if (choice == 9)
        {
            addDepartmentFromMenu(departments);
        }
        else if (choice == 10)
        {
            readLine("Enter department name: ", text);
            if (text.empty())
            {
                cout << "Error: the department name cannot be blank." << endl;
            }
            else
            {
                departments.searchDepartment(text);
            }
        }
        else if (choice == 11)
        {
            departments.displayHierarchy();
        }
        else if (choice == 12)
        {
            departments.preorder();
        }
        else if (choice == 13)
        {
            departments.postorder();
        }
        else if (choice == 14)
        {
            departments.levelOrder();
        }
        else if (choice == 15)
        {
            departments.statistics();
        }
        else if (choice == 16)
        {
            facilities.categoryReport();
        }
        else if (choice == 17)
        {
            graph.DisplayConnectivityReport();
        }
        else
        {
            cout << "Error: please enter a number from the menu (0-17)." << endl;
        }
    }
    return 0;
}