#ifndef RESOURCE_H
#define RESOURCE_H
#include <iostream>
#include <string>
#include "Errors.h"

using namespace std;



// ==========================================================
// 2. БАЗОВЫЙ РЕСУРС 
// ==========================================================
class Resource {
protected:
    string name;
    bool isOccupied;
    int capacity;

public:
    Resource() : name("Unnamed Resource"), isOccupied(false), capacity(1) {}
    Resource(string n, int cap) : name(n), isOccupied(false), capacity(cap) {
        checkName(name);
    }
    virtual ~Resource() = default;

    void checkName(const string& n) {
        if (n.empty() || n.size() > 100) {
            throw SizeError(1, 100, n.size());
        }
    }

    string getName() const { return name; }
    bool getIsOccupied() const { return isOccupied; }
    
    virtual void occupy() { isOccupied = true; }
    virtual void release() { isOccupied = false; }

    virtual void print(ostream& os) const {
        os << "Resource: " << name << ", Occupied: " << (isOccupied ? "Yes" : "No") << "\n";
    }

    friend ostream& operator<<(ostream& os, const Resource& res) {
        res.print(os);
        return os;
    }
};

#endif