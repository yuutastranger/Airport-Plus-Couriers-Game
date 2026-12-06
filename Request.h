#ifndef REQUEST_H
#define REQUEST_H
#include <iostream>
#include <string>
#include "Errors.h"

using namespace std;

// ==========================================================
// 3. ЗАЯВКА (Request)
// ==========================================================
class Request {
protected:
    string id;
    string text;
    string fromNode;
    string toNode;

public:
    Request() : id("Req_0"), text("No text"), fromNode("A"), toNode("B") {}
    Request(string i, string t, string f, string to) 
        : id(i), text(t), fromNode(f), toNode(to) {
        checkString(id);
        checkString(text);
    }
    virtual ~Request() = default;

    void checkString(const string& s) {
        if (s.size() > 100) throw SizeError(1, 100, s.size());
    }

    string getId() const { return id; }
    string getFrom() const { return fromNode; }
    string getTo() const { return toNode; }
    
    bool isPossibleToProcess() const {
        return !text.empty() && !fromNode.empty() && !toNode.empty();
    }

    virtual void print(ostream& os) const {
        os << "Request [" << id << "] from " << fromNode << " to " << toNode << ": " << text << "\n";
    }

    friend ostream& operator<<(ostream& os, const Request& req) {
        req.print(os);
        return os;
    }
};
#endif