#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdlib>
using namespace std;

const char DATA_FILE[] = "../data/books_ca3.dat";

// HELPER FUNCTIONS (Safe Line-Oriented Input & String Utilities)
string trim(string s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos)
        return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    s.erase(end + 1);
    s.erase(0, start);
    return s;
}

string toLowerStr(string s)
{
    for (size_t i = 0; i < s.length(); i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = static_cast<char>(s[i] + 32);
    }
    return s;
}

bool isDigitsOnly(const string &s)
{
    if (s.empty())
        return false;
    for (size_t i = 0; i < s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }
    return true;
}

string readLine(const string &prompt)
{
    string line;
    cout << prompt;
    if (!getline(cin, line))
    {
        cout << "\n[INFO] Input ended. Exiting program.\n";
        exit(0);
    }
    return trim(line);
}

string readText(const string &prompt, const string &fieldName, size_t minLen, size_t maxLen)
{
    string s = readLine(prompt);
    while (s.length() < minLen || s.length() > maxLen || s.find('|') != string::npos)
    {
        if (s.empty())
            cout << "[ERROR] " << fieldName << " cannot be empty.\n";
        else if (s.find('|') != string::npos)
            cout << "[ERROR] " << fieldName << " cannot contain the '|' delimiter.\n";
        else if (s.length() < minLen)
            cout << "[ERROR] " << fieldName << " must be at least " << minLen << " characters.\n";
        else
            cout << "[ERROR] " << fieldName << " cannot exceed " << maxLen << " characters.\n";
        s = readLine(prompt);
    }
    return s;
}

int readInt(const string &prompt, int low, int high)
{
    while (true)
    {
        string line = readLine(prompt);
        if (isDigitsOnly(line) && line.length() <= 9)
        {
            int value = 0;
            for (size_t i = 0; i < line.length(); i++)
                value = value * 10 + (line[i] - '0');
            if (value >= low && value <= high)
                return value;
        }
        cout << "[ERROR] Enter a whole number between " << low << " and " << high << ".\n";
    }
}

bool readConfirmation(const string &prompt)
{
    while (true)
    {
        string ans = toLowerStr(readLine(prompt));
        if (ans == "y" || ans == "yes")
            return true;
        if (ans == "n" || ans == "no")
            return false;
        cout << "[ERROR] Please enter Y (yes) or N (no).\n";
    }
}

void copyToFixedBuffer(char *dest, const string &src, size_t maxSize)
{
    memset(dest, 0, maxSize);
    strncpy(dest, src.c_str(), maxSize - 1);
    dest[maxSize - 1] = '\0';
}

// HELPER VALUE CLASS FOR TYPE CONVERSION (ListingTag -> CommunityListing)
class ListingTag
{
private:
    int id;
    string title;
    string donor;

public:
    ListingTag(int id, const string &title, const string &donor)
        : id(id), title(title), donor(donor) {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getDonor() const { return donor; }
};

// BASE CLASS: CommunityListing (Polymorphic Base with Virtual Destructor)
class CommunityListing
{
protected:
    int  listingId;             // Unique Primary Key (1 - 99999)
    char title[60];
    char author[40];
    char donorResident[40];
    char dropLocation[40];
    int  conditionGrade;        // 1 (Poor) to 5 (Like New)
    bool isAvailable;

    static int totalActiveListings;

public:
    // 1. Default Constructor
    CommunityListing()
        : listingId(0), conditionGrade(3), isAvailable(true)
    {
        memset(title, 0, sizeof(title));
        memset(author, 0, sizeof(author));
        memset(donorResident, 0, sizeof(donorResident));
        memset(dropLocation, 0, sizeof(dropLocation));
    }

    // 2. Parameterized Constructor
    CommunityListing(int id, const string &titleStr, const string &authorStr,
                     const string &donorStr, const string &locStr,
                     int grade, bool avail = true)
        : listingId(id), conditionGrade(grade), isAvailable(avail)
    {
        copyToFixedBuffer(this->title, titleStr, sizeof(this->title));
        copyToFixedBuffer(this->author, authorStr, sizeof(this->author));
        copyToFixedBuffer(this->donorResident, donorStr, sizeof(this->donorResident));
        copyToFixedBuffer(this->dropLocation, locStr, sizeof(this->dropLocation));
    }

