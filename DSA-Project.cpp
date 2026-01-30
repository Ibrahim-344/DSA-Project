
#include <iostream>
#include <fstream>
#include <string>

using namespace std;


class Book {
public:
    int bookID;
    string title;
    string author;
    string category;
    bool isIssued;
    string issuedTo;

    Book() : bookID(0), title(""), author(""), category(""), isIssued(false), issuedTo("") {}


    Book(int id, string t, string a, string c)
        : bookID(id), title(t), author(a), category(c), isIssued(false), issuedTo("") {}


    void display() const {
        cout << "ID: " << bookID
             << " | Title: " << title
             << " | Author: " << author
             << " | Category: " << category
             << " | Status: " << (isIssued ? "Issued to " + issuedTo : "Available")
             << endl;
    }


    Book(const Book& other) {
        bookID = other.bookID;
        title = other. title;
        author = other. author;
        category = other. category;
        isIssued = other.isIssued;
        issuedTo = other.issuedTo;
    }


    Book& operator=(const Book& other) {
        if (this != &other) {
            bookID = other.bookID;
            title = other.title;
            author = other.author;
            category = other.category;
            isIssued = other.isIssued;
            issuedTo = other.issuedTo;
        }
        return *this;
    }
};


struct Node {
    Book data;
    Node* next;

    Node(Book b) : data(b), next(NULL) {}
};

class LinkedList {
private:
    Node* head;
    int size;

public:
    LinkedList() : head(NULL), size(0) {}


    void addBook(Book book) {
        Node* newNode = new Node(book);

        if (head == NULL) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        size++;
        cout << "Book added successfully to linked list!" << endl;
    }


    bool deleteBook(int bookID) {
        if (head == NULL) {
            cout << "Library is empty!" << endl;
            return false;
        }


        if (head->data.bookID == bookID) {
            Node* temp = head;
            head = head->next;
            delete temp;
            size--;
            cout << "Book deleted successfully!" << endl;
            return true;
        }


        Node* current = head;
        while (current->next != NULL) {
            if (current->next->data.bookID == bookID) {
                Node* temp = current->next;
                current->next = current->next->next;
                delete temp;
                size--;
                cout << "Book deleted successfully!" << endl;
                return true;
            }
            current = current->next;
        }

        cout << "Book not found!" << endl;
        return false;
    }


    void displayAll() const {
        if (head == NULL) {
            cout << "No books in library!" << endl;
            return;
        }

        cout << "\n========== ALL BOOKS ==========\n";
        Node* temp = head;
        while (temp != NULL) {
            temp->data.display();
            temp = temp->next;
        }
        cout << "Total Books: " << size << endl;
        cout << "===============================\n";
    }


    Book* findBook(int bookID) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data.bookID == bookID) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return NULL;
    }


    Node* getHead() const {
        return head;
    }


    int getSize() const {
        return size;
    }


    ~LinkedList() {
        Node* current = head;
        while (current != NULL) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
};



struct StackNode {
    string transaction;
    StackNode* next;

    StackNode(string t) : transaction(t), next(NULL) {}
};

class StackHistory {
private:
    StackNode* top;
    int count;

public:
    StackHistory() : top(NULL), count(0) {}

    void push(string transaction) {
        StackNode* newNode = new StackNode(transaction);
        newNode->next = top;
        top = newNode;
        count++;
    }


    string pop() {
        if (isEmpty()) {
            return "";
        }

        StackNode* temp = top;
        string transaction = top->transaction;
        top = top->next;
        delete temp;
        count--;
        return transaction;
    }


    string peek() const {
        if (isEmpty()) {
            return "";
        }
        return top->transaction;
    }


    bool isEmpty() const {
        return top == NULL;
    }


