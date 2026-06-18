#pragma once
#include "SoraString.h"
#include "ConversationList.h"
#include "InteractionStack.h"
#include "DSAKnowledgeBase.h"
#include "TopicDataStructures.h"
#include "SorterBot.h"
#include <cstdio>
#include <cstring>


enum class ChatMode { FRIEND, TUTOR, SORTER };


struct GreetingEntry {
    const char* triggers[8];
    int  triggerCount;
    const char* reply;
};

class GreetingBase {
private:
    static const int MAX_G   = 40;
    static const int MAX_GKW = 80;

    GreetingEntry ge[MAX_G];
    int  gc;

    const char* kwDict[MAX_GKW];
    int  kwCount;
    int*  M;  

    int kwIndex(const char* kw) {
        for (int i = 0; i < kwCount; i++)
            if (strcmp(kwDict[i], kw) == 0) return i;
        if (kwCount < MAX_GKW) { kwDict[kwCount] = kw; return kwCount++; }
        return -1;
    }

    void add(const char* reply,
             const char* t0, const char* t1 = nullptr,
             const char* t2 = nullptr, const char* t3 = nullptr,
             const char* t4 = nullptr, const char* t5 = nullptr,
             const char* t6 = nullptr, const char* t7 = nullptr)
    {
        if (gc >= MAX_G) return;
        int i = gc;
        ge[i].reply        = reply;
        ge[i].triggerCount = 0;
        const char* ts[] = {t0,t1,t2,t3,t4,t5,t6,t7};
        for (int j = 0; j < 8 && ts[j]; j++) {
            ge[i].triggers[ge[i].triggerCount++] = ts[j];
            int k = kwIndex(ts[j]);
            if (k >= 0) M[k * MAX_G + i] = 1;
        }
        gc++;
    }

public:
    GreetingBase() : gc(0), kwCount(0), M(nullptr) {
        M = new int[MAX_GKW * MAX_G];
        memset(M, 0, MAX_GKW * MAX_G * sizeof(int));

        add("Hello! How can I help you with DSA today?",
            "hello", "hi", "hey", "heya", "howdo", "greetings");
        add("Good morning! Ready to dive into some exciting moments?",
            "good morning", "morning");
        add("Good evening! What is going on?",
            "good evening", "evening");
        add("Good afternoon! Tell me anything about you.",
            "good afternoon", "afternoon");
        add("I am doing great, thank you for asking. What are the topics that interest you?",
            "how are you", "how r you", "how are u", "how do you do");
        add("I am always ready to discuss algorithms. What would you like to learn?",
            "are you ready", "are you there", "you awake");
        add("I am Sora, a DSA chatbot built in C++ using OOP. I know arrays, linked lists,\n"
            "  trees, graphs, sorting, searching, dynamic programming, and much more.\n"
            "  Type 'topics' to see everything I can explain.",
            "who are you", "what are you", "about you", "introduce yourself");
        add("My name is Sora. I am a chatbot.",
            "your name", "what is your name");
        add("You are welcome. Feel free to ask more DSA questions.",
            "thank you", "thanks", "thank u", "thx", "ty");
        add("Happy to help. What else would you like to know?",
            "that helped", "got it", "understood", "clear now", "makes sense");
        add("Thank you. I try my best to give accurate explanations.",
            "good bot", "nice", "great", "awesome", "well done", "excellent", "perfect");
        add("I appreciate that. Ask me anything and I will do my best.",
            "you are smart", "you are helpful", "helpful", "you are good");
        add("Could you rephrase that? Or type 'topics' to browse all DSA topics I cover.",
            "i don't understand", "confused", "not clear", "what do you mean", "explain again");
        add("I specialize in DSA. Type 'topics' to see what I can answer.",
            "i don't know", "no idea", "clueless");
        add("Good luck with your studies. I am here to help you revise any DSA concept anytime.",
            "studying", "exam", "test", "revision", "preparing", "assignment");
        add("Practice is key in DSA. Try implementing each data structure from scratch.",
            "practice", "how to practice", "tips", "advice");
        add("Alright. What would you like to know?",
            "ok", "okay", "sure", "alright", "fine", "yes", "yep");
        add("No problem. Let me know if you need anything.",
            "no", "nope", "not really", "never mind", "nvm");
        add("Let us make it interesting. Pick any topic from 'topics' and I will explain it in depth.",
            "bored", "boring", "nothing to do");
    }

    ~GreetingBase() { delete[] M; }

