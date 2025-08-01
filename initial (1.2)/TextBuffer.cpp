#include "TextBuffer.h"

// ----------------- DoublyLinkedList -----------------
// Node class for DoublyLinkedList
template <typename T>
class DoublyLinkedList<T>::Node {
public:
    T data;      // stored value
    Node* prev;  // pointer to previous node
    Node* next;  // pointer to next node

    // constructor initializes data and sets prev/next to null
    Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
};

// Constructor
template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() {
    head = nullptr;  // no first node
    tail = nullptr;  // no last node
    count = 0;       // size = 0
}

// Destructor
template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    Node* curr = head;            // start from head
    while (curr != nullptr) {     // traverse until the end
        Node* temp = curr;        // store current node
        curr = curr->next;        // move to next node
        delete temp;              // delete current node
    }
}

// Insert a new node with given data at the head of the list
template <typename T>
void DoublyLinkedList<T>::insertAtHead(T data) {
    Node* newNode = new Node(data);  // create new node
    newNode->next = head;            // link new node to current head
    newNode->prev = nullptr;         // new head has no previous node

    if (head != nullptr) {
        head->prev = newNode;        // update old head's prev
    }
    head = newNode;                  // set new node as head

    if (tail == nullptr) {
        tail = newNode;              // if list was empty, tail also points to new node
    }

    count++;                         // increment size
}

// Insert a new node at the tail (end) of the list
template <typename T>
void DoublyLinkedList<T>::insertAtTail(T data) {
    Node* newNode = new Node(data); // create node
    newNode->prev = tail;           // link back to current tail
    newNode->next = nullptr;        // new tail has no next

    if (tail != nullptr) {          // non-empty: stitch old tail -> new node
        tail->next = newNode;
    }
    tail = newNode;                 // update tail

    if (head == nullptr) {          // empty list case: head = tail
        head = newNode;
    }

    count++;                        // increase size
}

// Insert a new node at a specific index (0..count)
// Throws out_of_range if index is invalid
template <typename T>
void DoublyLinkedList<T>::insertAt(int index, T data) {
    if (index < 0 || index > count) {
        throw std::out_of_range("Index is invalid!");
    }

    if (index == 0) {               // insert at head
        insertAtHead(data);
        return;
    }

    if (index == count) {           // insert at tail
        insertAtTail(data);
        return;
    }

    // traverse to node currently at position 'index'
    Node* curr = head;
    for (int i = 0; i < index; ++i) {
        curr = curr->next;
    }

    // insert new node before 'curr'
    Node* newNode = new Node(data);
    newNode->prev = curr->prev;
    newNode->next = curr;

    curr->prev->next = newNode;     // link previous node -> new
    curr->prev = newNode;           // link new -> curr

    count++;                        // update size
}

// Delete the node at a specific index (0..count-1)
// Throws out_of_range if index is invalid
template <typename T>
void DoublyLinkedList<T>::deleteAt(int index) {
    if (index < 0 || index >= count) {
        throw std::out_of_range("Index is invalid!");
    }

    // traverse to the node at 'index'
    Node* curr = head;
    for (int i = 0; i < index; ++i) {
        curr = curr->next;
    }

    // relink neighbors around 'curr'
    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;   // bridge previous -> next
    } else {
        head = curr->next;               // removing head
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;   // bridge next -> previous
    } else {
        tail = curr->prev;               // removing tail
    }

    delete curr;   // free node
    count--;       // decrease size
}

// Get reference to element at index (0..count-1); throws if out of range
template <typename T>
T& DoublyLinkedList<T>::get(int index) const {
    if (index < 0 || index >= count)
        throw out_of_range("Index is invalid!");

    Node* curr = head;              // start at head
    for (int i = 0; i < index; ++i) // advance to target node
        curr = curr->next;

    return curr->data;              // return element by reference
}


// Return the index of the first node equal to 'item'; -1 if not found
template <typename T>
int DoublyLinkedList<T>::indexOf(T item) const {
    Node* curr = head;
    int index = 0;
    while (curr != nullptr) {        // linear scan
        if (curr->data == item) {
            return index;            // found
        }
        curr = curr->next;
        index++;
    }
    return -1;                       // not found
}