    void displayHistory() const {
        if (isEmpty()) {
            cout << "No transaction history!" << endl;
            return;
        }

        cout << "\n========== TRANSACTION HISTORY (Recent First) ==========\n";
        StackNode* temp = top;
        int index = 1;
        while (temp != NULL) {
            cout << index++ << ".  " << temp->transaction << endl;
            temp = temp->next;
        }
        cout << "========================================================\n";
    }


    int getCount() const {
        return count;
    }

    // Destructor
    ~StackHistory() {
        while (!isEmpty()) {
            pop();
        }
    }
};


struct QueueNode {
    int bookID;
    string memberName;
    QueueNode* next;

    QueueNode(int id, string name) : bookID(id), memberName(name), next(NULL) {}
};

class QueueRequests {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    QueueRequests() : front(NULL), rear(NULL), count(0) {}

    // Enqueue a book request
    void enqueue(int bookID, string memberName) {
        QueueNode* newNode = new QueueNode(bookID, memberName);

        if (rear == NULL) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
        cout << "Request added to queue for " << memberName << endl;
    }


    bool dequeue(int& bookID, string& memberName) {
        if (isEmpty()) {
            return false;
        }

        QueueNode* temp = front;
        bookID = front->bookID;
        memberName = front->memberName;
        front = front->next;

        if (front == NULL) {
            rear = NULL;
        }

        delete temp;
        count--;
        return true;
    }


    bool isEmpty() const {
        return front == NULL;
    }


    void displayQueue() const {
        if (isEmpty()) {
            cout << "No pending requests!" << endl;
            return;
        }

        cout << "\n========== PENDING REQUESTS ==========\n";
        QueueNode* temp = front;
        int position = 1;
        while (temp != NULL) {
            cout << "Position " << position++
                 << ": " << temp->memberName
                 << " (Book ID: " << temp->bookID << ")" << endl;
            temp = temp->next;
        }
        cout << "======================================\n";
    }


    int getCount() const {
        return count;
    }


    ~QueueRequests() {
        while (!isEmpty()) {
            int id;
            string name;
            dequeue(id, name);
        }
    }
};



struct BSTNode {
    int bookID;
    Book* bookPtr;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int id, Book* ptr) : bookID(id), bookPtr(ptr), left(NULL), right(NULL) {}
};

class BSTBookIndex {
private:
    BSTNode* root;


    BSTNode* insertHelper(BSTNode* node, int bookID, Book* bookPtr) {
        if (node == NULL) {
            return new BSTNode(bookID, bookPtr);
        }

        if (bookID < node->bookID) {
            node->left = insertHelper(node->left, bookID, bookPtr);
        } else if (bookID > node->bookID) {
            node->right = insertHelper(node->right, bookID, bookPtr);
        }

        return node;
    }

    Book* searchHelper(BSTNode* node, int bookID) const {
        if (node == NULL) {
            return NULL;
        }

        if (bookID == node->bookID) {
            return node->bookPtr;
        } else if (bookID < node->bookID) {
            return searchHelper(node->left, bookID);
        } else {
            return searchHelper(node->right, bookID);
        }
    }

    void inorderHelper(BSTNode* node) const {
        if (node != NULL) {
            inorderHelper(node->left);
            cout << "Book ID: " << node->bookID << " indexed in BST" << endl;
            inorderHelper(node->right);
        }
    }


    void destroyTree(BSTNode* node) {
        if (node != NULL) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    BSTBookIndex() : root(NULL) {}


    void insert(int bookID, Book* bookPtr) {
        root = insertHelper(root, bookID, bookPtr);
    }


    Book* search(int bookID) const {
        return searchHelper(root, bookID);
    }


    void displayIndex() const {
        cout << "\n========== BST INDEX ==========\n";
        if (root == NULL) {
            cout << "BST is empty!" << endl;
        } else {
            inorderHelper(root);
        }
        cout << "===============================\n";
    }


    ~BSTBookIndex() {
        destroyTree(root);
    }
};



const int MAX_CATEGORIES = 20;

struct AdjListNode {
    int categoryIndex;
    AdjListNode* next;