    // S = Q * M
    SoraString query(const SoraString& input) const {
        SoraString low = input.toLower();

        int Q[MAX_GKW];
        memset(Q, 0, sizeof(Q));
        for (int k = 0; k < kwCount; k++)
            if (low.containsCI(kwDict[k])) Q[k] = 1;

        int S[MAX_G];
        memset(S, 0, sizeof(S));
        for (int k = 0; k < kwCount; k++) {
            if (Q[k] == 0) continue;
            for (int i = 0; i < gc; i++)
                S[i] += M[k * MAX_G + i];
        }

        int bestScore = 0, bestIdx = -1;
        for (int i = 0; i < gc; i++) {
            if (S[i] > bestScore) { bestScore = S[i]; bestIdx = i; }
        }

        if (bestIdx >= 0 && bestScore > 0) return SoraString(ge[bestIdx].reply);
        return SoraString("");
    }
};


class FriendBase {
private:
    static const int MAX_F   = 40;
    static const int MAX_FKW = 80;

    GreetingEntry fe[MAX_F];
    int           fc;

    const char* kwDict[MAX_FKW];
    int         kwCount;
    int*        M;

    int kwIndex(const char* kw) {
        for (int i = 0; i < kwCount; i++)
            if (strcmp(kwDict[i], kw) == 0) return i;
        if (kwCount < MAX_FKW) { kwDict[kwCount] = kw; return kwCount++; }
        return -1;
    }

    void add(const char* reply,
             const char* t0, const char* t1 = nullptr,
             const char* t2 = nullptr, const char* t3 = nullptr,
             const char* t4 = nullptr, const char* t5 = nullptr,
             const char* t6 = nullptr, const char* t7 = nullptr)
    {
        if (fc >= MAX_F) return;
        int i = fc;
        fe[i].reply        = reply;
        fe[i].triggerCount = 0;
        const char* ts[] = {t0,t1,t2,t3,t4,t5,t6,t7};
        for (int j = 0; j < 8 && ts[j]; j++) {
            fe[i].triggers[fe[i].triggerCount++] = ts[j];
            int k = kwIndex(ts[j]);
            if (k >= 0) M[k * MAX_F + i] = 1;
        }
        fc++;
    }

public:
    FriendBase() : fc(0), kwCount(0), M(nullptr) {
        M = new int[MAX_FKW * MAX_F];
        memset(M, 0, MAX_FKW * MAX_F * sizeof(int));

        add("Hey! Good to see you. How's your day going?",
            "hello", "hi", "hey", "heya", "howdo");
        add("Good morning! Hope you slept well. What's on your mind today?",
            "good morning", "morning");
        add("Good evening! How was your day?",
            "good evening", "evening");
        add("Good afternoon! How's everything going?",
            "good afternoon", "afternoon");
        add("I'm doing well, thanks for asking! How about you?",
            "how are you", "how r you", "how are u", "how do you do");
        add("Yep, I'm here and happy to chat. What's up?",
            "are you there", "you there", "you awake", "are you ready");
        add("I'm Sora -- think of me as a friendly companion you can chat with.",
            "who are you", "what are you", "about you", "introduce yourself");
        add("My name is Sora. Nice to meet you!",
            "your name", "what is your name");
        add("Anytime! That's what friends are for.",
            "thank you", "thanks", "thank u", "thx", "ty");
        add("Glad that helped! Anything else on your mind?",
            "that helped", "got it", "understood", "clear now", "makes sense");
        add("Aw, thanks! That's really kind of you to say.",
            "good bot", "nice", "great", "awesome", "well done", "excellent", "perfect");
        add("That means a lot, thank you!",
            "you are smart", "you are helpful", "helpful", "you are good");
        add("No worries, take your time. I'm here whenever you want to talk.",
            "i don't understand", "confused", "not clear", "what do you mean");
        add("That's alright, happens to everyone.",
            "i don't know", "no idea", "clueless");
        add("Good luck with that! Take it one step at a time.",
            "studying", "exam", "test", "revision", "preparing", "assignment");
        add("Sounds good! Let me know if you want to talk about anything else.",
            "ok", "okay", "sure", "alright", "fine", "yes", "yep");
        add("No problem at all. I'm here if you change your mind.",
            "no", "nope", "not really", "never mind", "nvm");
        add("Feeling bored? We could just chat about whatever's on your mind.",
            "bored", "boring", "nothing to do");
        add("That sounds tough. I'm sorry you're going through that.",
            "sad", "upset", "tired", "stressed", "exhausted", "frustrated");
        add("That's awesome to hear! I'm glad things are going well.",
            "happy", "excited", "great day", "feeling good", "i'm good");
        add("Haha, fair enough!",
            "lol", "haha", "lmao", "funny", "joke");
        add("I'm always here for a chat -- about anything at all.",
            "talk", "chat", "let's talk", "can we talk");
    }