// Check if the list contains a node equal to 'item'
template <typename T>
bool DoublyLinkedList<T>::contains(T item) const {
    Node* curr = head;
    while (curr != nullptr) {      // linear scan
        if (curr->data == item) {
            return true;           // found
        }
        curr = curr->next;
    }
    return false;                  // not found
}

// Size
template <typename T>
int DoublyLinkedList<T>::size() const {
    return count;
}
// Reverse the list by swapping prev/next for every node
template <typename T>
void DoublyLinkedList<T>::reverse() {
    Node* current = head;
    Node* temp = nullptr;

    while (current != nullptr) {
        temp = current->prev;          // save old prev
        current->prev = current->next; // swap prev and next
        current->next = temp;
        current = current->prev;       // move to original next
    }

    if (temp != nullptr) {
        head = temp->prev;             // set new head (was old tail)
    }
}

// Convert to String
template <typename T>
std::string DoublyLinkedList<T>::toString(std::string (*convert2str)(T&)) const {
    std::string result = "[";
    Node* current = head;

    while (current != nullptr) {
        if (convert2str) {                 // custom element -> string
            result += convert2str(current->data);
        } else {                           // default formatting
            std::ostringstream oss;
            oss.precision(6);              // 6 decimals for floating types
            oss << std::fixed << current->data;
            result += oss.str();
        }

        if (current->next != nullptr) {
            result += ", ";                // separator
        }
        current = current->next;
    }

    result += "]";
    return result;
}

// ----------------- TextBuffer -----------------
TextBuffer::TextBuffer() {
    cursorPos = 0;
    historyManager = new HistoryManager();
}

TextBuffer::~TextBuffer() {
    delete historyManager;
}

// Record a new action and invalidate the redo stack
void TextBuffer::addAction(const string &actionName, int pos, char ch) {
    historyManager->addAction(actionName, pos, ch); // push to undo/history
    historyManager->clearRedo();                    // clear redo after new action
}

// Insert character 'c' at cursor, record action, then advance cursor
void TextBuffer::insert(char c) {
    buffer.insertAt(cursorPos, c);      // modify buffer
    addAction("insert", cursorPos, c);  // log for undo/redo
    cursorPos++;                        // cursor moves after inserted char
}

// Delete the character immediately before the cursor
void TextBuffer::deleteChar() {
    if (cursorPos == 0) throw cursor_error();     // can't delete before start
    char deleted = buffer.get(cursorPos - 1);     // char to remove
    buffer.deleteAt(cursorPos - 1);               // remove from buffer
    addAction("delete", cursorPos - 1, deleted);  // log for undo/redo
    cursorPos--;                                  // cursor shifts left
}

// Move cursor one position left
void TextBuffer::moveCursorLeft() {
    if (cursorPos == 0) throw cursor_error();     // already at start
    addAction("move", cursorPos, 'L');           // log move action
    cursorPos--;                                 // shift left
}

// Move cursor one position right
void TextBuffer::moveCursorRight() {
    if (cursorPos >= buffer.size()) throw cursor_error(); // already at end
    addAction("move", cursorPos, 'R');                    // log move action
    cursorPos++;                                          // shift right
}

// Move cursor to an absolute index; record previous position if it changes
void TextBuffer::moveCursorTo(int index) {
    if (index < 0 || index > buffer.size()) throw out_of_range("Index is invalid!");
    if (cursorPos != index) {
        addAction("move", cursorPos, 'J'); // log jump from current position
    }
    cursorPos = index;                     // set new cursor position
}

// Return the whole buffer as a string
string TextBuffer::getContent() const {
    stringstream ss;
    for (int i = 0; i < buffer.size(); ++i) ss << buffer.get(i); // append each char
    return ss.str();
}

// Return current cursor position (0..buffer.size())
int TextBuffer::getCursorPos() const {
    return cursorPos;
}

// Find index of first occurrence of character c; -1 if not found
int TextBuffer::findFirstOccurrence(char c) const {
    for (int i = 0; i < buffer.size(); ++i)
        if (buffer.get(i) == c) return i;
    return -1;
}