    AdjListNode(int idx) : categoryIndex(idx), next(NULL) {}
};

class GraphCategories {
private:
    string categories[MAX_CATEGORIES];
    AdjListNode* adjList[MAX_CATEGORIES];
    int categoryCount;


    int findCategoryIndex(string category) const {
        for (int i = 0; i < categoryCount; i++) {
            if (categories[i] == category) {
                return i;
            }
        }
        return -1;
    }

public:
    GraphCategories() : categoryCount(0) {
        for (int i = 0; i < MAX_CATEGORIES; i++) {
            adjList[i] = NULL;
        }
    }


    void addCategory(string category) {
        if (categoryCount >= MAX_CATEGORIES) {
            cout << "Maximum categories reached!" << endl;
            return;
        }


        if (findCategoryIndex(category) != -1) {
            return;
        }

        categories[categoryCount] = category;
        categoryCount++;
    }


    void addRelationship(string cat1, string cat2) {
        int idx1 = findCategoryIndex(cat1);
        int idx2 = findCategoryIndex(cat2);

        if (idx1 == -1 || idx2 == -1) {
            cout << "One or both categories not found!" << endl;
            return;
        }

        AdjListNode* newNode1 = new AdjListNode(idx2);
        newNode1->next = adjList[idx1];
        adjList[idx1] = newNode1;


        AdjListNode* newNode2 = new AdjListNode(idx1);
        newNode2->next = adjList[idx2];
        adjList[idx2] = newNode2;
    }


    void displayNetwork() const {
        cout << "\n========== CATEGORY NETWORK (GRAPH) ==========\n";
        for (int i = 0; i < categoryCount; i++) {
            cout << categories[i] << " is related to: ";
            AdjListNode* temp = adjList[i];
            if (temp == NULL) {
                cout << "None";
            }
            while (temp != NULL) {
                cout << categories[temp->categoryIndex];
                temp = temp->next;
                if (temp != NULL) cout << ", ";
            }
            cout << endl;
        }
        cout << "==============================================\n";
    }


    void displayRelated(string category) const {
        int idx = findCategoryIndex(category);
        if (idx == -1) {
            cout << "Category not found!" << endl;
            return;
        }

        cout << "\nCategories related to " << category << ": ";
        AdjListNode* temp = adjList[idx];
        if (temp == NULL) {
            cout << "None" << endl;
        } else {
            while (temp != NULL) {
                cout << categories[temp->categoryIndex];
                temp = temp->next;
                if (temp != NULL) cout << ", ";
            }
            cout << endl;
        }
    }


    ~GraphCategories() {
        for (int i = 0; i < categoryCount; i++) {
            AdjListNode* current = adjList[i];
            while (current != NULL) {
                AdjListNode* next = current->next;
                delete current;
                current = next;
            }
        }
    }
};



class FileManager {
public:

    static void loadBooks(const string& filename, LinkedList& bookList, BSTBookIndex& bst) {
        ifstream file(filename. c_str());

        if (!file.is_open()) {
            cout << "Could not open " << filename << ". Starting with empty library." << endl;
            return;
        }

        int id;
        string title, author, category;

        while (file >> id) {
            file. ignore();
            getline(file, title);
            getline(file, author);
            getline(file, category);

            Book book(id, title, author, category);
            bookList.addBook(book);


            Book* bookPtr = bookList.findBook(id);
            if (bookPtr != NULL) {
                bst.insert(id, bookPtr);
            }
        }

        file.close();
        cout << "Books loaded from " << filename << endl;
    }

    static void saveBooks(const string& filename, LinkedList& bookList) {
        ofstream file(filename.c_str());

        if (! file.is_open()) {
            cout << "Error: Could not open " << filename << " for writing!" << endl;
            return;
        }

        Node* temp = bookList.getHead();
        while (temp != NULL) {
            file << temp->data.bookID << endl;
            file << temp->data.title << endl;
            file << temp->data.author << endl;
            file << temp->data.category << endl;
            temp = temp->next;
        }

        file.close();
        cout << "Books saved to " << filename << endl;
    }


