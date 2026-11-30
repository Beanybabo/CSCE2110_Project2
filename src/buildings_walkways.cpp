// buildings_walkways.cpp
// Purpose: Implements the campus graph: display, statistics, BFS reachability, shortest path, connectivity report.
// Author: Benjamin Pickett

#include "buildings_walkways.h"

#include <algorithm>
#include <cctype>
#include <queue>
#include <limits>

CampusGraph::CampusGraph(const vector<string>& buildingList, const vector<vector<string>>& connectionsArray)
{
	buildings = buildingList;
	
	adjacency.resize(buildings.size());
	
	for(int i = 0; i < connectionsArray.size(); i++)
	{
		for(int j = 0; j < connectionsArray[i].size(); j++)
		{
			int neighborIndex = FindBuildingIndex(connectionsArray[i][j]);
			
			if(neighborIndex != -1 && neighborIndex != i)
            {
                if(find(adjacency[i].begin(), adjacency[i].end(), neighborIndex) == adjacency[i].end())
                {
                    adjacency[i].push_back(neighborIndex);
                }
			}
		}
	}
}

string CampusGraph::Fix(string name) const
{
    size_t start = name.find_first_not_of(" \t\r\n");
    if(start == string::npos)
    {
        return "";
    }
    size_t end = name.find_last_not_of(" \t\r\n");
    name = name.substr(start, end - start + 1);
    transform(name.begin(), name.end(), name.begin(), [](unsigned char c)
    {
        return tolower(c);
    });
    return name;
}

int CampusGraph::FindBuildingIndex(string buildingName) const
{
    string searchName = Fix(buildingName);
    for(int i = 0; i < buildings.size(); i++)
    {
        if(Fix(buildings[i]) == searchName)
        {
            return i;
        }
    }
    return -1;
}

void CampusGraph::DisplayGraph() const
{
    cout << "\nCampus Graph" << endl;

    if(buildings.empty())
    {
        cout << "There are no buildings in the campus graph." << endl;
        return;
    }

    for(int i = 0; i < buildings.size(); i++)
    {
        cout << buildings[i] << ": ";

        if(adjacency[i].empty())
        {
            cout << "(no connections)";
        }
        else
        {
            for(int j = 0; j < adjacency[i].size(); j++)
            {
                cout << buildings[adjacency[i][j]];

                if(j < adjacency[i].size() - 1)
                {
                    cout << ", ";
                }
            }
        }

        cout << endl;
    }
}

void CampusGraph::DisplayInfo() const
{
    cout << "\nCampus Graph Statistics" << endl;

    int totalConnections = 0;
    // Add all degrees together
    for(int i = 0; i < adjacency.size(); i++)
    {
        totalConnections += adjacency[i].size();
    }
    // Each undirected connection is stored twice
    totalConnections /= 2;

    cout << "Total buildings: " << buildings.size() << endl;
    cout << "Total connections: " << totalConnections << endl;
    cout << "\nBuilding Degrees:" << endl;

    if(buildings.empty())
    {
        cout << "There are no buildings in the campus graph." << endl;
        return;
    }
    for(int i = 0; i < buildings.size(); i++)
    {
        cout << buildings[i] << ": " << adjacency[i].size() << endl;
    }
}

void CampusGraph::DisplayConnectivityReport() const
{
    cout << "\n--- Graph Connectivity Report ---" << endl;

    int totalBuildings = buildings.size();
    int totalConnections = 0;
    int highestDegree = 0;

    if(buildings.empty())
    {
        cout << "There are no buildings in the campus graph." << endl;
        cout << "Total buildings: 0" << endl;
        cout << "Total connections: 0" << endl;
        cout << "Highest degree: 0" << endl;
        cout << "Isolated buildings: None" << endl;
        cout << "Connected components: 0" << endl;
        return;
    }
    for(int i = 0; i < adjacency.size(); i++)
    {
        totalConnections += adjacency[i].size();
        if(adjacency[i].size() > highestDegree)
        {
            highestDegree = adjacency[i].size();
        }
    }
    totalConnections /= 2;

    cout << "Total buildings: " << totalBuildings << endl;
    cout << "Total connections: " << totalConnections << endl;

    cout << "Highest degree (" << highestDegree << "): ";
    bool first = true;
    for(int i = 0; i < buildings.size(); i++)
    {
        if(adjacency[i].size() == highestDegree)
        {
            if(!first)
            {
                cout << ", ";
            }
            cout << buildings[i];
            first = false;
        }
    }
    cout << endl;
    cout << "Isolated buildings: ";
    bool isolatedFound = false;
    for(int i = 0; i < buildings.size(); i++)
    {
        if(adjacency[i].empty())
        {
            if(isolatedFound)
            {
                cout << ", ";
            }
            cout << buildings[i];
            isolatedFound = true;
        }
    }
    if(!isolatedFound)
    {
        cout << "None";
    }
    cout << endl;
    vector<bool> visited(buildings.size(), false);
    int components = 0;

    for(int i = 0; i < buildings.size(); i++)
    {
        if(!visited[i])
        {
            components++;
            queue<int> buildingQueue;
            visited[i] = true;
            buildingQueue.push(i);

            while(!buildingQueue.empty())
            {
                int current = buildingQueue.front();
                buildingQueue.pop();
                for(int j = 0; j < adjacency[current].size(); j++)
                {
                    int neighbor = adjacency[current][j];
                    if(!visited[neighbor])
                    {
                        visited[neighbor] = true;
                        buildingQueue.push(neighbor);
                    }
                }
            }
        }
    }
    cout << "Connected components: " << components << endl;
}

