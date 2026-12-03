#ifndef CAMPUS_H
#define CAMPUS_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "../Portfolio4A/Graph.h"

// Reads a campus map file into g. Returns false if the file cannot be opened.
// Lines:   BUILDING <name>   | PATH <a> <b> <meters>  | # comment
inline bool loadCampus(const std::string& filename, Graph& g) {
    std::ifstream in(filename);
    if (!in) return false;

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
    ++lineNo;
    std::istringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd) || cmd[0] == '#') continue;    // blank line or comment

    if (cmd == "BUILDING") {
        std::string name;
        if (ss >> name) g.addVertex(name);
        else std::cerr << "Line " << lineNo << ": BUILDING needs a name\n";
    } else if (cmd == "PATH") {
        std::string a, b;
        double w;
        if (!(ss >> a >> b >> w) || w < 0) {
        std::cerr << "Line " << lineNo << ": bad PATH line\n";
        } else if (!g.hasVertex(a) || !g.hasVertex(b)) {
        std::cerr << "Line " << lineNo << ": PATH uses an unknown building\n";
        } else {
        g.addEdge(a, b, w);
        }
    } else {
        std::cerr << "Line " << lineNo << ": unknown command " << cmd << "\n";
    }
    }
    return true;
}

#endif