    static void saveLog(const string& filename, const string& logEntry) {
        ofstream file(filename.c_str(), ios::app);

        if (!file.is_open()) {
            cout << "Error: Could not open log file!" << endl;
            return;
        }

        file << logEntry << endl;
        file.close();
    }


    static void initializeCategories(GraphCategories& graph) {

        graph.addCategory("Fiction");
        graph.addCategory("Science");
        graph.addCategory("History");
        graph.addCategory("Technology");
        graph.addCategory("Mathematics");
        graph.addCategory("Literature");
        graph.addCategory("Philosophy");


        graph.addRelationship("Fiction", "Literature");
        graph.addRelationship("Science", "Technology");
        graph.addRelationship("Science", "Mathematics");
        graph.addRelationship("Mathematics", "Technology");
        graph.addRelationship("History", "Philosophy");
        graph.addRelationship("Literature", "Philosophy");

        cout << "Category network initialized!" << endl;
    }
};



void displayMenu();
void addNewBook(LinkedList& bookList, BSTBookIndex& bst, GraphCategories& graph);
void deleteBook(LinkedList& bookList);
void searchBook(BSTBookIndex& bst);
void viewAllBooks(LinkedList& bookList);
void issueBook(LinkedList& bookList, BSTBookIndex& bst, QueueRequests& queue, StackHistory& history);
void returnBook(LinkedList& bookList, BSTBookIndex& bst, StackHistory& history);
void showHistory(StackHistory& history);
void showRequests(QueueRequests& queue);
void showCategoryNetwork(GraphCategories& graph);
void saveAndExit(LinkedList& bookList);



int main() {

    LinkedList bookList;
    BSTBookIndex bst;
    StackHistory history;
    QueueRequests queue;
    GraphCategories categoryGraph;

    cout << "=================================================\n";
    cout << "   SMART LIBRARY MANAGEMENT SYSTEM\n";
    cout << "   DSA Project - All Data Structures Demo\n";
    cout << "=================================================\n\n";


    FileManager::loadBooks("books.txt", bookList, bst);
    FileManager::initializeCategories(categoryGraph);

    int choice;
    bool running = true;

    while (running) {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                addNewBook(bookList, bst, categoryGraph);
                break;
            case 2:
                deleteBook(bookList);
                break;
            case 3:
                searchBook(bst);
                break;
            case 4:
                viewAllBooks(bookList);
                break;
            case 5:
                issueBook(bookList, bst, queue, history);
                break;
            case 6:
                returnBook(bookList, bst, history);
                break;
            case 7:
                showHistory(history);
                break;
            case 8:
                showRequests(queue);
                break;
            case 9:
                showCategoryNetwork(categoryGraph);
                break;
            case 10:
                bst.displayIndex();
                break;
            case 11:
                saveAndExit(bookList);
                running = false;
                break;
            default:
                cout << "Invalid choice!  Please try again.\n";
        }

        if (running) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
    }

    return 0;
}



void displayMenu() {
    cout << "\n=================================================\n";
    cout << "                  MAIN MENU\n";
    cout << "=================================================\n";
    cout << "1.   Add New Book            \n";
    cout << "2.  Delete Book              \n";
    cout << "3.  Search Book by ID        \n";
    cout << "4.  View All Books           \n";
    cout << "5.  Issue Book               \n";
    cout << "6.  Return Book              \n";
    cout << "7.  Show Transaction History \n";
    cout << "8.  Show Pending Requests    \n";
    cout << "9.  Show Category Network    \n";
    cout << "10. Show BST Index           \n";
    cout << "11. Save & Exit              \n";
    cout << "=================================================\n";
}

