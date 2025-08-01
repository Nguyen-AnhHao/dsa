#ifndef __TEXT_BUFFER_H__
#define __TEXT_BUFFER_H__

#include "main.h"

#define MAX_ACTIONS 1000

template <typename T>
class DoublyLinkedList {
    private:
    class Node;
    Node* head;     
    Node* tail;     
    int count;    
public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void insertAtHead(T data);
    void insertAtTail(T data);
    void insertAt(int index, T data);
    void deleteAt(int index);
    T& get(int index) const;
    int indexOf(T item) const;
    bool contains(T item) const;
    int size() const;
    void reverse();
    string toString(string (*convert2str)(T&) = 0) const;
};

class TextBuffer {
public:
    DoublyLinkedList<char> buffer;
    int cursorPos;

    struct Action {
        string type;
        int pos;
        char ch;
   
    };

    class HistoryManager {
    private:
        Action actions[MAX_ACTIONS];
        int actionCount;
        Action redoActions[MAX_ACTIONS];
        int redoCount;
    public:
        HistoryManager();
        ~HistoryManager();
        void addAction(const string &actionName, int cursorPos, char c);
        Action popUndo();
        void pushRedo(const Action& act);
        Action popRedo();
        void clearRedo();
        bool canUndo() const;
        bool canRedo() const;
        int size() const;
        void printHistory() const;
        void reset();

    };
private:
    HistoryManager* historyManager;

    void addAction(const string& actionName, int pos, char ch);

public:
    TextBuffer();
    ~TextBuffer();
    void insert(char c);
    void deleteChar();
    void moveCursorLeft();
    void moveCursorRight();
    void moveCursorTo(int index);
    string getContent() const;
    int getCursorPos() const;
    int findFirstOccurrence(char c) const;
    int* findAllOccurrences(char c, int &count) const;
    void sortAscending();
    void deleteAllOccurrences(char c);
    void undo();
    void redo();
    void printHistory() const;
};

#endif