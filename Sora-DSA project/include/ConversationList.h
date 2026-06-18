#pragma once
#include "SoraString.h"

struct ConvNode {
    SoraString user;
    SoraString bot;
    int  id;
    ConvNode*  next;
    ConvNode*  prev;
    ConvNode(const SoraString& u, const SoraString& b, int i)
        : user(u), bot(b), id(i), next(nullptr), prev(nullptr) {}
};

class ConversationList {
    ConvNode* head;
    ConvNode* tail;
    int       count;
public:
    ConversationList() : head(nullptr), tail(nullptr), count(0) {}
    ~ConversationList() {
        ConvNode* c = head;
        while (c) { ConvNode* n = c->next; delete c; c = n; }
    }
    void append(const SoraString& u, const SoraString& b) {
        ConvNode* n = new ConvNode(u, b, ++count);
        if (!tail) { head = tail = n; }
        else { tail->next = n; n->prev = tail; tail = n; }
    }
    ConvNode* getHead() const { return head; }
    int  size()    const { return count; }
};
