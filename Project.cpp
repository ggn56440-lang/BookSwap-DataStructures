#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

class Book {
private:
    int    bookId;
    string title;
    string author;
    double price;
    string owner;   
    bool   sold;    
    Book*  next;    

public:
    Book() {
        bookId = 0; 
		title = ""; 
		author = ""; 
		price = 0.0;
        owner = ""; 
		sold = false; 
		next = NULL;
    }

    Book(int id, string t, string a, double p, string o, bool s = false) {
        setBookId(id);
        setTitle(t);
        setAuthor(a);
        setPrice(p);
        setOwner(o);
        setSold(s);
        setNext(NULL);
    }

    // ---------- Getters ----------
    int    getBookId() const 
	{ 
	return bookId; 
	}
    string getTitle()  const 
	{ 
	return title;  
	}
    string getAuthor() const 
	{ 
	return author; 
	}
    double getPrice()  const 
	{ 
	return price;  
	}
    string getOwner()  const 
	{ 
	return owner;  
	}
    bool   isSold()    const 
	{ 
	return sold;   
	}
    Book*  getNext()   const 
	{ 
	return next;   
	}

    // ---------- Setters ----------
    void setBookId(int id)   
	{ 
	bookId = id; 
	}
    void setTitle(string t)  
	{
	 title  = t;  
	 }
    void setAuthor(string a) 
	{ 
	author = a;  
	}
    void setPrice(double p)  
	{ 
	price  = (p < 0) ? 0 : p; 
	}
    void setOwner(string o)  
	{ 
	owner  = o;  
	}
    void setSold(bool s)     
	{ 
	sold   = s;  
	}
    void setNext(Book* n)    
	{ 
	next   = n;  
	}

    // ---------- Display ----------
    void display() const {
        cout << left
             << setw(6)  << getBookId()
             << setw(28) << getTitle()
             << setw(22) << getAuthor()
             << setw(10) << fixed << setprecision(2) << getPrice()
             << setw(14) << getOwner()
             << (isSold() ? "SOLD" : "AVAILABLE")
             << endl;
    }
};

class BookList {
private:
    Book*  head;
    int    count;
    int    nextId;      
    string fileName;

    void clearList() 
	{
        Book* cur = head;
        while (cur != NULL) 
		{
            Book* temp = cur->getNext();
            delete cur;
            cur = temp;
        }
        head  = NULL;
        count = 0;
    }

    static string toLower(string s) 
	{
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }
    
    static string clean(string s) 
	{
        replace(s.begin(), s.end(), '|', '-');
        return s;
    }

    void printHeader() const 
	{
        cout << left
             << setw(6)  << "ID"
             << setw(28) << "TITLE"
             << setw(22) << "AUTHOR"
             << setw(10) << "PRICE"
             << setw(14) << "OWNER"
             << "STATUS" << endl;
        cout << string(90, '-') << endl;
    }

public:
    BookList(string file = "books.txt") 
	{
        head = NULL; 
		count = 0; 
		nextId = 1; 
		fileName = file;
    }

    ~BookList() 
	{ 
	clearList(); 
	}

    
    Book* addBook(string title, string author, double price, string owner) {
        Book* newBook = new Book(nextId++, clean(title), clean(author),
                                 price, clean(owner), false);
        if (head == NULL) {
            head = newBook;
        } 
		else 
		{
            Book* cur = head;
            while (cur->getNext() != NULL)
                cur = cur->getNext();
            cur->setNext(newBook);
        }
        count++;
        return newBook;
    }

    Book* findById(int id) const 
	{
        Book* cur = head;
        while (cur != NULL) 
		{
            if (cur->getBookId() == id)
                return cur;
            cur = cur->getNext();
        }
        return NULL;
    }

    bool editBook(int id, string title, string author, double price,
                  string requester, bool isAdmin = false) {
        Book* b = findById(id);
        if (b == NULL) 
		{
            cout << "Book ID " << id << " not found."<<endl;
            return false;
        }
        if (!isAdmin && b->getOwner() != requester) 
		{
            cout << "You can only edit your own books."<<endl;
            return false;
        }
        if (!isAdmin && b->isSold()) 
		{
            cout << "Sold books cannot be edited."<<endl;
            return false;
        }
        b->setTitle(clean(title));
        b->setAuthor(clean(author));
        b->setPrice(price);
        return true;
    }

