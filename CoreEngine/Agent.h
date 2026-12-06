#ifndef AGENT_H
#define AGENT_H
#include <iostream>
#include <string>
#include "Errors.h"

using namespace std;


// ==========================================================
// 1. БАЗОВЫЙ АГЕНТ 
// ==========================================================
class Agent {
protected:
    string name;
    int currentState; 

public:
    Agent() : name("Unnamed Agent"), currentState(0) {}
    Agent(string n) : name(n), currentState(0) {
        checkName(name);
    }
    virtual ~Agent() = default;

    void checkName(const string& n) {
        if (n.empty() || n.size() > 100) {
            throw SizeError(1, 100, n.size());
        }
    }

    string getName() const { return name; }
    void setName(string n) { checkName(n); name = n; }
    int getState() const { return currentState; }
    void setState(int s) { currentState = s; }

    virtual void update(int deltaMinutes) = 0; 
    virtual void print(ostream& os) const {
        os << "Agent: " << name << ", State: " << currentState << "\n";
    }
    
    friend ostream& operator<<(ostream& os, const Agent& agent) {
        agent.print(os);
        return os;
    }
};
#endif