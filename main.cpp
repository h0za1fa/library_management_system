#include <iostream>
#include <string>
using namespace std;

// Helper: Convert DD/MM/YYYY to integer YYYYMMDD for comparison
long parseDate(string date) {
    if (date.length() != 10) return -1;
    try {
        return stoi(date.substr(6,4))*10000 + stoi(date.substr(3,2))*100 + stoi(date.substr(0,2));
    } catch (...) { return -1; }
}

// ======================= Class Definitions =======================

class Publisher {
    int publisherId;
    string publisherName;
public:
    Publisher(int id=0, string name="") {
        this->publisherId = id;
        this->publisherName = name;
    }
    int getPublisherId() const { return publisherId; }
    string getName() const { return publisherName; }
    void setName(string name) { this->publisherName = name; }
    bool operator==(int id) const { return this->publisherId == id; }
    friend ostream& operator<<(ostream& os, const Publisher& p) {
        os << p.publisherId << "\t" << p.publisherName;
        return os;
    }
};

class Subject {
    int subjectId; string subjectName; int semester; float creditHrs;
public:
    Subject(int id=0, string name="", int sem=0, float credits=0)
        : subjectId(id), subjectName(name), semester(sem), creditHrs(credits) {}

    int getSubjectId() const { return subjectId; }
    void update(string name, int sem, float credits) {
        this->subjectName = name;
        this->semester = sem;
        this->creditHrs = credits;
    }
    bool operator==(int id) const { return this->subjectId == id; }
    friend ostream& operator<<(ostream& os, const Subject& s) {
        os << s.subjectId << "\t" << s.subjectName << "\t" << s.semester << "\t" << s.creditHrs;
        return os;
    }
};

class Student {
    int studentId;
    string studentName;
    static int idCounter;
public:
    Student() : studentId(0), studentName("") {}
    Student(string name) {
        this->studentId = ++idCounter;
        this->studentName = name;
    }
    Student(int id, string name) {
        this->studentId = id;
        this->studentName = name;
        if(id > idCounter) idCounter = id;
    }
    int getId() const { return studentId; }
    void setName(string name) { this->studentName = name; }
    bool operator==(int id) const { return this->studentId == id; }
    friend ostream& operator<<(ostream& os, const Student& s) {
        os << s.studentId << "\t" << s.studentName;
        return os;
    }
};
int Student::idCounter = 0;

class Book {
    int publisherId, subjectId, bookId, totalCopies;
    string title;
public:
    Book(int pid=0, int sid=0, int bid=0, string t="", int copies=0)
        : publisherId(pid), subjectId(sid), bookId(bid), title(t), totalCopies(copies) {}
    int getPublisherId() const { return publisherId; }
    int getSubjectId() const { return subjectId; }
    int getBookId() const { return bookId; }
    int getCopies() const { return totalCopies; }
    void update(string t, int copies) { this->title = t; this->totalCopies = copies; }
    bool match(int pid, int sid, int bid) const {
        return this->publisherId == pid && this->subjectId == sid && this->bookId == bid;
    }
    friend ostream& operator<<(ostream& os, const Book& b) {
        os << b.publisherId << "-" << b.subjectId << "-" << b.bookId << "\t" << b.title << "\tCopies: " << b.totalCopies;
        return os;
    }
};

class BookIssue {
    int publisherId, subjectId, bookId, studentId;
    string dateIssue;
public:
    BookIssue(int pid=0, int sid=0, int bid=0, int stid=0, string date="")
        : publisherId(pid), subjectId(sid), bookId(bid), studentId(stid), dateIssue(date) {}
    int getPublisherId() const { return publisherId; }
    int getSubjectId() const { return subjectId; }
    int getBookId() const { return bookId; }
    int getStudentId() const { return studentId; }
    string getDate() const { return dateIssue; }
    void setDate(string date) { this->dateIssue = date; }
    bool match(int pid, int sid, int bid, int stid) const {
        return publisherId == pid && subjectId == sid && bookId == bid && studentId == stid;
    }
    bool match(int pid, int sid, int bid) const {
        return publisherId == pid && subjectId == sid && bookId == bid;
    }
    friend ostream& operator<<(ostream& os, const BookIssue& bi) {
        os << bi.publisherId << "-" << bi.subjectId << "-" << bi.bookId << "\tStudent: " << bi.studentId << "\tDate: " << bi.dateIssue;
        return os;
    }
};

