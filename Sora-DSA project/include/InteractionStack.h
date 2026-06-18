#pragma once
#include "SoraString.h"

struct Interaction {
    SoraString user;
    SoraString bot;
    Interaction() {}
    Interaction(const SoraString& u, const SoraString& b) : user(u), bot(b) {}
};

class InteractionStack {
    struct Node { 
    Interaction val; 
    Node* next; 
    Node(const Interaction& v, Node* n) : val(v), next(n) {} };
    
    Node* top_;
    int   sz;
public:
    InteractionStack() : top_(nullptr), sz(0) {}
    ~InteractionStack() { while (!empty()) pop(); }
    void        push(const Interaction& v) { top_ = new Node(v, top_); sz++; }
    Interaction pop()  { Interaction v = top_->val; Node* o = top_; top_ = top_->next; delete o; sz--; return v; }
    const Interaction& peek() const { return top_->val; }
    bool empty() const { return sz == 0; }
    int  size()  const { return sz; }
};
