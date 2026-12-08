#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// Returns the current date and time as a simple text value.
string getCurrentTime() {
    time_t currentTime = time(NULL);
    string timeText = ctime(&currentTime);

    // ctime adds a newline at the end. Remove it for cleaner display.
    if (!timeText.empty() && timeText[timeText.length() - 1] == '\n') {
        timeText.erase(timeText.length() - 1);
    }

    return timeText;
}

// A node stores one activity and points to the next older activity.
class ActivityLogNode {
public:
    string activity;
    string dateTime;
    ActivityLogNode* next;

    ActivityLogNode(string activityText) {
        activity = activityText;
        dateTime = getCurrentTime();
        next = NULL;
    }
};

// Stack of activities. The most recent activity is at the top.
class ActivityLogStack {
private:
    ActivityLogNode* top;

public:
    ActivityLogStack() {
        top = NULL;
    }

    bool isEmpty() {
        return top == NULL;
    }

    void push(string activity) {
        ActivityLogNode* newNode = new ActivityLogNode(activity);
        newNode->next = top;
        top = newNode;
    }

    // Removes the newest activity and returns its details through parameters.
    bool pop(string& activity, string& dateTime) {
        if (isEmpty()) {
            return false;
        }

        ActivityLogNode* temp = top;
        activity = temp->activity;
        dateTime = temp->dateTime;
        top = top->next;
        delete temp;
        return true;
    }

    // Reads the newest activity without removing it.
    bool peek(string& activity, string& dateTime) {
        if (isEmpty()) {
            return false;
        }

        activity = top->activity;
        dateTime = top->dateTime;
        return true;
    }

    // Displays activities from newest to oldest.
    void display() {
        if (isEmpty()) {
            cout << "No activity logs are available." << endl;
            return;
        }

        ActivityLogNode* current = top;
        cout << "\n===== Activity Logs (Newest First) =====" << endl;

        while (current != NULL) {
            cout << current->dateTime << " - " << current->activity << endl;
            current = current->next;
        }
    }

    ~ActivityLogStack() {
        string activity;
        string dateTime;

        while (pop(activity, dateTime)) {
            // pop deletes each node while clearing the stack.
        }
    }
};

// A node stores one buyer's request for a book.
class BuyRequestNode {
public:
    int bookId;
    string buyerUsername;
    string dateTime;
    BuyRequestNode* next;

    BuyRequestNode(int id, string username) {
        bookId = id;
        buyerUsername = username;
        dateTime = getCurrentTime();
        next = NULL;
    }
};

// Queue of buy requests. The oldest request is processed first.
class BuyRequestQueue {
private:
    BuyRequestNode* front;
    BuyRequestNode* rear;

public:
    BuyRequestQueue() {
        front = NULL;
        rear = NULL;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(string buyerUsername, int bookId) {
        BuyRequestNode* newNode = new BuyRequestNode(bookId, buyerUsername);

        if (isEmpty()) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Removes the oldest request and returns its details through parameters.
    bool dequeue(int& bookId, string& buyerUsername, string& dateTime) {
        if (isEmpty()) {
            return false;
        }

        BuyRequestNode* temp = front;
        bookId = temp->bookId;
        buyerUsername = temp->buyerUsername;
        dateTime = temp->dateTime;

        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }

        delete temp;
        return true;
    }

    // Reads the oldest request without removing it.
    bool peek(int& bookId, string& buyerUsername, string& dateTime) {
        if (isEmpty()) {
            return false;
        }

        bookId = front->bookId;
        buyerUsername = front->buyerUsername;
        dateTime = front->dateTime;
        return true;
    }

    // Displays requests in the order they were received.
    void display() {
        if (isEmpty()) {
            cout << "There are no buy requests." << endl;
            return;
        }

        BuyRequestNode* current = front;
        cout << "\n===== Buy Requests (Oldest First) =====" << endl;

        while (current != NULL) {
            cout << "Book ID: " << current->bookId
                 << " | Buyer: " << current->buyerUsername
                 << " | Requested: " << current->dateTime << endl;
            current = current->next;
        }
    }

    ~BuyRequestQueue() {
        int bookId;
        string buyerUsername;
        string dateTime;

        while (dequeue(bookId, buyerUsername, dateTime)) {
            // dequeue deletes each node while clearing the queue.
        }
    }
};