class BookReturn {
    int publisherId, subjectId, bookId, studentId;
    string dateReturn;
public:
    BookReturn(int pid=0, int sid=0, int bid=0, int stid=0, string date="")
        : publisherId(pid), subjectId(sid), bookId(bid), studentId(stid), dateReturn(date) {}
    void setDate(string date) { this->dateReturn = date; }
    bool match(int pid, int sid, int bid, int stid) const {
        return publisherId == pid && subjectId == sid && bookId == bid && studentId == stid;
    }
    friend ostream& operator<<(ostream& os, const BookReturn& br) {
        os << br.publisherId << "-" << br.subjectId << "-" << br.bookId << "\tStudent: " << br.studentId << "\tDate: " << br.dateReturn;
        return os;
    }
};

// ======================= System Logic =======================

class LibrarySystem {
    Publisher publishers[50]; int publisherCount = 0;
    Subject subjects[50];     int subjectCount = 0;
    Student students[50];     int studentCount = 0;
    Book books[50];           int bookCount = 0;
    BookIssue issues[50];     int issueCount = 0;
    BookReturn returns[50];   int returnCount = 0;

    // Helpers
    int findPublisher(int id) { for(int i=0; i<publisherCount; i++) if(publishers[i] == id) return i; return -1; }
    int findSubject(int id) { for(int i=0; i<subjectCount; i++) if(subjects[i] == id) return i; return -1; }
    int findStudent(int id) { for(int i=0; i<studentCount; i++) if(students[i] == id) return i; return -1; }
    int findBook(int pid, int sid, int bid) { for(int i=0; i<bookCount; i++) if(books[i].match(pid,sid,bid)) return i; return -1; }
    int findIssue(int pid, int sid, int bid, int stid) { for(int i=0; i<issueCount; i++) if(issues[i].match(pid,sid,bid,stid)) return i; return -1; }
    int findReturn(int pid, int sid, int bid, int stid) { for(int i=0; i<returnCount; i++) if(returns[i].match(pid,sid,bid,stid)) return i; return -1; }

    // Constraints
    bool isPublisherUsed(int id) { for(int i=0; i<bookCount; i++) if(books[i].getPublisherId()==id) return true; return false; }
    bool isSubjectUsed(int id) { for(int i=0; i<bookCount; i++) if(books[i].getSubjectId()==id) return true; return false; }
    bool isStudentUsed(int id) { for(int i=0; i<issueCount; i++) if(issues[i].getStudentId()==id) return true; return false; }
    bool isBookUsed(int pid, int sid, int bid) { for(int i=0; i<issueCount; i++) if(issues[i].match(pid,sid,bid)) return true; return false; }

    int getNextBookId(int pid, int sid) {
        int maxId = 0;
        for(int i=0; i<bookCount; i++) if(books[i].getPublisherId()==pid && books[i].getSubjectId()==sid && books[i].getBookId()>maxId) maxId=books[i].getBookId();
        return maxId + 1;
    }

    int countActiveIssues(int stid) {
        int count = 0;
        for(int i=0; i<issueCount; i++)
            if(issues[i].getStudentId()==stid && findReturn(issues[i].getPublisherId(), issues[i].getSubjectId(), issues[i].getBookId(), stid) == -1) count++;
        return count;
    }

    int getAvailableCopies(int pid, int sid, int bid) {
        int total = 0, out = 0;
        for(int i=0; i<bookCount; i++) if(books[i].match(pid,sid,bid)) total = books[i].getCopies();
        for(int i=0; i<issueCount; i++) if(issues[i].match(pid,sid,bid) && findReturn(pid,sid,bid,issues[i].getStudentId()) == -1) out++;
        return total - out;
    }