    // 3. Conversion Constructor (Class-to-Class Type Conversion: ListingTag -> CommunityListing)
    CommunityListing(const ListingTag &tag)
        : listingId(tag.getId()), conditionGrade(3), isAvailable(true)
    {
        copyToFixedBuffer(this->title, tag.getTitle(), sizeof(this->title));
        copyToFixedBuffer(this->author, "Unknown Author", sizeof(this->author));
        copyToFixedBuffer(this->donorResident, tag.getDonor(), sizeof(this->donorResident));
        copyToFixedBuffer(this->dropLocation, "General-Shelf", sizeof(this->dropLocation));
    }

    // 4. Copy Constructor
    CommunityListing(const CommunityListing &other)
        : listingId(other.listingId),
          conditionGrade(other.conditionGrade),
          isAvailable(other.isAvailable)
    {
        memcpy(this->title, other.title, sizeof(this->title));
        memcpy(this->author, other.author, sizeof(this->author));
        memcpy(this->donorResident, other.donorResident, sizeof(this->donorResident));
        memcpy(this->dropLocation, other.dropLocation, sizeof(this->dropLocation));
    }

    // 5. Virtual Destructor (Mandatory for safe polymorphic delete through Base*)
    virtual ~CommunityListing() {}

    // Inline const getters
    inline int         getListingId()      const { return listingId; }
    inline const char* getTitle()          const { return title; }
    inline const char* getAuthor()         const { return author; }
    inline const char* getDonor()          const { return donorResident; }
    inline const char* getDropLocation()   const { return dropLocation; }
    inline int         getConditionGrade() const { return conditionGrade; }
    inline bool        getAvailability()   const { return isAvailable; }

    // Mutators for Safe Update
    void setAvailability(bool status)          { this->isAvailable = status; }
    void setDropLocation(const string &newLoc) { copyToFixedBuffer(this->dropLocation, newLoc, sizeof(this->dropLocation)); }
    void setConditionGrade(int newGrade)
    {
        if (newGrade < 1) newGrade = 1;
        if (newGrade > 5) newGrade = 5;
        this->conditionGrade = newGrade;
    }

    // Polymorphic Virtual Functions
    virtual string getCategoryType() const
    {
        return "General Community Listing";
    }

    virtual void displayDetails(ostream &out) const
    {
        out << "--------------------------------------------------------\n";
        out << " Category Type   : " << getCategoryType() << "\n";
        out << " Listing ID      : " << listingId << "\n";
        out << " Title           : " << title << "\n";
        out << " Author          : " << author << "\n";
        out << " Deposited By    : " << donorResident << "\n";
        out << " Kiosk Location  : " << dropLocation << "\n";
        out << " Condition (1-5) : " << conditionGrade << " / 5\n";
        out << " Status          : "
            << (isAvailable ? "Available for Pickup" : "Claimed / Picked Up") << "\n";
    }

    virtual void auditQuality() const
    {
        cout << "\n[POLYMORPHIC AUDIT] Listing #" << listingId
             << " (" << getCategoryType() << ")\n";
        cout << " - Title Length : " << strlen(title) << " chars\n";
        if (conditionGrade >= 4)
            cout << " - Rating       : High Condition (Spotlight Eligible)\n";
        else if (conditionGrade >= 2)
            cout << " - Rating       : Standard Condition\n";
        else
            cout << " - Rating       : Needs Re-binding / Repair\n";
    }

    virtual string serializeRecord() const
    {
        ostringstream oss;
        oss << "BASE|" << listingId << "|" << title << "|" << author << "|"
            << donorResident << "|" << dropLocation << "|"
            << conditionGrade << "|" << (isAvailable ? 1 : 0);
        return oss.str();
    }

    // OPERATOR OVERLOADING (5 Overloaded Operators + Type Conversion)