    ~FriendBase() { delete[] M; }

    
    SoraString query(const SoraString& input) const {
        SoraString low = input.toLower();

        int Q[MAX_FKW];
        memset(Q, 0, sizeof(Q));
        for (int k = 0; k < kwCount; k++)
            if (low.containsCI(kwDict[k])) Q[k] = 1;

        int S[MAX_F];
        memset(S, 0, sizeof(S));
        for (int k = 0; k < kwCount; k++) {
            if (Q[k] == 0) continue;
            for (int i = 0; i < fc; i++)
                S[i] += M[k * MAX_F + i];
        }

        int bestScore = 0, bestIdx = -1;
        for (int i = 0; i < fc; i++) {
            if (S[i] > bestScore) { bestScore = S[i]; bestIdx = i; }
        }

        if (bestIdx >= 0 && bestScore > 0) return SoraString(fe[bestIdx].reply);
        return SoraString("");
    }
};




class SoraChatbot {
private:
    DSAKnowledgeBase  kb;
    GreetingBase      greetingBase;
    FriendBase        friendBase;
    ConversationList  history;
    InteractionStack  undoStack;
    int               turns;
    bool              running;
    SoraString        userName;
    bool              nameKnown;

    ChatMode          mode;
    bool              modeChosen;

    
    TopicLinkedList   topicLog;    
    TopicBST          topicTree;   
    TopicGraph        topicGraph;  

    void printBanner() const {
        printf("\n");
        printf("  ------------------------------------------------------------\n");
        printf("  |               SORA :  An Intelligent ChatBot             |\n");
        printf("  |                  Built in C++ with OOP                   |\n");
        printf("  ------------------------------------------------------------\n");
        if (mode == ChatMode::TUTOR) {
            printf("  Mode: TUTOR (DSA knowledge)\n");
            printf("  Commands: help | topics | learned | related <topic> | history | undo | stats | clear | bye\n");
        } else {
            printf("  Mode: FRIEND (casual chat)\n");
            printf("  Commands: help | history | undo | stats | clear | bye\n");
        }
        printf("\n");
    }

    void printLine() const {
        printf("  ----------------------------------------------------------\n");
    }

    void sora(const char* msg) const {
        printf("  Sora : %s\n\n", msg);
    }

    void sora(const SoraString& msg) const {
        printf("  Sora : %s\n\n", msg.c_str());
    }

