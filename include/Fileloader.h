// Fileloader.h
// Purpose: Loads buildings.txt and connections.txt, with validation and warnings.
// Author: Team (shared)

#ifndef FILELOADER_H
#define FILELOADER_H

#include <string>
#include <vector>

// Loads buildings.txt from the data directory. Returns the accepted building names.
std::vector<std::string> loadBuildings(const std::string& dataDir);

// Loads connections.txt. Result: connections[i] lists the neighbors of building i.
std::vector<std::vector<std::string> > loadConnections(const std::string& dataDir,
                                                        const std::vector<std::string>& buildings);

#endif