    // 1. Overloaded == (Matches primary key OR duplicate donor+title pair)
    bool operator==(const CommunityListing &other) const
    {
        if (this->listingId == other.listingId)
            return true;
        return (toLowerStr(this->title) == toLowerStr(other.title) &&
                toLowerStr(this->donorResident) == toLowerStr(other.donorResident));
    }

    // 2. Overloaded < (Orders listings by Listing ID ascending)
    bool operator<(const CommunityListing &other) const
    {
        return this->listingId < other.listingId;
    }

    // 3. Overloaded Unary ! (Toggles availability status: Available <-> Claimed)
    CommunityListing& operator!()
    {
        this->isAvailable = !this->isAvailable;
        return *this;
    }

    // 4. Overloaded += (Safely adjusts condition grade by delta within [1, 5])
    CommunityListing& operator+=(int delta)
    {
        setConditionGrade(this->conditionGrade + delta);
        return *this;
    }

    // 5. Type Conversion Operator (Class-to-Basic: CommunityListing -> int returns listingId)
    operator int() const
    {
        return this->listingId;
    }

    // Static management
    static int  getActiveCount()        { return totalActiveListings; }
    static void setActiveCount(int c)   { totalActiveListings = c; }
    static void incrementCount()        { totalActiveListings++; }
    static void decrementCount()        { if (totalActiveListings > 0) totalActiveListings--; }

    // Friend stream operators (<< and >>)
    friend ostream& operator<<(ostream &out, const CommunityListing &book);
    friend istream& operator>>(istream &in, CommunityListing &book);
};

int CommunityListing::totalActiveListings = 0;

// 6. Overloaded << (Polymorphic stream insertion)
ostream& operator<<(ostream &out, const CommunityListing &book)
{
    book.displayDetails(out);
    out << "--------------------------------------------------------\n";
    return out;
}

// 7. Overloaded >> (Interactive/stream extraction for common base attributes)
istream& operator>>(istream &in, CommunityListing &book)
{
    string t = readText("Enter book title (2 - 58 chars): ", "Title", 2, 58);
    string a = readText("Enter author name (1 - 38 chars): ", "Author", 1, 38);
    string d = readText("Enter donor / depositor name (1 - 38 chars): ", "Donor name", 1, 38);
    string l = readText("Enter kiosk / shelf location (e.g. North-Wing-Shelf-A): ", "Location", 1, 38);
    int g    = readInt("Enter condition grade (1:Poor 2:Fair 3:Good 4:Very Good 5:Like New): ", 1, 5);

    copyToFixedBuffer(book.title, t, sizeof(book.title));
    copyToFixedBuffer(book.author, a, sizeof(book.author));
    copyToFixedBuffer(book.donorResident, d, sizeof(book.donorResident));
    copyToFixedBuffer(book.dropLocation, l, sizeof(book.dropLocation));
    book.conditionGrade = g;
    book.isAvailable = true;
    return in;
}

// DERIVED CLASS 1: AcademicBookListing (Textbooks & Reference Guides)
class AcademicBookListing : public CommunityListing
{
private:
    char subjectCode[20];       // e.g., CAP455, CS101, MATH202
    int  editionYear;           // e.g., 2022

public:
    AcademicBookListing()
        : CommunityListing(), editionYear(2020)
    {
        memset(subjectCode, 0, sizeof(subjectCode));
    }

    AcademicBookListing(int id, const string &titleStr, const string &authorStr,
                        const string &donorStr, const string &locStr,
                        int grade, const string &subjStr, int year, bool avail = true)
        : CommunityListing(id, titleStr, authorStr, donorStr, locStr, grade, avail),
          editionYear(year)
    {
        copyToFixedBuffer(this->subjectCode, subjStr, sizeof(this->subjectCode));
    }

    ~AcademicBookListing() override {}

    string getCategoryType() const override
    {
        return "Academic / Textbook Listing";
    }

    void displayDetails(ostream &out) const override
    {
        CommunityListing::displayDetails(out);
        out << " Subject / Course: " << subjectCode << "\n";
        out << " Edition Year    : " << editionYear << "\n";
    }