// Return all indices where character c appears; write count, return new int[count] or nullptr
int* TextBuffer::findAllOccurrences(char c, int &count) const {
    count = 0;                                    // reset output count
    for (int i = 0; i < buffer.size(); ++i)       // first pass: count matches
        if (buffer.get(i) == c) count++;

    if (count == 0) return nullptr;               // no matches

    int* result = new int[count];                 // allocate result array
    int idx = 0;
    for (int i = 0; i < buffer.size(); ++i)       // second pass: fill indices
        if (buffer.get(i) == c) result[idx++] = i;

    return result;                                 // caller must delete[]
}

// Sort buffer ascending with rule: same letter -> uppercase before lowercase
// Before sorting, log per-character "sort_delete" actions (for undo reconstruction),
// then log a "sort" action with current cursor and move cursor to 0.
void TextBuffer::sortAscending() {
    int n = buffer.size();
    if (n <= 1) return;

    // record original content as individual delete actions (from tail to head)
    for (int i = n - 1; i >= 0; --i) {
        char originalChar = buffer.get(i);
        addAction("sort_delete", i, originalChar);
    }

    // bubble sort with case-insensitive compare; if equal, uppercase precedes lowercase
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            char& a = buffer.get(j);
            char& b = buffer.get(j + 1);

            bool swap = false;
            if (tolower(a) == tolower(b)) {
                if (islower(a) && isupper(b)) swap = true;  // lower after upper
            } else if (tolower(a) > tolower(b)) {
                swap = true;
            }

            if (swap) {
                char temp = a; a = b; b = temp; // swap adjacent
            }
        }
    }

    addAction("sort", cursorPos, '\0'); // record sort and cursor
    cursorPos = 0;                      // cursor resets to start
}

// Delete all occurrences of character c and log each deletion
void TextBuffer::deleteAllOccurrences(char c) {
    int positions[1000];  // temp array to store indices to delete (assumes <= 1000 chars)
    int posCount = 0;

    // collect indices of all matches (left->right)
    for (int i = 0; i < buffer.size(); ++i) {
        if (buffer.get(i) == c) positions[posCount++] = i;
    }

    bool deleted = false;

    // delete from right->left to keep indices valid
    for (int idx = posCount - 1; idx >= 0; --idx) {
        int i = positions[idx];
        char deletedChar = buffer.get(i);
        buffer.deleteAt(i);                    // remove char at i
        addAction("delete", i, deletedChar);   // log for undo
        deleted = true;
        if (cursorPos > i) cursorPos--;        // shift cursor if needed
    }

    if (deleted) cursorPos = 0;                // cursor to start if anything removed
}

// Undo the most recent action; push a corresponding entry to redo stack
void TextBuffer::undo() {
    if (!historyManager->canUndo()) return;

    Action act = historyManager->popUndo();  // last recorded action

    if (act.type == "insert") {
        // Undo insert: remove the char at pos, put cursor at pos
        if (act.pos >= 0 && act.pos < buffer.size())
            buffer.deleteAt(act.pos);
        cursorPos = act.pos;
        historyManager->pushRedo({"insert", act.pos, act.ch});
    }
    else if (act.type == "delete") {
        // Undo delete: reinsert the removed char, cursor after it
        if (act.pos >= 0 && act.pos <= buffer.size())
            buffer.insertAt(act.pos, act.ch);
        cursorPos = act.pos + 1;
        historyManager->pushRedo({"delete", act.pos, act.ch});
    }
    else if (act.type == "move") {
        // Undo move: restore previous cursor position
        int prevPos = cursorPos;
        cursorPos = act.pos;
        historyManager->pushRedo({"move", prevPos, 'J'});
    }
    else if (act.type == "sort") {
        // Undo sort: restore content captured by preceding sort_delete actions
        cursorPos = act.pos;  // restore cursor saved at sort time

        // clear current (sorted) buffer
        while (buffer.size() > 0) {
            buffer.deleteAt(0);
        }

        // gather consecutive sort_delete actions (they were logged tail->head)
        DoublyLinkedList<Action> tempActions;
        while (historyManager->canUndo()) {
            Action tempAct = historyManager->popUndo();
            if (tempAct.type == "sort_delete") {
                tempActions.insertAtTail(tempAct); // rebuild original left->right order
            } else {
                // non sort_delete: put back for future undos
                historyManager->addAction(tempAct.type, tempAct.pos, tempAct.ch);
                break;
            }
        }

        // restore original characters in order
        for (int i = 0; i < tempActions.size(); ++i) {
            Action restoreAct = tempActions.get(i);
            buffer.insertAt(i, restoreAct.ch);
        }

        historyManager->pushRedo({"sort", 0, '\0'}); // allow redo of sort
    }
}

