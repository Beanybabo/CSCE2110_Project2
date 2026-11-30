# CSCE 2110 Project 2

Smart Campus Navigation and Facility Analytics System

TEAM
    Davion Green        - facilities, custom hash table, ID/name/category search, category report
    Benjamin Pickett    - campus graph, BFS, shortest path, connectivity report
    Sakeena Gordon      - department tree, traversals, department statistics

PURPOSE
    A C++ program that loads campus data from text files and lets a user:
        - view facilities and search them by ID, name, or category
        - view the campus graph, its counts/degrees, run BFS reachability,
          and find shortest paths
        - add, search, and display departments and run preorder, postorder,
          and level-order traversals and department statistics
        - view a facility category report and a graph connectivity report

BUILD
    Run this command from the project root (Linux / UNT CSE CELL):

        g++ -std=c++11 -g -Iinclude src/*.cpp -o campus

    This compiles every .cpp file in src/ and creates the program ./campus.
    Run it again after changing any code.

    Folder names are case-sensitive: the headers folder must be "include"
    and the data folder "data".

    In VS Code you can also build with Ctrl+Shift+B (uses
    .vscode/tasks.json), which runs the same command.

RUN
    Always run the program from the project root (the folder that contains
    data/, src/, and include/). The data directory is a relative path, so
    running from any other folder (for example src/) reports the data files
    as missing.

    1. Build the program (see BUILD above).

    2. Run with the default data directory (data/):

        ./campus

    3. Or run with a different data directory as the optional argument:

        ./campus testdata/collision

    Running in VS Code: use Run > "Run campus" (F5, uses .vscode/launch.json)
    or run ./campus in the VS Code terminal. The "Run" button of extensions
    such as Code Runner starts the program in a different folder and will not
    find data/; use the terminal or F5 instead.

    On startup the four files are loaded in this order: buildings.txt,
    connections.txt, facilities.txt, departments.txt. Warnings and one load
    summary line per file are printed, then the menu appears. Enter a menu
    number and press Enter; enter 0 to exit.

MENU
     1 View all facilities               10 Search department
     2 Search facility by ID             11 Display department hierarchy
     3 Search facility by name           12 Preorder traversal
     4 Search facility by category       13 Postorder traversal
     5 View campus graph                 14 Level-order traversal
     6 Display graph counts and degrees  15 Department statistics
     7 Find reachable buildings (BFS)    16 Facility category report
     8 Find shortest path (BFS)          17 Graph connectivity report
     9 Add department                     0 Exit

TESTING
    The tests are recorded in test_results.txt (test number, description,
    input, expected result, actual result, pass or fail). To repeat a test,
    build the program, then run it from the project root with the data
    directory named in the test and type the listed menu input. Example:

        ./campus testdata/messy

    Press Enter after each entry, and finish with 0 to exit.

    Test data folders (use them as the optional run argument):
        testdata/collision      IDs that collide in the hash table
        testdata/messy          bad records of every kind
        testdata/crlf           Windows line endings, extra spaces, # in a name
        testdata/empty_files    all four files empty
        testdata/missing_files  facilities.txt is absent
        testdata/root_only      one-department tree
        testdata/tie            equal shortest routes and a tie for highest degree
        testdata/categories     categories and names that differ by capitalization

DIRECTORY LAYOUT
    Project2/
        include/              Header files
        src/                  Source files, including main.cpp
        data/                 The four starter input files (unchanged)
        testdata/             Our own test files
        .vscode/              VS Code build task and run configuration
        README.txt            This file
        CONTRIBUTIONS.txt     Who built what, reflections, code review
        design_document.txt   Design decisions
        test_results.txt      Test records
        .gitignore            Excludes executables, object files, editor files

MODULE OVERVIEW
    main.cpp                        Starts the program, loads the files, runs the menu
    Fileloader.h/.cpp               Loads buildings.txt and connections.txt
    Facility.h                      Facility record
    Hashtable.h/.cpp                Custom facility-ID hash table
    Facilitydatabase.h/.cpp         Facility loading, display, searches, category report
    buildings_walkways.h/.cpp       CampusGraph: display, statistics, BFS, shortest path,
                                    connectivity report
    department_hierarchy.h          DepartmentTree: load, add, search, hierarchy,
                                    traversals, statistics
    Stringutils.h                   Trim, uppercase, compare, and split helpers

HASH FUNCTION
    The ID is trimmed and made uppercase first. Then, for each character c:
        hash = (hash * 31 + c) mod capacity
    The final value is the bucket index. std::hash is not used.

COLLISION STRATEGY
    Separate chaining: each bucket is a list of facilities. A collision is
    counted when an accepted insertion goes into a bucket that already holds
    an entry. Rejected duplicate IDs do not change the count. The initial
    capacity is 13 (DEFAULT_HASH_CAPACITY in Hashtable.h).

GRAPH REPRESENTATION
    Adjacency list: a vector of building names and, for each building, a
    vector of neighbor indexes in the order the connections were accepted.
    Each connection is stored at both buildings and counted once.