    void auditQuality() const override
    {
        CommunityListing::auditQuality();
        cout << " - Subject Code  : " << subjectCode << " (Edition " << editionYear << ")\n";
        if (editionYear >= 2020)
            cout << " - Syllabus Fit  : Current Curriculum Edition\n";
        else
            cout << " - Syllabus Fit  : Older Reference Edition\n";
    }

    string serializeRecord() const override
    {
        ostringstream oss;
        oss << "ACAD|" << listingId << "|" << title << "|" << author << "|"
            << donorResident << "|" << dropLocation << "|"
            << conditionGrade << "|" << (isAvailable ? 1 : 0) << "|"
            << subjectCode << "|" << editionYear;
        return oss.str();
    }
};

// DERIVED CLASS 2: LeisureBookListing (Fiction, Biography & General Reading)
class LeisureBookListing : public CommunityListing
{
private:
    char genre[30];             // e.g., Fiction, Biography, Self-Help
    char readingAudience[20];   // e.g., General, Young-Adult, Kids

public:
    LeisureBookListing()
        : CommunityListing()
    {
        memset(genre, 0, sizeof(genre));
        memset(readingAudience, 0, sizeof(readingAudience));
    }

    LeisureBookListing(int id, const string &titleStr, const string &authorStr,
                       const string &donorStr, const string &locStr,
                       int grade, const string &genreStr, const string &audienceStr,
                       bool avail = true)
        : CommunityListing(id, titleStr, authorStr, donorStr, locStr, grade, avail)
    {
        copyToFixedBuffer(this->genre, genreStr, sizeof(this->genre));
        copyToFixedBuffer(this->readingAudience, audienceStr, sizeof(this->readingAudience));
    }

    ~LeisureBookListing() override {}

    string getCategoryType() const override
    {
        return "Leisure / General Reading Listing";
    }

    void displayDetails(ostream &out) const override
    {
        CommunityListing::displayDetails(out);
        out << " Genre           : " << genre << "\n";
        out << " Audience Level  : " << readingAudience << "\n";
    }

    void auditQuality() const override
    {
        CommunityListing::auditQuality();
        cout << " - Genre         : " << genre << " (" << readingAudience << ")\n";
    }

    string serializeRecord() const override
    {
        ostringstream oss;
        oss << "LEIS|" << listingId << "|" << title << "|" << author << "|"
            << donorResident << "|" << dropLocation << "|"
            << conditionGrade << "|" << (isAvailable ? 1 : 0) << "|"
            << genre << "|" << readingAudience;
        return oss.str();
    }
};

// MANAGER CLASS: Dynamic Polymorphic Array (new / delete) & Persistence
class ExchangeCoordinator
{
private:
    CommunityListing **listings;    // Dynamic array of Base* pointers (heap allocated)
    int capacity;
    int count;
    const char *fileName;

    void resizeCapacity()
    {
        int newCap = capacity * 2;
        CommunityListing **newArr = new CommunityListing*[newCap];
        for (int i = 0; i < count; i++)
            newArr[i] = listings[i];
        for (int i = count; i < newCap; i++)
            newArr[i] = nullptr;

        delete[] listings;
        listings = newArr;
        capacity = newCap;
    }

    void appendPointer(CommunityListing *ptr)
    {
        if (count >= capacity)
            resizeCapacity();
        listings[count++] = ptr;
        CommunityListing::setActiveCount(count);
    }

    int findIndexById(int id) const
    {
        for (int i = 0; i < count; i++)
        {
            // Uses overloaded type conversion operator int()
            if (static_cast<int>(*listings[i]) == id)
                return i;
        }
        return -1;
    }

    bool hasDuplicate(const CommunityListing &candidate) const
    {
        for (int i = 0; i < count; i++)
        {
            // Uses overloaded operator==
            if (*listings[i] == candidate)
                return true;
        }
        return false;
    }

    void saveAllToDisk() const
    {
        ofstream outFile(fileName, ios::out | ios::trunc);
        if (!outFile)
        {
            cout << "[ERROR] Unable to persist records to " << fileName << ".\n";
            return;
        }
        for (int i = 0; i < count; i++)
        {
            outFile << listings[i]->serializeRecord() << "\n";
        }
        outFile.close();
    }