    bool deleteBook(int id, string requester, bool isAdmin = false) 
	{
        Book* cur  = head;
        Book* prev = NULL;

        while (cur != NULL && cur->getBookId() != id) 
		{
            prev = cur;
            cur  = cur->getNext();
        }
        if (cur == NULL) 
		{
            cout << "Book ID " << id << " not found:"<<endl;
            return false;
        }
        if (!isAdmin && cur->getOwner() != requester) 
		{
            cout << "You can only delete your own books."<<endl;
            return false;
        }

        if (prev == NULL) 
		{
			head = cur->getNext(); 
		}       
        else {
        	prev->setNext(cur->getNext());
		}              

        delete cur;
        count--;
        return true;
    }


    void search(string keyword) const 
	{
        string key = toLower(keyword);
        bool found = false;

        Book* cur = head;
        while (cur != NULL) 
		{
            if (toLower(cur->getTitle()).find(key)  != string::npos ||
                toLower(cur->getAuthor()).find(key) != string::npos) 
				{
                if (!found) 
				{ 
				printHeader(); found = true; 
				}
                cur->display();
            }
            cur = cur->getNext();
        }
        if (!found)
            cout << "\"" << keyword << "\" No book found."<<endl;
    }

  
    void display() const 
	{
        if (head == NULL) 
		{
            cout << "No books are currently available."<<endl;
            return;
        }
        printHeader();
        Book* cur = head;
        while (cur != NULL) 
		{
            cur->display();
            cur = cur->getNext();
        }
        cout << "Total books: " << count << endl;
    }

    void displayAvailable() const 
	{
        bool found = false;
        Book* cur = head;
        while (cur != NULL) 
		{
            if (!cur->isSold()) 
			{
                if (!found) 
				{ 
				printHeader(); found = true; 
				}
                cur->display();
            }
            cur = cur->getNext();
        }
        if (!found) cout << "No books are currently available."<<endl;
    }

    void displayByOwner(string owner) const 
	{
        bool found = false;
        Book* cur = head;
        while (cur != NULL) 
		{
            if (cur->getOwner() == owner) 
			{
                if (!found) 
				{ 
				printHeader(); found = true; 
				}
                cur->display();
            }
            cur = cur->getNext();
        }
        if (!found) cout << owner << " No books available."<<endl;
    }

    bool adminDeleteBook(int id) 
	{
        return deleteBook(id, "admin", true);
    }

    bool adminEditBook(int id, string title, string author, double price) {
        return editBook(id, title, author, price, "admin", true);
    }

    bool markAsSold(int id) 
	{
        Book* b = findById(id);
        if (b == NULL || b->isSold())
            return false;
        b->setSold(true);
        return true;
    }

    bool isAvailable(int id) const 
	{
        Book* b = findById(id);
        return (b != NULL && !b->isSold());
    }

    Book* getHead() const 
	{ 
	return head; 
	}    
    void  setHead(Book* h) 
	{
	 head = h; 
	 }       
    int   getCount() const 
	{
	 return count; 
	 }

   
    bool saveBooks() const 
	{
        ofstream fout(fileName.c_str());
        if (!fout) 
		{
            cout << "Error: " << fileName << " Failed to save."<<endl;
            return false;
        }
        Book* cur = head;
        while (cur != NULL) 
		{
            fout << cur->getBookId() << "|"
                 << cur->getTitle()  << "|"
                 << cur->getAuthor() << "|"
                 << cur->getPrice()  << "|"
                 << cur->getOwner()  << "|"
                 << (cur->isSold() ? 1 : 0) << endl;
            cur = cur->getNext();
        }
        fout.close();
        return true;
    }