    // Input Helper to Prevent Infinite Loops
    void clearInput() {
        cin.clear();
        cin.ignore(1000, '\n');
    }

public:
    void managePublisher() {
        int choice, id; string name;
        cout << "\n[PUBLISHER] 1.Add 2.Update 3.Delete 4.Show\n> "; cin >> choice;
        if(cin.fail()) { clearInput(); return; }

        if (choice == 1) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); cout << "Invalid ID.\n"; return; }
            cout << "Name: "; cin >> ws; getline(cin, name);
            if (findPublisher(id) < 0) publishers[publisherCount++] = Publisher(id, name);
            else cout << "ID exists.\n";
        }
        else if (choice == 2) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); return; }
            cout << "New Name: "; cin >> ws; getline(cin, name);
            int i = findPublisher(id); if (i >= 0) publishers[i].setName(name);
        }
        else if (choice == 3) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); return; }
            int i = findPublisher(id);
            if (i >= 0 && !isPublisherUsed(id)) {
                for(int j=i; j<publisherCount-1; j++) publishers[j] = publishers[j+1];
                publisherCount--;
            } else cout << "Cannot delete (Exists or in use).\n";
        }
        else if (choice == 4)
            for(int i=0; i<publisherCount; i++) cout << publishers[i] << endl;
    }

    void manageSubject() {
        int choice, id, sem; float credits; string name;
        cout << "\n[SUBJECT] 1.Add 2.Update 3.Delete 4.Show\n> "; cin >> choice;
        if(cin.fail()) { clearInput(); return; }

        if (choice == 1) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); cout << "Invalid ID\n"; return; }
            cout << "Name: "; cin >> ws; getline(cin, name);
            cout << "Sem: "; cin >> sem;
            if(cin.fail()) { clearInput(); cout << "Invalid Semester\n"; return; }
            cout << "Cred: "; cin >> credits;
            if(cin.fail()) { clearInput(); cout << "Invalid Credits\n"; return; }

            if (findSubject(id) < 0) subjects[subjectCount++] = Subject(id, name, sem, credits);
            else cout << "ID exists.\n";
        }
        else if (choice == 2) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); return; }
            cout << "New Name: "; cin >> ws; getline(cin, name);
            cout << "New Sem: "; cin >> sem;
            cout << "New Cred: "; cin >> credits;
            if(cin.fail()) { clearInput(); return; }
            int i = findSubject(id); if (i >= 0) subjects[i].update(name, sem, credits);
        }
        else if (choice == 3) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); return; }
            int i = findSubject(id);
            if (i >= 0 && !isSubjectUsed(id)) {
                for(int j=i; j<subjectCount-1; j++) subjects[j] = subjects[j+1];
                subjectCount--;
            } else cout << "Cannot delete (Exists or in use).\n";
        }
        else if (choice == 4)
            for(int i=0; i<subjectCount; i++) cout << subjects[i] << endl;
    }

    void manageStudent() {
        int choice, id; string name;
        cout << "\n[STUDENT] 1.Add (Auto-ID) 2.Update 3.Delete 4.Show\n> "; cin >> choice;
        if(cin.fail()) { clearInput(); return; }

        if (choice == 1) {
            cout << "Name: "; cin >> ws; getline(cin, name);
            Student newStudent(name);
            students[studentCount++] = newStudent;
            cout << "Generated ID: " << newStudent.getId() << endl;
        }
        else if (choice == 2) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); return; }
            cout << "New Name: "; cin >> ws; getline(cin, name);
            int i = findStudent(id); if (i >= 0) students[i].setName(name);
        }
        else if (choice == 3) {
            cout << "ID: "; cin >> id;
            if(cin.fail()) { clearInput(); return; }
            int i = findStudent(id);
            if (i >= 0 && !isStudentUsed(id)) {
                for(int j=i; j<studentCount-1; j++) students[j] = students[j+1];
                studentCount--;
            } else cout << "Cannot delete.\n";
        }
        else if (choice == 4)
            for(int i=0; i<studentCount; i++) cout << students[i] << endl;
    }

    void manageBook() {
        int choice, pid, sid, bid, copies; string title;
        cout << "\n[BOOK] 1.Add 2.Update 3.Delete 4.Show\n> "; cin >> choice;
        if(cin.fail()) { clearInput(); return; }

        if (choice == 1) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            if(cin.fail()) { clearInput(); return; }
            cout << "Title: "; cin >> ws; getline(cin, title);
            cout << "Copies: "; cin >> copies;
            if(cin.fail()) { clearInput(); return; }

            if (findPublisher(pid) >= 0 && findSubject(sid) >= 0) {
                bid = getNextBookId(pid, sid);
                books[bookCount++] = Book(pid, sid, bid, title, copies);
                cout << "BookID: " << bid << endl;
            } else cout << "Pub/Sub ID invalid.\n";
        }
        else if (choice == 2) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            if(cin.fail()) { clearInput(); return; }
            cout << "New Title: "; cin >> ws; getline(cin, title);
            cout << "New Copies: "; cin >> copies;

            int i = findBook(pid, sid, bid); if (i >= 0) books[i].update(title, copies);
        }
        else if (choice == 3) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            if(cin.fail()) { clearInput(); return; }
            int i = findBook(pid, sid, bid);
            if (i >= 0 && !isBookUsed(pid, sid, bid)) {
                for(int j=i; j<bookCount-1; j++) books[j] = books[j+1];
                bookCount--;
            } else cout << "Cannot delete.\n";
        }
        else if (choice == 4)
            for(int i=0; i<bookCount; i++) cout << books[i] << endl;
    }

    void manageIssue() {
        int choice, pid, sid, bid, stid; string date;
        cout << "\n[ISSUE] 1.Issue 2.Update 3.Delete 4.Show\n> "; cin >> choice;
        if(cin.fail()) { clearInput(); return; }

        if (choice == 1) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            cout << "StID: "; cin >> stid;
            cout << "Date(dd/mm/yyyy): "; cin >> date;
            if(cin.fail()) { clearInput(); return; }

            if (findBook(pid, sid, bid) >= 0 && findStudent(stid) >= 0 && countActiveIssues(stid) < 3 && getAvailableCopies(pid, sid, bid) > 0 && parseDate(date) != -1)
                issues[issueCount++] = BookIssue(pid, sid, bid, stid, date);
            else cout << "Issue failed (Invalid ID, limit reached, no copies, or bad date).\n";
        }
        else if (choice == 2) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            cout << "StID: "; cin >> stid;
            cout << "New Date: "; cin >> date;
            if(cin.fail()) { clearInput(); return; }
            int i = findIssue(pid, sid, bid, stid); if (i >= 0) issues[i].setDate(date);
        }
        else if (choice == 3) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            cout << "StID: "; cin >> stid;
            if(cin.fail()) { clearInput(); return; }
            int i = findIssue(pid, sid, bid, stid);
            if (i >= 0 && findReturn(pid, sid, bid, stid) < 0) {
                for(int j=i; j<issueCount-1; j++) issues[j] = issues[j+1];
                issueCount--;
            } else cout << "Cannot delete.\n";
        }
        else if (choice == 4)
            for(int i=0; i<issueCount; i++) cout << issues[i] << endl;
    }

    void manageReturn() {
        int choice, pid, sid, bid, stid; string date;
        cout << "\n[RETURN] 1.Return 2.Update 3.Show\n> "; cin >> choice;
        if(cin.fail()) { clearInput(); return; }

        if (choice == 1) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            cout << "StID: "; cin >> stid;
            cout << "Date: "; cin >> date;
            if(cin.fail()) { clearInput(); return; }

            int i = findIssue(pid, sid, bid, stid);
            if (i >= 0 && findReturn(pid, sid, bid, stid) < 0 && parseDate(date) > parseDate(issues[i].getDate()))
                returns[returnCount++] = BookReturn(pid, sid, bid, stid, date);
            else cout << "Return failed.\n";
        }
        else if (choice == 2) {
            cout << "PubID: "; cin >> pid;
            cout << "SubID: "; cin >> sid;
            cout << "BookID: "; cin >> bid;
            cout << "StID: "; cin >> stid;
            cout << "New Date: "; cin >> date;
            if(cin.fail()) { clearInput(); return; }
            int i = findReturn(pid, sid, bid, stid); if (i >= 0) returns[i].setDate(date);
        }
        else if (choice == 3)
            for(int i=0; i<returnCount; i++) cout << returns[i] << endl;
    }

    void run() {
        int choice;
        do {
            cout << "\n1.Publisher 2.Subject 3.Student 4.Book 5.Issue 6.Return 0.Exit\n> "; cin >> choice;
            if(cin.fail()) {
                clearInput();
                cout << "Invalid input. Enter number.\n";
                choice = -1;
                continue;
            }
            switch(choice) {
                case 1: managePublisher(); break;
                case 2: manageSubject(); break;
                case 3: manageStudent(); break;
                case 4: manageBook(); break;
                case 5: manageIssue(); break;
                case 6: manageReturn(); break;
            }
        } while(choice != 0);
    }
};

int main() {
    LibrarySystem ls;
    ls.run();
    return 0;
}