    void loadFromDisk()
    {
        ifstream inFile(fileName, ios::in);
        if (!inFile)
        {
            ofstream createEmpty(fileName, ios::out);
            createEmpty.close();
            return;
        }

        string line;
        while (getline(inFile, line))
        {
            line = trim(line);
            if (line.empty())
                continue;

            string parts[12];
            int pCount = 0;
            size_t start = 0;
            while (pCount < 12)
            {
                size_t pos = line.find('|', start);
                if (pos == string::npos)
                {
                    parts[pCount++] = line.substr(start);
                    break;
                }
                parts[pCount++] = line.substr(start, pos - start);
                start = pos + 1;
            }

            if (pCount < 8)
                continue;

            string tag  = parts[0];
            int id      = atoi(parts[1].c_str());
            string tit  = parts[2];
            string auth = parts[3];
            string don  = parts[4];
            string loc  = parts[5];
            int grade   = atoi(parts[6].c_str());
            bool avail  = (atoi(parts[7].c_str()) == 1);

            if (tag == "ACAD" && pCount >= 10)
            {
                string subj = parts[8];
                int yr      = atoi(parts[9].c_str());
                appendPointer(new AcademicBookListing(id, tit, auth, don, loc, grade, subj, yr, avail));
            }
            else if (tag == "LEIS" && pCount >= 10)
            {
                string gen = parts[8];
                string aud = parts[9];
                appendPointer(new LeisureBookListing(id, tit, auth, don, loc, grade, gen, aud, avail));
            }
            else
            {
                appendPointer(new CommunityListing(id, tit, auth, don, loc, grade, avail));
            }
        }
        inFile.close();
    }

public:
    ExchangeCoordinator(const char *fname, int initialCap = 8)
        : capacity(initialCap), count(0), fileName(fname)
    {
        listings = new CommunityListing*[capacity];
        for (int i = 0; i < capacity; i++)
            listings[i] = nullptr;
        loadFromDisk();
    }

    // Destructor releases every heap-allocated derived object via virtual destructor, then pointer array
    ~ExchangeCoordinator()
    {
        for (int i = 0; i < count; i++)
        {
            delete listings[i];
            listings[i] = nullptr;
        }
        delete[] listings;
        listings = nullptr;
    }

    // 1. CREATE: Polymorphic instantiation using new
    void registerNewListing()
    {
        cout << "\n--- Register Community Book Listing (Polymorphic) ---\n";
        cout << "Select Listing Category:\n";
        cout << "1. Academic / Textbook Listing (Course Code & Edition)\n";
        cout << "2. Leisure / General Reading Listing (Genre & Audience)\n";
        cout << "3. Quick Tag Registration (Demonstrates Type Conversion)\n";
        int catChoice = readInt("Enter category choice (1-3): ", 1, 3);

        int id = readInt("Enter unique Listing ID (1 - 99999): ", 1, 99999);
        if (findIndexById(id) != -1)
        {
            cout << "[REJECTED] Duplicate key: Listing ID " << id << " already exists!\n";
            return;
        }

        if (catChoice == 3)
        {
            string t = readText("Enter book title (2 - 58 chars): ", "Title", 2, 58);
            string d = readText("Enter donor / depositor name (1 - 38 chars): ", "Donor name", 1, 38);
            ListingTag tag(id, t, d);
            // Implicit/explicit conversion from ListingTag to CommunityListing
            CommunityListing convertedObj = tag;
            if (hasDuplicate(convertedObj))
            {
                cout << "[REJECTED] Duplicate listing detected via operator==.\n";
                return;
            }
            CommunityListing *ptr = new CommunityListing(convertedObj);
            appendPointer(ptr);
            saveAllToDisk();
            cout << "\n[SUCCESS] Quick-tag listing converted and saved with ID: " << id << "\n";
            return;
        }

        // Read base fields via overloaded operator>>
        CommunityListing tempBase;
        cin >> tempBase;

        CommunityListing *newPtr = nullptr;

        if (catChoice == 1)
        {
            string subj = readText("Enter course / subject code (e.g. CAP455): ", "Subject code", 2, 18);
            int year    = readInt("Enter edition year (1950 - 2026): ", 1950, 2026);
            newPtr = new AcademicBookListing(
                id, tempBase.getTitle(), tempBase.getAuthor(),
                tempBase.getDonor(), tempBase.getDropLocation(),
                tempBase.getConditionGrade(), subj, year, true);
        }
        else
        {
            string gen = readText("Enter genre (e.g. Fiction, Biography): ", "Genre", 2, 28);
            string aud = readText("Enter target audience (e.g. General, Young-Adult): ", "Audience", 2, 18);
            newPtr = new LeisureBookListing(
                id, tempBase.getTitle(), tempBase.getAuthor(),
                tempBase.getDonor(), tempBase.getDropLocation(),
                tempBase.getConditionGrade(), gen, aud, true);
        }

        if (hasDuplicate(*newPtr))
        {
            cout << "[REJECTED] " << newPtr->getDonor() << " has already deposited \""
                 << newPtr->getTitle() << "\" (detected via operator==).\n";
            delete newPtr;
            return;
        }

        appendPointer(newPtr);
        saveAllToDisk();
        cout << "\n[SUCCESS] " << newPtr->getCategoryType()
             << " allocated on heap and persisted with ID: " << id << "\n";
    }

