#include <iostream>
#include <string>
#include <vector>
#include <iterator>

using namespace std;


// Genre enumeration

enum Genre { fiction, nonfiction, periodical, biography, children };

string genreToString(Genre g) {
    switch (g) {
        case fiction:    return "fiction";
        case nonfiction: return "nonfiction";
        case periodical: return "periodical";
        case biography:  return "biography";
        case children:   return "children";
    }
    return "unknown";
}


// Date (own simple class of time)

class Date {
private:
    int day;
    int month;
    int year;
public:
    Date() : day(1), month(1), year(2000) {}
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }

    friend ostream& operator<<(ostream& os, const Date& d) {
        os << d.day << "/" << d.month << "/" << d.year;
        return os;
    }
};


// Book

class Book {
private:
    string ISBN;
    string Title;
    string Author;
    int copyright_date;
    bool checked_out;
    Genre genre;

public:
    Book() : ISBN(""), Title(""), Author(""), copyright_date(0),
             checked_out(false), genre(fiction) {}

    Book(string isbn, string title, string author, int copyright, Genre g)
        : ISBN(isbn), Title(title), Author(author), copyright_date(copyright),
          checked_out(false), genre(g) {}

    // getters
    string getISBN() const { return ISBN; }
    string getTitle() const { return Title; }
    string getAuthor() const { return Author; }
    int getCopyright() const { return copyright_date; }
    bool isCheckedOut() const { return checked_out; }
    Genre getGenre() const { return genre; }

    // check out / check in
    void checkOut() { checked_out = true; }
    void checkIn() { checked_out = false; }

    // two books are equal if they have the same ISBN
    bool operator==(const Book& b) const { return ISBN == b.ISBN; }
    
    //two books are not equal if their ISBN in not equal 
    bool operator!=(const Book& b) const { return !(ISBN == b.ISBN); }

    //operator overloading to display  title, author, ISBN and genre, each on its own line
    friend ostream& operator<<(ostream& os, const Book& b) {
        os << "Title : " << b.Title << endl;
        os << "Author: " << b.Author << endl;
        os << "ISBN  : " << b.ISBN << endl;
        os << "Genre : " << genreToString(b.genre) << endl;
        return os;
    }
};


// Patron

class Patron {
private:
    string user_name;
    string card_number;
    int owed_fees;

public:
    Patron() : user_name(""), card_number(""), owed_fees(0) {}
    Patron(string name, string card, int fees = 0)
        : user_name(name), card_number(card), owed_fees(fees) {}

    // getter functions
    string getUserName() const { return user_name; }
    string getCardNumber() const { return card_number; }
    int getOwedFees() const { return owed_fees; }

    // function to check if user owes us money 
    bool owesFees() const { return owed_fees > 0; }

    // setter function to set owed fees
    void setOwedFees(int fees) { owed_fees = fees; }
};


// Transaction

enum Activity { CHECK_OUT, CHECK_IN };

class Transaction {
private:
    Book book;
    Patron patron;
    Activity activity;
    Date date;

public:
    Transaction(const Book& b, const Patron& p, Activity a, const Date& d)
        : book(b), patron(p), activity(a), date(d) {}

    //getter functions
    Book getBook() const { return book; }
    Patron getPatron() const { return patron; }
    Activity getActivity() const { return activity; }
    Date getDate() const { return date; }
};


// Library

class Library {
private:
    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    // returns index of the book (same ISBN) or -1
    int findBook(const Book& b) const {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i] == b) return i;
        return -1;
    }

    // returns index of the patron (same card number) or -1
    int findPatron(const Patron& p) const {
        for (int i = 0; i < (int)patrons.size(); i++)
            if (patrons[i].getCardNumber() == p.getCardNumber()) return i;
        return -1;
    }

public:
    void addBook(const Book& b) {
        if (findBook(b) != -1) {
            cout << "Error: a book with ISBN " << b.getISBN()
                 << " is already in the library." << endl;
            return;
        }
        books.push_back(b);
    }

    void addPatron(const Patron& p) {
        if (findPatron(p) != -1) {
            cout << "Error: patron with card " << p.getCardNumber()
                 << " already exists." << endl;
            return;
        }
        patrons.push_back(p);
    }

    bool checkOutBook(const Book& b, const Patron& p, const Date& d) {
        int bi = findBook(b);
        int pi = findPatron(p);

        if (bi == -1) {
            cout << "Error: book is not in the library." << endl;
            return false;
        }
        if (pi == -1) {
            cout << "Error: patron is not a member of the library." << endl;
            return false;
        }
        if (books[bi].isCheckedOut()) {
            cout << "Error: book is already checked out." << endl;
            return false;
        }
        if (patrons[pi].owesFees()) {
            cout << "Error: " << patrons[pi].getUserName()
                 << " owes fees (" << patrons[pi].getOwedFees() << ")." << endl;
            return false;
        }

        books[bi].checkOut();
        transactions.push_back(Transaction(books[bi], patrons[pi], CHECK_OUT, d));
        return true;
    }

    bool checkInBook(const Book& b, const Patron& p, const Date& d) {
        int bi = findBook(b);
        int pi = findPatron(p);

        if (bi == -1 || pi == -1) {
            cout << "Error: book or patron is not in the library." << endl;
            return false;
        }
        if (!books[bi].isCheckedOut()) {
            cout << "Error: book is not checked out." << endl;
            return false;
        }

        books[bi].checkIn();
        transactions.push_back(Transaction(books[bi], patrons[pi], CHECK_IN, d));
        return true;
    }

    // names of all patrons who owe fees
    vector<string> patronsOwingFees() const {
        vector<string> names;
        for (int i = 0; i < (int)patrons.size(); i++)
            if (patrons[i].owesFees())
                names.push_back(patrons[i].getUserName());
        return names;
    }

    int transactionCount() const { return (int)transactions.size(); }
};


// Main function to test

int main() {
    Library lib;

    Book b1("111-A", "The Hobbit", "J.R.R. Tolkien", 1937, fiction);
    Book b2("222-B", "Cosmos", "Carl Sagan", 1980, nonfiction);
    lib.addBook(b1);
    lib.addBook(b2);

    Patron alice("Alice", "C001");
    Patron bob("Bob", "C002", 15);
    lib.addPatron(alice);
    lib.addPatron(bob);

    cout << b1 << endl;
    cout << "b1 == b2 ? " << (b1 == b2) << endl;
    cout << "b1 != b2 ? " << (b1 != b2) << endl << endl;

    Date today(15, 11, 2026);
    cout << "On : " <<today <<endl;
    cout << endl;

    cout << "Alice checks out The Hobbit: "
         << (lib.checkOutBook(b1, alice, today) ? "OK" : "FAILED") << endl;
    cout << "Alice checks out The Hobbit again: "
         << (lib.checkOutBook(b1, alice, today) ? "OK" : "FAILED") << endl;
    cout << "Bob checks out Cosmos: "
         << (lib.checkOutBook(b2, bob, today) ? "OK" : "FAILED") << endl;
    cout << "Alice returns The Hobbit: "
         << (lib.checkInBook(b1, alice, today) ? "OK" : "FAILED") << endl;

    cout << endl << "Patrons who owe fees:" << endl;
    vector<string> owing = lib.patronsOwingFees();
    for (int i = 0; i < (int)owing.size(); i++)
        cout << " - " << owing[i] << endl;

    cout << "Transactions recorded: " << lib.transactionCount() << endl;
    return 0;
}