void CampusGraph::FindReachable() const
{
    if(buildings.empty())
    {
        cout << "\nThere are no buildings in the campus graph." << endl;
        return;
    }
    string startBuilding;

    cout << "\nEnter starting building: ";
    getline(cin, startBuilding);

    if(Fix(startBuilding).empty())
    {
        cout << "Error: the building name cannot be blank." << endl;
        return;
    }
    int startIndex = FindBuildingIndex(startBuilding);

    if(startIndex == -1)
    {
        cout << "Error: Building '" << startBuilding << "' was not found." << endl;
        return;
    }

    queue<int> buildingQueue;
    vector<bool> visited(buildings.size(), false);
    vector<int> distances(buildings.size(), -1);

    visited[startIndex] = true;
    distances[startIndex] = 0;

    buildingQueue.push(startIndex);

    int reachableCount = 0;
    cout << "\n--- Reachable Buildings ---" << endl;

    while(!buildingQueue.empty())
    {
        int current = buildingQueue.front();
        buildingQueue.pop();

        cout << buildings[current] << " (Distance: " << distances[current] << " connections)" << endl;

        reachableCount++;
        
        for(int i = 0; i < adjacency[current].size(); i++)
        {
            int neighbor = adjacency[current][i];

            if(!visited[neighbor])
            {
                visited[neighbor] = true;
                distances[neighbor] = distances[current] + 1;
                buildingQueue.push(neighbor);
            }
        }
    }
    cout << "\nReachable buildings: " << reachableCount << " out of " << buildings.size() << endl;
}

// asks for a start and a destination, then prints the path with the fewest connections
void CampusGraph::FindShortestPath() const
{
    if(buildings.empty())
    {
        cout << "\nThere are no buildings in the campus graph." << endl;
        return;
    }

    string startBuilding;
    cout << "\nEnter starting building: ";
    getline(cin, startBuilding);

    if(Fix(startBuilding).empty())
    {
        cout << "Error: the building name cannot be blank." << endl;
        return;
    }
    int startIndex = FindBuildingIndex(startBuilding);

    if(startIndex == -1)
    {
        cout << "Error: Building '" << startBuilding << "' was not found." << endl;
        return;
    }

    string destinationBuilding;
    cout << "Enter destination building: ";
    getline(cin, destinationBuilding);

    if(Fix(destinationBuilding).empty())
    {
        cout << "Error: the destination name cannot be blank." << endl;
        return;
    }
    int destinationIndex = FindBuildingIndex(destinationBuilding);

    if(destinationIndex == -1)
    {
        cout << "Error: Building '" << destinationBuilding << "' was not found." << endl;
        return;
    }

    // BFS from the start, remembering the building each one was reached from
    queue<int> buildingQueue;
    vector<bool> visited(buildings.size(), false);
    vector<int> distances(buildings.size(), -1);
    vector<int> previous(buildings.size(), -1);

    visited[startIndex] = true;
    distances[startIndex] = 0;
    buildingQueue.push(startIndex);

    while(!buildingQueue.empty())
    {
        int current = buildingQueue.front();
        buildingQueue.pop();

        for(int i = 0; i < adjacency[current].size(); i++)
        {
            int neighbor = adjacency[current][i];

            if(!visited[neighbor])
            {
                visited[neighbor] = true;
                distances[neighbor] = distances[current] + 1;
                previous[neighbor] = current;
                buildingQueue.push(neighbor);
            }
        }
    }

    if(!visited[destinationIndex])
    {
        cout << "\nNo path exists between "
             << buildings[startIndex] << " and "
             << buildings[destinationIndex] << "." << endl;
        return;
    }

    // walk back from the destination to the start, then reverse the list
    vector<int> path;
    int current = destinationIndex;

    while(current != -1)
    {
        path.push_back(current);
        current = previous[current];
    }
    reverse(path.begin(), path.end());

    cout << "\n--- Shortest Path ---" << endl;
    for(int i = 0; i < path.size(); i++)
    {
        cout << buildings[path[i]] << endl;
    }
    cout << "Number of connections: " << distances[destinationIndex] << endl;
}