    // 2. READ ALL: Polymorphic display via overloaded operator<<
    void viewAllListings() const
    {
        cout << "\n============= ALL COMMUNITY BOOK LISTINGS (CA3) =============\n";
        if (count == 0)
        {
            cout << "[INFO] No community books stored yet.\n";
            return;
        }
        for (int i = 0; i < count; i++)
        {
            cout << *listings[i];
        }
        cout << "Total active polymorphic listings: " << count << "\n";
    }

    // 3. SEARCH & POLYMORPHIC AUDIT
    void searchAndAudit() const
    {
        int id = readInt("\nEnter Listing ID to search: ", 1, 99999);
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "\n[NOT FOUND] No record with Listing ID " << id << ".\n";
            return;
        }
        cout << "\n[MATCH FOUND]\n";
        cout << *listings[idx];
        listings[idx]->auditQuality();
    }

    // 4. SAFE UPDATE WITH CONFIRMATION (Demonstrates operator! and operator+=)
    void safeUpdateListing()
    {
        int id = readInt("\nEnter Listing ID to update: ", 1, 99999);
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "\n[NOT FOUND] Listing ID " << id << " does not exist.\n";
            return;
        }

        cout << "\n[CURRENT LISTING]\n" << *listings[idx];
        cout << "Select update action:\n";
        cout << "1. Toggle Availability Status (uses unary operator!)\n";
        cout << "2. Improve Condition Grade by +1 (uses operator+=)\n";
        cout << "3. Update Kiosk / Shelf Location\n";
        cout << "4. Cancel Update\n";

        int choice = readInt("Enter choice (1-4): ", 1, 4);
        if (choice == 4)
        {
            cout << "[INFO] Update cancelled.\n";
            return;
        }

        if (!readConfirmation("Confirm applying this update to Listing #" + to_string(id) + "? (Y/N): "))
        {
            cout << "[ABORTED] Update discarded by user confirmation.\n";
            return;
        }

        if (choice == 1)
        {
            !(*listings[idx]);  // overloaded unary operator!
        }
        else if (choice == 2)
        {
            (*listings[idx]) += 1;  // overloaded compound assignment operator+=
        }
        else if (choice == 3)
        {
            string newLoc = readText("Enter new kiosk / shelf location (1 - 38 chars): ", "Location", 1, 38);
            listings[idx]->setDropLocation(newLoc);
        }