    bool tryLearnName(const SoraString& input) {
        if (nameKnown) return false;
        const char* pats[] = { "my name is ", "i am ", "i'm ", "call me ", "this is " };
        SoraString low = input.toLower();
        for (int p = 0; p < 5; p++) {
            int plen = (int)strlen(pats[p]);
            for (int i = 0; i <= low.length() - plen; i++) {
                bool match = true;
                for (int j = 0; j < plen && match; j++)
                    match = (low[i+j] == pats[p][j]);
                if (match) {
                    int s = i + plen;
                    int e = s;
                    while (e < input.length() && input[e] != ' ' && input[e] != '.'
                           && input[e] != '!' && input[e] != '?') e++;
                    if (e > s) {
                        char* buf = new char[e - s + 1];
                        for (int k = 0; k < e - s; k++) buf[k] = input[s + k];
                        buf[e - s] = '\0';
                        if (buf[0] >= 'a' && buf[0] <= 'z') buf[0] -= 32;
                        userName  = SoraString(buf);
                        nameKnown = true;
                        delete[] buf;
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool handleCommand(const SoraString& input) {
        SoraString low = input.toLower().trim();

        if (low == "help") {
            printLine();
            printf("  Available commands:\n");
            if (mode == ChatMode::TUTOR) {
                printf("    topics    - list all DSA topics Sora knows\n");
                printf("    learned   - linked-list log of topics you asked about (in order)\n");
                printf("    related X - graph BFS: find topics related to X (e.g. 'related tree')\n");
            }
            printf("    history   - show the full conversation log\n");
            printf("    undo      - show and remove the previous exchange\n");
            printf("    stats     - session statistics\n");
            printf("    clear     - clear the screen\n");
            printf("    bye       - exit\n\n");
            if (mode == ChatMode::TUTOR) {
                printf("  Just type any DSA question naturally. Examples:\n");
                printf("    What is a segment tree?\n");
                printf("    Explain Dijkstra's algorithm\n");
                printf("    How does merge sort work?\n");
                printf("    What is the complexity of binary search?\n");
            } else {
                printf("  Just chat naturally -- say hi, ask how I'm doing, etc.\n");
            }
            printLine();
            printf("\n");
            return true;
        }

        if (low == "topics") {
            if (mode != ChatMode::TUTOR) {
                sora("Topic list is only available in Tutor mode. "
                     "Restart and choose 'tutor' to access DSA topics.");
                return true;
            }
            kb.listTopics();
            if (!topicTree.empty()) {
                printf("\n  Topics you've explored this session (sorted, via Binary Search Tree):\n");
                topicTree.printSorted();
                printf("\n");
            }
            return true;
        }

       
        if (low == "learned") {
            if (mode != ChatMode::TUTOR) {
                sora("This command is only available in Tutor mode.");
                return true;
            }
            printLine();
            printf("  Topics asked about, in order (Singly Linked List traversal):\n");
            topicLog.printLog();
            printLine();
            printf("\n");
            return true;
        }

        
        if (low.length() > 8 && low.containsCI("related ")) {
            if (mode != ChatMode::TUTOR) {
                sora("This command is only available in Tutor mode.");
                return true;
            }
            
            SoraString rest;
            {
                const char* full = low.c_str();
                const char* p = strstr(full, "related ");
                rest = SoraString(p + strlen("related "));
                rest = rest.trim();
            }
            if (rest.empty()) {
                sora("Usage: related <topic>   e.g. 'related tree' or 'related graph'");
                return true;
            }
            if (!topicGraph.hasTopic(rest)) {
                SoraString msg("I don't have '");
                msg += rest;
                msg += "' in the topic graph yet. Try: tree, graph, bst, heap, sorting, "
                       "dynamic programming, recursion, hash table, or graph.";
                sora(msg);
                return true;
            }
            SoraString related[12];
            int n = topicGraph.relatedTopics(rest, related, 12);
            printLine();
            printf("  Topics related to '%s' (Graph BFS traversal):\n", rest.c_str());
            if (n == 0) {
                printf("  No directly related topics found.\n");
            } else {
                for (int i = 0; i < n; i++)
                    printf("  - %s\n", related[i].c_str());
            }
            printLine();
            printf("\n");
            return true;
        }


        if (low == "history") {
            printLine();
            if (history.size() == 0) {
                printf("  No conversation history yet.\n\n");
            } else {
                printf("  Conversation History (%d turns):\n\n", history.size());
                ConvNode* cur = history.getHead();
                while (cur) {
                    printf("  [%d] You  : %s\n", cur->id, cur->user.c_str());
                    printf("      Sora : %s\n\n", cur->bot.c_str());
                    cur = cur->next;
                }
            }
            printLine();
            printf("\n");
            return true;
        }

        if (low == "undo") {
            if (undoStack.empty()) {
                sora("Nothing to undo.");
            } else {
                Interaction last = undoStack.pop();
                printLine();
                printf("  Undone:\n");
                printf("  You  : %s\n", last.user.c_str());
                printf("  Sora : %s\n", last.bot.c_str());
                printLine();
                printf("\n");
            }
            return true;
        }

        if (low == "stats") {
            printLine();
            printf("  Session Statistics:\n");
            printf("    Mode          : %s\n", mode == ChatMode::TUTOR ? "Tutor" : "Friend");
            printf("    Turns         : %d\n", turns);
            printf("    History nodes : %d  (doubly-linked list)\n", history.size());
            printf("    Undo depth    : %d  (linked-node stack)\n", undoStack.size());
            printf("    KB entries    : %d  (matrix Q*M matching)\n", kb.getCount());
            if (mode == ChatMode::TUTOR) {
                printf("    Topics logged : %d  (singly linked list)\n", topicLog.size());
                printf("    Topics in BST : %d  (binary search tree)\n", topicTree.size());
                printf("    Graph nodes   : %d  (topic relationship graph)\n", topicGraph.size());
            }
            if (nameKnown) printf("    User name     : %s\n", userName.c_str());
            printLine();
            printf("\n");
            return true;
        }

        if (low == "clear" || low == "cls") {
            printf("\033[2J\033[H");
            printBanner();
            return true;
        }

        return false;
    }

    bool isFarewell(const SoraString& low) const {
        return low == "bye" || low == "exit" || low == "quit"
            || low == "goodbye" || low == "see you" || low == "farewell";
    }

public:
    SoraChatbot()
        : turns(0), running(true), nameKnown(false),
          mode(ChatMode::TUTOR), modeChosen(false) {}


    void chooseMode() {
        char buf[256];
        printf("\n");
        printf("  ------------------------------------------------------------\n");
        printf("  |                    Welcome to SORA                       |\n");
        printf("  ------------------------------------------------------------\n");
        printf("  How would you like to chat?\n");
        printf("    1) As a Friend  - normal, casual chatting\n");
        printf("    2) As a Tutor   - DSA (Data Structures & Algorithms) help\n");
        printf("    3) As a Sorter  - Data sorting and organization\n");
        printf("\n");

        while (!modeChosen) {
            printf("  Choose (friend/tutor/sorter): ");
            fflush(stdout);
            if (!fgets(buf, sizeof(buf), stdin)) { mode = ChatMode::TUTOR; modeChosen = true; break; }

            SoraString choice(buf);
            choice = choice.toLower().trim();

            if (choice.containsCI("friend") || choice == "1" || choice == "f") {
                mode = ChatMode::FRIEND;
                modeChosen = true;
            } else if (choice.containsCI("tutor") || choice == "2" || choice == "t") {
                mode = ChatMode::TUTOR;
                modeChosen = true;
            } else if (choice.containsCI("sorter") || choice == "3" || choice == "s") {
                mode = ChatMode::SORTER;
                modeChosen = true;
            } else {
                printf("  Sorry, please type 'friend' or 'tutor' or 'sorter' (or 1 / 2 / 3 ).\n");
            }
        }
        printf("\n");
    }

    void run() {
        chooseMode();
        printBanner();

        if (mode == ChatMode::SORTER) {
            runSorterBot();   
            return;           
        }

        if (mode == ChatMode::TUTOR) {
            sora("Hello. I am Sora, Nice meeting you.What's your name?\n"
                 "  I have deep knowledge on arrays, linked lists, trees, graphs, sorting,\n"
                 "  searching, dynamic programming, and more. ");
        } else {
            sora("Hi there! I'm Sora. Let's just have a conversation. What's your name?");
        }

        char buf[1024];

        while (running) {
            printf("  You  : ");
            fflush(stdout);

            if (!fgets(buf, sizeof(buf), stdin)) break;

            int ilen = (int)strlen(buf);
            while (ilen > 0 && (buf[ilen-1] == '\n' || buf[ilen-1] == '\r'))
                buf[--ilen] = '\0';

            SoraString input(buf);
            input = input.trim();
            if (input.empty()) continue;

            SoraString low = input.toLower().trim();

            if (isFarewell(low)) {
                SoraString bye("Goodbye");
                if (nameKnown) { bye += ", "; bye += userName; }
                bye += ". The session had ";
                char tmp[16]; sprintf(tmp, "%d", turns);
                bye += tmp;
                bye += " turns. All data stored in linked list and stack has been freed.";
                sora(bye);
                running = false;
                break;
            }

            
            if (handleCommand(input)) continue;

            
            if (tryLearnName(input)) {
                SoraString r("Nice to meet you, ");
                r += userName;
                if (mode == ChatMode::TUTOR)
                    r += ". What DSA topic would you like to explore?";
                else
                    r += ". What would you like to chat about?";
                sora(r);
                history.append(input, r);
                undoStack.push(Interaction(input, r));
                turns++;
                continue;
            }

            SoraString answer;

            if (mode == ChatMode::TUTOR) {
                
                SoraString matchedTopic;
                answer = kb.query(input, &matchedTopic);

                if (!answer.empty()) {
                   
                    topicLog.appendIfNewLast(matchedTopic);
                    topicTree.insertTopic(matchedTopic);
                }

              
                if (answer.empty())
                    answer = greetingBase.query(input);

               
                if (answer.empty()) {
                    answer = SoraString("I do not have a specific entry for that query. "
                              "Try rephrasing or type 'topics' to see all topics I cover.\n"
                              "  Examples: 'What is a segment tree?'  |  'Explain Dijkstra'  |  'How does BST work?'");
                }
            } else {
                
                answer = friendBase.query(input);

                if (answer.empty()) {
                    answer = SoraString("That's interesting! Tell me more about this just "
                              "whatever's on your mind.");
                }
            }

            sora(answer);
            history.append(input, answer);
            undoStack.push(Interaction(input, answer));
            turns++;
        }

        printf("  Session ended. Goodbye.\n\n");
    }
};