    bool loadBooks() 
	{
        ifstream fin(fileName.c_str());
        if (!fin) 
		{
            cout << fileName << " File not found. A new file will be created when you save."<<endl;
            return false;
        }

        clearList();
        nextId = 1;

        Book* tail = NULL;
        string line;

        while (getline(fin, line)) 
		{
            if (line.empty()) 
			continue;

            stringstream ss(line);
            string sId, title, author, sPrice, owner, sSold;
            getline(ss, sId,    '|');
            getline(ss, title,  '|');
            getline(ss, author, '|');
            getline(ss, sPrice, '|');
            getline(ss, owner,  '|');
            getline(ss, sSold,  '|');

            try {
                int    id    = stoi(sId);
                double price = stod(sPrice);
                bool   sold  = (stoi(sSold) == 1);

                Book* b = new Book(id, title, author, price, owner, sold);

                if (head == NULL) head = b;
                else              tail->setNext(b);
                tail = b;

                count++;
                if (id >= nextId) nextId = id + 1;
            } catch (...) {
                cout << "Some error occurred: " << line << endl;
            }
        }
        fin.close();
        return true;
    }
};

int main() 
{
    BookList list("books.txt");
    list.loadBooks();

    string user;
    cout << "Enter Username (For Admin Enter 'admin'): ";
    getline(cin, user);
    bool isAdmin = (user == "admin");

    int choice;
    do 
	{
        cout << "\n===== BOOK MANAGEMENT =====\n"
             << "1. Add Book\n"
             << "2. Edit Book\n"
             << "3. Delete Book\n"
             << "4. Search Book\n"
             << "5. Display All Books\n"
             << "6. Display Available Books\n"
             << "7. My Books\n"
             << "8. Find By ID\n"
             << "9. Admin: Delete Inappropriate Book\n"
             << "0. Save & Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) break;
        cin.ignore(1000, '\n');

        if (choice == 1) 
		{
            string t, a; double p;
            cout << "Title: ";  getline(cin, t);
            cout << "Author: "; getline(cin, a);
            cout << "Price: ";  cin >> p; cin.ignore(1000, '\n');
            Book* b = list.addBook(t, a, p, user);
            cout << "Book added successfully. ID = " << b->getBookId() << endl;
        }
        else if (choice == 2) 
		{
            int id; string t, a; double p;
            cout << "Book ID: "; cin >> id; cin.ignore(1000, '\n');
            cout << "New Title: ";  getline(cin, t);
            cout << "New Author: "; getline(cin, a);
            cout << "New Price: ";  cin >> p; cin.ignore(1000, '\n');
            if (list.editBook(id, t, a, p, user, isAdmin))
                cout << "Book updated successfully."<<endl;
        }
        else if (choice == 3) 
		{
            int id;
            cout << "Book ID: "; cin >> id; cin.ignore(1000, '\n');
            if (list.deleteBook(id, user, isAdmin))
                cout << "Book deleted successfully."<<endl;
        }
        else if (choice == 4) 
		{
            string key;
            cout << "Enter Title or Author : "; getline(cin, key);
            list.search(key);
        }
        else if (choice == 5) 
		{
            list.display();
        }
        else if (choice == 6) 
		{
            list.displayAvailable();
        }
        else if (choice == 7) 
		{
            list.displayByOwner(user);
        }
        else if (choice == 8) 
		{
            int id;
            cout << "Book ID: "; cin >> id; cin.ignore(1000, '\n');
            Book* b = list.findById(id);
            if (b) 
			{ 
			cout << endl; b->display(); 
			}
            else   cout << "Book not found."<<endl;
        }
        else if (choice == 9) 
		{
            if (!isAdmin) 
			{
                cout << "This option is only for Admins"<<endl;
            } 
			else 
			{
                int id;
                cout << "Book ID to be deleted: "; cin >> id; cin.ignore(1000, '\n');
                if (list.adminDeleteBook(id))
                    cout << "The admin has deleted the listing."<<endl;
            }
        }
        else if (choice != 0) 
		{
            cout << "Wrong choice!"<<endl;
        }
    } 
	while (choice != 0);

    if (list.saveBooks())
        cout << "Data is saved in books.txt "<<endl;
    return 0;
}