        saveAllToDisk();
        cout << "\n[SUCCESS] Listing #" << id << " updated and persisted:\n";
        cout << *listings[idx];
    }

    // 5. SAFE DELETE WITH CONFIRMATION (Releases heap memory via virtual destructor)
    void safeDeleteListing()
    {
        int id = readInt("\nEnter Listing ID to delete: ", 1, 99999);
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "\n[NOT FOUND] Cannot delete: Listing ID " << id << " does not exist.\n";
            return;
        }

        cout << "\n[RECORD SELECTED FOR DELETION]\n" << *listings[idx];
        if (!readConfirmation("WARNING: Permanently delete Listing #" + to_string(id) + "? (Y/N): "))
        {
            cout << "[ABORTED] Deletion cancelled. Record preserved.\n";
            return;
        }

        // Polymorphic delete invokes derived destructor followed by base virtual destructor
        delete listings[idx];

        // Shift remaining pointers left
        for (int i = idx; i < count - 1; i++)
            listings[i] = listings[i + 1];

        listings[count - 1] = nullptr;
        count--;
        CommunityListing::setActiveCount(count);
        saveAllToDisk();

        cout << "\n[DELETED] Listing #" << id << " removed from memory and disk.\n";
    }

    // 6. SORT & COMPARE LISTINGS BY ID (Demonstrates overloaded operator<)
    void sortListingsById()
    {
        if (count < 2)
        {
            cout << "\n[INFO] Need at least 2 listings to sort.\n";
            return;
        }
        for (int i = 0; i < count - 1; i++)
        {
            for (int j = 0; j < count - i - 1; j++)
            {
                // Uses overloaded operator< on dereferenced polymorphic pointers
                if (*listings[j + 1] < *listings[j])
                {
                    CommunityListing *tmp = listings[j];
                    listings[j] = listings[j + 1];
                    listings[j + 1] = tmp;
                }
            }
        }
        saveAllToDisk();
        cout << "\n[SUCCESS] Listings sorted in ascending order of Listing ID using operator<.\n";
        viewAllListings();
    }

    // 7. SYSTEM & POLYMORPHIC STATISTICS
    void displayStatistics() const
    {
        int acadCount = 0, leisCount = 0, genCount = 0;
        for (int i = 0; i < count; i++)
        {
            string cat = listings[i]->getCategoryType();
            if (cat.find("Academic") != string::npos)
                acadCount++;
            else if (cat.find("Leisure") != string::npos)
                leisCount++;
            else
                genCount++;
        }
        cout << "\n============= SYSTEM & POLYMORPHISM STATISTICS =============\n";
        cout << " Total Dynamic Listings  : " << CommunityListing::getActiveCount() << "\n";
        cout << " Heap Array Capacity     : " << capacity << " pointer slots\n";
        cout << " Academic Book Listings  : " << acadCount << "\n";
        cout << " Leisure Book Listings   : " << leisCount << "\n";
        cout << " Quick-Tag Base Listings : " << genCount << "\n";
        cout << " Persistent Storage File : " << fileName << "\n";
        cout << "============================================================\n";
    }
};

int main()
{
    ExchangeCoordinator coordinator(DATA_FILE);
    int choice = 0;

    do
    {
        cout << "\n====================================================\n";
        cout << "   COMMUNITY BOOK EXCHANGE COORDINATOR (CA3)\n";
        cout << "====================================================\n";
        cout << "1. Register new listing (Academic / Leisure / Tag)\n";
        cout << "2. View all listings (Polymorphic <<)\n";
        cout << "3. Search by ID & run polymorphic audit\n";
        cout << "4. Safe update listing (with Y/N confirmation)\n";
        cout << "5. Safe delete listing (with Y/N confirmation)\n";
        cout << "6. Sort listings by ID (uses operator<)\n";
        cout << "7. System & polymorphism statistics\n";
        cout << "8. Exit\n";

        choice = readInt("Enter your choice (1-8): ", 1, 8);

        switch (choice)
        {
            case 1: coordinator.registerNewListing(); break;
            case 2: coordinator.viewAllListings();    break;
            case 3: coordinator.searchAndAudit();     break;
            case 4: coordinator.safeUpdateListing();  break;
            case 5: coordinator.safeDeleteListing();  break;
            case 6: coordinator.sortListingsById();   break;
            case 7: coordinator.displayStatistics();  break;
            case 8: cout << "\nExiting CA3 application. Releasing heap memory safely.\n"; break;
        }
    } while (choice != 8);

    return 0;
}