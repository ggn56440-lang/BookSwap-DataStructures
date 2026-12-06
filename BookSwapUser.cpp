#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

// ==========================================
// 1. USER CLASSES (Inheritance & Polymorphism)
// ==========================================

class User {
protected:
    string username;
    string password;

public:
    User() {}
    User(string u, string p) {
        username = u;
        password = p;
    }
    virtual ~User() {}

    string getUsername() { return username; }
    string getPassword() { return password; }

    // Pure virtual function (Polymorphism ke liye)
    virtual void showMenu() = 0; 
    
    virtual string toFileString() = 0;
    virtual string getRole() = 0;
};

// ------------------------------------------

class Buyer : public User {
public:
    Buyer() {}
    Buyer(string u, string p) : User(u, p) {}

    void showMenu() {
        int choice;
        do {
            cout << "\n===== Buyer Menu (" << username << ") =====\n";
            cout << "1. Buy Book (Coming Soon - Member 3)\n";
            cout << "2. Search Book (Coming Soon - Member 2)\n";
            cout << "3. Add My Book (Coming Soon - Member 2)\n";
            cout << "4. Edit My Book (Coming Soon - Member 2)\n";
            cout << "5. Delete My Book (Coming Soon - Member 2)\n";
            cout << "6. View Listing (Coming Soon - Member 3)\n";
            cout << "7. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: cout << "[TODO: Member 3 ka RequestQueue call hoga]\n"; break;
                case 2: cout << "[TODO: Member 2 ka BookList::search() call hoga]\n"; break;
                case 3: cout << "[TODO: Member 2 ka BookList::addBook() call hoga]\n"; break;
                case 4: cout << "[TODO: Member 2 ka BookList::editBook() call hoga]\n"; break;
                case 5: cout << "[TODO: Member 2 ka BookList::deleteBook() call hoga]\n"; break;
                case 6: cout << "[TODO: Member 3 ka SortedView call hoga]\n"; break;
                case 7: cout << "Logging out...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 7);
    }

    string toFileString() {
        return username + "|" + password + "|Buyer";
    }
    string getRole() { return "Buyer"; }
};

// ------------------------------------------

class Admin : public User {
public:
    Admin() {}
    Admin(string u, string p) : User(u, p) {}

    void showMenu() {
        int choice;
        do {
            cout << "\n===== Admin Menu =====\n";
            cout << "1. Moderate Books (Coming Soon - Member 2)\n";
            cout << "2. Process Buy Requests (Coming Soon - Member 3)\n";
            cout << "3. View Activity Logs (Coming Soon - Member 3)\n";
            cout << "4. View All Users\n";
            cout << "5. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: cout << "[TODO: Member 2 ka moderation function]\n"; break;
                case 2: cout << "[TODO: Member 3 ka RequestQueue::processNext()]\n"; break;
                case 3: cout << "[TODO: Member 3 ka ActivityStack::display()]\n"; break;
                case 4: cout << "[TODO: UserList::displayAll() check below]\n"; break;
                case 5: cout << "Logging out...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 5);
    }

    string toFileString() {
        return username + "|" + password + "|Admin";
    }
    string getRole() { return "Admin"; }
};

// ==========================================
// 2. USER LIST (File Handling)
// ==========================================

class UserList {
private:
    vector<User*> users;

public:
    ~UserList() {
        for (int i = 0; i < users.size(); i++)
            delete users[i];
    }

    void addUser(User* u) {
        users.push_back(u);
    }

    User* findByUsername(string username) {
        for (int i = 0; i < users.size(); i++) {
            if (users[i]->getUsername() == username)
                return users[i];
        }
        return NULL;
    }

    bool usernameExists(string username) {
        return findByUsername(username) != NULL;
    }

    void displayAll() {
        cout << "\n===== All Users =====\n";
        for (int i = 0; i < users.size(); i++) {
            cout << i + 1 << ". " << users[i]->getUsername()
                 << " (" << users[i]->getRole() << ")\n";
        }
        if (users.empty()) cout << "No users found.\n";
    }

    void loadFromFile(string filename) {
        ifstream fin(filename.c_str());
        if (!fin) return; // Agar file nahi hai toh quietly return ho jao

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string uname, pass, role;
            getline(ss, uname, '|');
            getline(ss, pass, '|');
            getline(ss, role, '|');

            if (role == "Buyer") users.push_back(new Buyer(uname, pass));
            else if (role == "Admin") users.push_back(new Admin(uname, pass));
        }
        fin.close();
        cout << "Users loaded successfully: " << users.size() << "\n";
    }

    void saveToFile(string filename) {
        ofstream fout(filename.c_str());
        if (!fout) return;
        for (int i = 0; i < users.size(); i++) {
            fout << users[i]->toFileString() << "\n";
        }
        fout.close();
    }
};

// ==========================================
// 3. AUTH MANAGER (Register / Login)
// ==========================================

class AuthManager {
private:
    UserList* userList;

public:
    AuthManager(UserList* ul) {
        userList = ul;
    }

    void registerUser() {
        string uname, pass;
        cout << "\n===== Register New Buyer =====\n";
        cout << "Enter username: ";
        cin >> uname;

        if (userList->usernameExists(uname)) {
            cout << "Error: Username already exists!\n";
            return;
        }

        cout << "Enter password: ";
        cin >> pass;

        if (pass.length() < 4) {
            cout << "Error: Password must be at least 4 characters!\n";
            return;
        }

        userList->addUser(new Buyer(uname, pass));
        cout << "Registration successful! You can now login.\n";
    }

    User* login() {
        string uname, pass;
        cout << "\n===== Login =====\n";
        cout << "Enter username: ";
        cin >> uname;
        cout << "Enter password: ";
        cin >> pass;

        // Hardcoded Admin Check
        if (uname == "admin" && pass == "admin123") {
            User* existingAdmin = userList->findByUsername("admin");
            if (existingAdmin == NULL) {
                Admin* admin = new Admin("admin", "admin123");
                userList->addUser(admin);
                cout << "Admin login successful!\n";
                return admin;
            }
            cout << "Admin login successful!\n";
            return existingAdmin;
        }

        // Regular User Check
        User* u = userList->findByUsername(uname);
        if (u != NULL && u->getPassword() == pass) {
            cout << "Login successful! Welcome, " << uname << "\n";
            return u;
        }

        cout << "Error: Invalid username or password!\n";
        return NULL;
    }
};

// ==========================================
// 4. MAIN FUNCTION
// ==========================================

int main() {
    UserList userList;
    userList.loadFromFile("users.txt"); // File se data load kiya

    AuthManager auth(&userList);

    int choice;
    do {
        cout << "\n========================================\n";
        cout << "        Welcome to BookSwap\n";
        cout << "========================================\n";
        cout << "1. Register (Buyer)\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                auth.registerUser();
                break;

            case 2: {
                User* loggedIn = auth.login();
                if (loggedIn != NULL) {
                    loggedIn->showMenu(); // Polymorphism in action!
                }
                break;
            }

            case 3:
                cout << "Saving data and exiting...\n";
                userList.saveToFile("users.txt"); // Data file mein save kiya
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