void addNewBook(LinkedList& bookList, BSTBookIndex& bst, GraphCategories& graph) {
    int id;
    string title, author, category;

    cout << "\n--- Add New Book ---\n";
    cout << "Enter Book ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, title);

    cout << "Enter Author: ";
    getline(cin, author);

    cout << "Enter Category: ";
    getline(cin, category);

    Book newBook(id, title, author, category);
    bookList.addBook(newBook);


    Book* bookPtr = bookList.findBook(id);
    if (bookPtr != NULL) {
        bst. insert(id, bookPtr);
    }


    graph.addCategory(category);

    cout << "\n✓ Book added successfully!\n";
}

void deleteBook(LinkedList& bookList) {
    int id;
    cout << "\n--- Delete Book ---\n";
    cout << "Enter Book ID to delete: ";
    cin >> id;

    bookList.deleteBook(id);
}

void searchBook(BSTBookIndex& bst) {
    int id;
    cout << "\n--- Search Book (using BST) ---\n";
    cout << "Enter Book ID to search: ";
    cin >> id;

    Book* book = bst.search(id);

    if (book != NULL) {
        cout << "\n✓ Book Found!\n";
        book->display();
    } else {
        cout << "\n✗ Book not found in BST!\n";
    }
}

void viewAllBooks(LinkedList& bookList) {
    bookList.displayAll();
}

void issueBook(LinkedList& bookList, BSTBookIndex& bst, QueueRequests& queue, StackHistory& history) {
    int id;
    string memberName;

    cout << "\n--- Issue Book ---\n";
    cout << "Enter Book ID: ";
    cin >> id;
    cin. ignore();

    cout << "Enter Member Name: ";
    getline(cin, memberName);


    Book* book = bst.search(id);

    if (book == NULL) {
        cout << "\n✗ Book not found!\n";
        return;
    }

    if (book->isIssued) {
        cout << "\n✗ Book is already issued!\n";
        cout << "Adding your request to the queue...\n";
        queue.enqueue(id, memberName);
    } else {
        book->isIssued = true;
        book->issuedTo = memberName;


        string transaction = "ISSUED: Book ID " + to_string(id) + " (" + book->title + ") to " + memberName;
        history. push(transaction);

        cout << "\n✓ Book issued successfully to " << memberName << "!\n";


        FileManager::saveLog("transaction_log.txt", transaction);
    }
}

void returnBook(LinkedList& bookList, BSTBookIndex& bst, StackHistory& history) {
    int id;

    cout << "\n--- Return Book ---\n";
    cout << "Enter Book ID: ";
    cin >> id;


    Book* book = bst.search(id);

    if (book == NULL) {
        cout << "\n✗ Book not found!\n";
        return;
    }

    if (! book->isIssued) {
        cout << "\n✗ This book was not issued!\n";
        return;
    }

    string previousHolder = book->issuedTo;
    book->isIssued = false;
    book->issuedTo = "";


    string transaction = "RETURNED: Book ID " + to_string(id) + " (" + book->title + ") by " + previousHolder;
    history.push(transaction);

    cout << "\n✓ Book returned successfully!\n";


    FileManager::saveLog("transaction_log.txt", transaction);
}

void showHistory(StackHistory& history) {
    history.displayHistory();
}

void showRequests(QueueRequests& queue) {
    queue. displayQueue();
}

void showCategoryNetwork(GraphCategories& graph) {
    graph.displayNetwork();

    cout << "\nWant to see related categories for a specific category? (y/n): ";
    char choice;
    cin >> choice;
    cin.ignore();

    if (choice == 'y' || choice == 'Y') {
        string category;
        cout << "Enter category name: ";
        getline(cin, category);
        graph.displayRelated(category);
    }
}

void saveAndExit(LinkedList& bookList) {
    FileManager::saveBooks("library_data.txt", bookList);
    cout << "\n=================================================\n";
    cout << "   Thank you for using Smart Library System!\n";
    cout << "   All data has been saved successfully.\n";
    cout << "=================================================\n";
}