// Redo the last undone action; logs a new action for future undo
void TextBuffer::redo() {
    if (!historyManager->canRedo()) return;   // nothing to redo

    Action act = historyManager->popRedo();   // get next redo action

    if (act.type == "insert") {
        // Redo insert: insert char at pos, cursor moves after it
        if (act.pos >= 0 && act.pos <= buffer.size())
            buffer.insertAt(act.pos, act.ch);
        cursorPos = act.pos + 1;
        historyManager->addAction("insert", act.pos, act.ch); // record for undo
    } 
    else if (act.type == "delete") {
        // Redo delete: remove char at pos, cursor stays at pos
        if (act.pos >= 0 && act.pos < buffer.size())
            buffer.deleteAt(act.pos);
        cursorPos = act.pos;
        historyManager->addAction("delete", act.pos, act.ch); // record for undo
    } 
    else if (act.type == "move") {
        // Redo move: set cursor to saved position; log jump from previous
        int prevPos = cursorPos;
        cursorPos = act.pos;
        historyManager->addAction("move", prevPos, 'J');
    }
    else if (act.type == "sort") {
        // Redo sort by performing sort again (also logs its own actions)
        sortAscending();
    }
}

// Print all actions currently stored in history manager (for debugging)
void TextBuffer::printHistory() const {
    historyManager->printHistory();
}


// =================== HistoryManager ===================

// HistoryManager constructor: init counters
TextBuffer::HistoryManager::HistoryManager() {
    actionCount = 0;
    redoCount = 0;
}

// trivial destructor (no dynamic allocation inside arrays)
TextBuffer::HistoryManager::~HistoryManager() {}

/// Add a new action to the undo stack; does NOT touch redo here
void TextBuffer::HistoryManager::addAction(const string &actionName, int cursorPos, char c) {
    actions[actionCount++] = {actionName, cursorPos, c};
}

/// Pop the most recent action from undo stack
TextBuffer::Action TextBuffer::HistoryManager::popUndo() {
    return actions[--actionCount];
}

/// Push an action onto the redo stack
void TextBuffer::HistoryManager::pushRedo(const Action &act) {
    redoActions[redoCount++] = act;
}

/// Pop the most recent action from redo stack
TextBuffer::Action TextBuffer::HistoryManager::popRedo() {
    return redoActions[--redoCount];
}

/// Clear all redo-able actions (called after any new action)
void TextBuffer::HistoryManager::clearRedo() {
    redoCount = 0;
}

/// Is there anything to undo?
bool TextBuffer::HistoryManager::canUndo() const {
    return actionCount > 0;
}

/// Is there anything to redo?
bool TextBuffer::HistoryManager::canRedo() const {
    return redoCount > 0;
}

/// Current size of the undo stack
int TextBuffer::HistoryManager::size() const {
    return actionCount;
}

/// Print undo history in format: [(type, pos, ch), ...]
void TextBuffer::HistoryManager::printHistory() const {
    cout << "[";
    for (int i = 0; i < actionCount; ++i) {
        cout << "(" << actions[i].type << ", " << actions[i].pos << ", " << actions[i].ch << ")";
        if (i != actionCount - 1) cout << ", ";
    }
    cout << "]" << endl;
}

/// Reset both undo and redo stacks
void TextBuffer::HistoryManager::reset() {
    actionCount = 0;
    redoCount = 0;
}


// Explicit template instantiation for char, string, int, double, float, and Point
template class DoublyLinkedList<char>;
template class DoublyLinkedList<string>;
template class DoublyLinkedList<int>;
template class DoublyLinkedList<double>;
template class DoublyLinkedList<float>;
template class DoublyLinkedList<Point>;