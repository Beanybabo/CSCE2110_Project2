// Fileloader.cpp
// Purpose: Loads buildings.txt and connections.txt, with validation and warnings.
// Author: Team (shared)

#include "Fileloader.h"
#include "Stringutils.h"
#include <iostream>
#include <fstream>

using namespace std;

// Returns true if the line should be skipped (blank or comment).
bool isSkippableLine(const string& line)
{
    return line.empty() || line[0] == '#';
}
 
// Returns the index of a building (ignoring capitalization), or -1.
int findBuilding(const vector<string>& buildings, const string& name)
{
    for (size_t i = 0; i < buildings.size(); i++)
    {
        if (equalsIgnoreCase(buildings[i], name))
        {
            return (int)i;
        }
    }
    return -1;
}
 
// Prints one load warning: filename, line number, reason.
void warn(const string& file, int lineNumber, const string& reason)
{
    cout << "Warning: " << file << " line " << lineNumber << ": " << reason << endl;
}
 
// Prints the load summary line for a file.
void printSummary(const string& file, int accepted, int rejected)
{
    cout << file << ": " << accepted << " accepted, " << rejected << " rejected" << endl;
}
 
// Loads buildings.txt. Keeps the spelling of the first accepted record.
vector<string> loadBuildings(const string& dataDir)
{
    const string fileName = "buildings.txt";
    vector<string> buildings;
    int accepted = 0;
    int rejected = 0;
 
    ifstream file((dataDir + "/" + fileName).c_str());
    if (!file.is_open())
    {
        cout << "Error: could not open " << fileName << " (treated as empty)." << endl;
    }
    else
    {
        string line;
        int lineNumber = 0;
        while (getline(file, line))
        {
            lineNumber++;
            line = trim(line);
            if (isSkippableLine(line))
            {
                continue;
            }
            if (findBuilding(buildings, line) != -1)
            {
                warn(fileName, lineNumber, "duplicate building '" + line + "'");
                rejected++;
                continue;
            }
            buildings.push_back(line);
            accepted++;
        }
    }
    printSummary(fileName, accepted, rejected);
    return buildings;
}
 
// Loads connections.txt. Result: connections[i] lists the neighbors of
// building i in insertion order (each connection is stored at both ends).
vector<vector<string> > loadConnections(const string& dataDir, const vector<string>& buildings)
{
    const string fileName = "connections.txt";
    vector<vector<string> > connections(buildings.size());
    int accepted = 0;
    int rejected = 0;
 
    ifstream file((dataDir + "/" + fileName).c_str());
    if (!file.is_open())
    {
        cout << "Error: could not open " << fileName << " (treated as empty)." << endl;
    }
    else
    {
        string line;
        int lineNumber = 0;
        while (getline(file, line))
        {
            lineNumber++;
            line = trim(line);
            if (isSkippableLine(line))
            {
                continue;
            }
 
            vector<string> fields = splitFields(line, '|');
            if (fields.size() != 2)
            {
                warn(fileName, lineNumber, "expected 2 fields");
                rejected++;
                continue;
            }
 
            string nameA = trim(fields[0]);
            string nameB = trim(fields[1]);
            if (nameA.empty() || nameB.empty())
            {
                warn(fileName, lineNumber, "empty required field");
                rejected++;
                continue;
            }
 
            int a = findBuilding(buildings, nameA);
            int b = findBuilding(buildings, nameB);
            if (a == -1 || b == -1)
            {
                warn(fileName, lineNumber, "unknown building '" + (a == -1 ? nameA : nameB) + "'");
                rejected++;
                continue;
            }
            if (a == b)
            {
                warn(fileName, lineNumber, "self-connection");
                rejected++;
                continue;
            }
 
            // Duplicate check (also catches reversed duplicates, A|B and B|A).
            bool duplicate = false;
            for (size_t i = 0; i < connections[a].size(); i++)
            {
                if (equalsIgnoreCase(connections[a][i], buildings[b]))
                {
                    duplicate = true;
                }
            }
            if (duplicate)
            {
                warn(fileName, lineNumber, "duplicate connection");
                rejected++;
                continue;
            }
 
            connections[a].push_back(buildings[b]);
            connections[b].push_back(buildings[a]);
            accepted++;
        }
    }
    printSummary(fileName, accepted, rejected);
    return connections;
}