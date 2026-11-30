// Facility.h
// Purpose: Defines the Facility record (one campus resource).
// Author: Davion Green

#ifndef FACILITY_H
#define FACILITY_H

#include <string>

struct Facility {
    // uppercase id such as "f001"
    std::string id;
    // facility name
    std::string name;
    // building spelling taken from buildings.txt
    std::string building;
    // category "classroom"
    std::string category;
};

#endif