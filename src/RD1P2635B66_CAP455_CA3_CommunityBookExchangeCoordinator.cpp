#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>
using namespace std;

const char DATA_FILE[] = "../data/books_ca3.dat";

// Helper functions matching CA1/CA2 style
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
            s[i] = s[i] + 32;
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
            cout << "[ERROR] " << fieldName << " cannot contain '|'.\n";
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

bool confirmAction(const string &prompt)
{
    while (true)
    {
        string ans = toLowerStr(readLine(prompt));
        if (ans == "y" || ans == "yes")
            return true;
        if (ans == "n" || ans == "no")
            return false;
        cout << "[ERROR] Enter Y or N.\n";
    }
}

void copyToFixedBuffer(char *dest, const string &src, size_t maxSize)
{
    memset(dest, 0, maxSize);
    strncpy(dest, src.c_str(), maxSize - 1);
    dest[maxSize - 1] = '\0';
}

// Small value class for class-to-class type conversion (BookTag -> BookListing)
class BookTag
{
private:
    int id;
    string title;
    string donor;

public:
    BookTag(int id, const string &title, const string &donor)
        : id(id), title(title), donor(donor) {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getDonor() const { return donor; }
};

// ============================================================
// BASE CLASS: BookListing
// ============================================================
class BookListing
{
protected:
    int  listingId;             // primary key (1 - 99999)
    char title[60];
    char author[40];
    char donorResident[40];
    char dropLocation[40];
    int  conditionGrade;        // 1 (Poor) to 5 (Like New)
    bool isAvailable;

    static int activeListingsCount;

public:
    // 1. Default Constructor
    BookListing() : listingId(0), conditionGrade(3), isAvailable(true)
    {
        memset(title, 0, sizeof(title));
        memset(author, 0, sizeof(author));
        memset(donorResident, 0, sizeof(donorResident));
        memset(dropLocation, 0, sizeof(dropLocation));
    }

    // 2. Parameterized Constructor
    BookListing(int listingId, const string &titleStr, const string &authorStr,
                const string &donorStr, const string &locationStr,
                int conditionGrade, bool avail = true)
        : listingId(listingId), conditionGrade(conditionGrade), isAvailable(avail)
    {
        copyToFixedBuffer(this->title, titleStr, sizeof(this->title));
        copyToFixedBuffer(this->author, authorStr, sizeof(this->author));
        copyToFixedBuffer(this->donorResident, donorStr, sizeof(this->donorResident));
        copyToFixedBuffer(this->dropLocation, locationStr, sizeof(this->dropLocation));
    }

    // 3. Type Conversion Constructor (BookTag -> BookListing)
    BookListing(const BookTag &tag)
        : listingId(tag.getId()), conditionGrade(3), isAvailable(true)
    {
        copyToFixedBuffer(this->title, tag.getTitle(), sizeof(this->title));
        copyToFixedBuffer(this->author, "Unknown Author", sizeof(this->author));
        copyToFixedBuffer(this->donorResident, tag.getDonor(), sizeof(this->donorResident));
        copyToFixedBuffer(this->dropLocation, "General-Shelf", sizeof(this->dropLocation));
    }

    // 4. Copy Constructor
    BookListing(const BookListing &other)
        : listingId(other.listingId),
          conditionGrade(other.conditionGrade),
          isAvailable(other.isAvailable)
    {
        memcpy(this->title, other.title, sizeof(this->title));
        memcpy(this->author, other.author, sizeof(this->author));
        memcpy(this->donorResident, other.donorResident, sizeof(this->donorResident));
        memcpy(this->dropLocation, other.dropLocation, sizeof(this->dropLocation));
    }

    // 5. Virtual Destructor (for safe polymorphic delete via BookListing*)
    virtual ~BookListing() {}

    // Inline getters
    inline int         getListingId()      const { return listingId; }
    inline const char* getTitle()          const { return title; }
    inline const char* getAuthor()         const { return author; }
    inline const char* getDonor()          const { return donorResident; }
    inline const char* getDropLocation()   const { return dropLocation; }
    inline int         getConditionGrade() const { return conditionGrade; }
    inline bool        getAvailability()   const { return isAvailable; }

    // Mutators
    void setAvailability(bool status)          { this->isAvailable = status; }
    void setDropLocation(const string &newLoc) { copyToFixedBuffer(this->dropLocation, newLoc, sizeof(this->dropLocation)); }
    void setConditionGrade(int newGrade)
    {
        if (newGrade < 1) newGrade = 1;
        if (newGrade > 5) newGrade = 5;
        this->conditionGrade = newGrade;
    }

    // Virtual methods overridden by derived classes
    virtual string getListingType() const
    {
        return "General Community Book";
    }

    virtual void displayCard(ostream &out) const
    {
        out << "--------------------------------------------------------\n";
        out << " Category        : " << getListingType() << "\n";
        out << " Listing ID      : " << listingId << "\n";
        out << " Title           : " << title << "\n";
        out << " Author          : " << author << "\n";
        out << " Deposited By    : " << donorResident << "\n";
        out << " Kiosk Location  : " << dropLocation << "\n";
        out << " Condition (1-5) : " << conditionGrade << " / 5\n";
        out << " Status          : "
            << (isAvailable ? "Available for Pickup" : "Claimed / Picked Up") << "\n";
    }

    virtual void inspectQuality() const
    {
        cout << "\n[AUDIT LOG] Quality audit for Listing #" << listingId
             << " [" << getListingType() << "]\n";
        cout << " - Title length : " << strlen(title) << " characters\n";
        if (conditionGrade >= 4)
            cout << " - Condition    : Premium / Recommended for Community Spotlight\n";
        else if (conditionGrade >= 2)
            cout << " - Condition    : Acceptable Standard\n";
        else
            cout << " - Condition    : Flagged for Physical Repair / Re-binding\n";
    }

    virtual void writeToFile(ofstream &out) const
    {
        out << "BASE|" << listingId << "|" << title << "|" << author << "|"
            << donorResident << "|" << dropLocation << "|"
            << conditionGrade << "|" << (isAvailable ? 1 : 0) << "\n";
    }

    // ============================================================
    // OPERATOR OVERLOADING & TYPE CONVERSION
    // ============================================================

    // 1. Overloaded == (matches same Listing ID OR same donor + title)
    bool operator==(const BookListing &other) const
    {
        if (this->listingId == other.listingId)
            return true;
        return (toLowerStr(this->title) == toLowerStr(other.title) &&
                toLowerStr(this->donorResident) == toLowerStr(other.donorResident));
    }

    // 2. Overloaded < (compares Listing IDs for ascending sort)
    bool operator<(const BookListing &other) const
    {
        return this->listingId < other.listingId;
    }

    // 3. Overloaded Unary ! (toggles Available <-> Claimed)
    BookListing& operator!()
    {
        this->isAvailable = !this->isAvailable;
        return *this;
    }

    // 4. Overloaded += (increases condition grade safely up to 5)
    BookListing& operator+=(int addGrade)
    {
        setConditionGrade(this->conditionGrade + addGrade);
        return *this;
    }

    // 5. Type conversion operator (BookListing -> int returns listingId)
    operator int() const
    {
        return this->listingId;
    }

    static void syncCount(int total) { activeListingsCount = total; }
    static int  getCount()           { return activeListingsCount; }

    friend ostream& operator<<(ostream &out, const BookListing &book);
    friend istream& operator>>(istream &in, BookListing &book);
};

int BookListing::activeListingsCount = 0;

// 6. Overloaded << (prints any BookListing or derived object polymorphically)
ostream& operator<<(ostream &out, const BookListing &book)
{
    book.displayCard(out);
    out << "--------------------------------------------------------\n";
    return out;
}

// 7. Overloaded >> (reads common book fields safely)
istream& operator>>(istream &in, BookListing &book)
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

// ============================================================
// DERIVED CLASS 1: AcademicBookListing
// ============================================================
class AcademicBookListing : public BookListing
{
private:
    char subjectCode[20];
    int  editionYear;

public:
    AcademicBookListing() : BookListing(), editionYear(2020)
    {
        memset(subjectCode, 0, sizeof(subjectCode));
    }

    AcademicBookListing(int listingId, const string &titleStr, const string &authorStr,
                        const string &donorStr, const string &locationStr,
                        int conditionGrade, const string &subjStr, int year, bool avail = true)
        : BookListing(listingId, titleStr, authorStr, donorStr, locationStr, conditionGrade, avail),
          editionYear(year)
    {
        copyToFixedBuffer(this->subjectCode, subjStr, sizeof(this->subjectCode));
    }

    ~AcademicBookListing() override {}

    string getListingType() const override
    {
        return "Academic / Textbook";
    }

    void displayCard(ostream &out) const override
    {
        BookListing::displayCard(out);
        out << " Subject Code    : " << subjectCode << "\n";
        out << " Edition Year    : " << editionYear << "\n";
    }

    void inspectQuality() const override
    {
        BookListing::inspectQuality();
        cout << " - Course Code  : " << subjectCode << " (Edition " << editionYear << ")\n";
    }

    void writeToFile(ofstream &out) const override
    {
        out << "ACAD|" << listingId << "|" << title << "|" << author << "|"
            << donorResident << "|" << dropLocation << "|"
            << conditionGrade << "|" << (isAvailable ? 1 : 0) << "|"
            << subjectCode << "|" << editionYear << "\n";
    }
};

// ============================================================
// DERIVED CLASS 2: LeisureBookListing
// ============================================================
class LeisureBookListing : public BookListing
{
private:
    char genre[30];
    char targetAudience[20];

public:
    LeisureBookListing() : BookListing()
    {
        memset(genre, 0, sizeof(genre));
        memset(targetAudience, 0, sizeof(targetAudience));
    }

    LeisureBookListing(int listingId, const string &titleStr, const string &authorStr,
                       const string &donorStr, const string &locationStr,
                       int conditionGrade, const string &genreStr, const string &audienceStr,
                       bool avail = true)
        : BookListing(listingId, titleStr, authorStr, donorStr, locationStr, conditionGrade, avail)
    {
        copyToFixedBuffer(this->genre, genreStr, sizeof(this->genre));
        copyToFixedBuffer(this->targetAudience, audienceStr, sizeof(this->targetAudience));
    }

    ~LeisureBookListing() override {}

    string getListingType() const override
    {
        return "Leisure / General Reading";
    }

    void displayCard(ostream &out) const override
    {
        BookListing::displayCard(out);
        out << " Genre           : " << genre << "\n";
        out << " Target Audience : " << targetAudience << "\n";
    }

    void inspectQuality() const override
    {
        BookListing::inspectQuality();
        cout << " - Genre        : " << genre << " (" << targetAudience << ")\n";
    }

    void writeToFile(ofstream &out) const override
    {
        out << "LEIS|" << listingId << "|" << title << "|" << author << "|"
            << donorResident << "|" << dropLocation << "|"
            << conditionGrade << "|" << (isAvailable ? 1 : 0) << "|"
            << genre << "|" << targetAudience << "\n";
    }
};

// ============================================================
// MANAGER CLASS: ExchangeCoordinator (Dynamic Memory & CRUD)
// ============================================================
class ExchangeCoordinator
{
private:
    BookListing **registry;     // dynamic array of base class pointers
    int capacity;
    int currentCount;
    const char *fileName;

    void growRegistry()
    {
        int newCap = capacity * 2;
        BookListing **temp = new BookListing*[newCap];
        for (int i = 0; i < currentCount; i++)
            temp[i] = registry[i];
        for (int i = currentCount; i < newCap; i++)
            temp[i] = nullptr;

        delete[] registry;
        registry = temp;
        capacity = newCap;
    }

    void addPointer(BookListing *ptr)
    {
        if (currentCount >= capacity)
            growRegistry();
        registry[currentCount++] = ptr;
        BookListing::syncCount(currentCount);
    }

    int findIndexById(int id) const
    {
        for (int i = 0; i < currentCount; i++)
        {
            if (int(*registry[i]) == id)    // uses operator int()
                return i;
        }
        return -1;
    }

    bool isDuplicate(const BookListing &candidate) const
    {
        for (int i = 0; i < currentCount; i++)
        {
            if (*registry[i] == candidate)  // uses operator==
                return true;
        }
        return false;
    }

    void saveAllToFile() const
    {
        ofstream outFile(fileName, ios::out | ios::trunc);
        if (!outFile)
        {
            cout << "[ERROR] Could not open " << fileName << " for saving.\n";
            return;
        }
        for (int i = 0; i < currentCount; i++)
            registry[i]->writeToFile(outFile);
        outFile.close();
    }

    void loadFromFile()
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

            string parts[10];
            int countParts = 0;
            size_t pos = 0;
            while (countParts < 10)
            {
                size_t next = line.find('|', pos);
                if (next == string::npos)
                {
                    parts[countParts++] = line.substr(pos);
                    break;
                }
                parts[countParts++] = line.substr(pos, next - pos);
                pos = next + 1;
            }

            if (countParts < 8)
                continue;

            string type = parts[0];
            int id      = atoi(parts[1].c_str());
            string tit  = parts[2];
            string auth = parts[3];
            string don  = parts[4];
            string loc  = parts[5];
            int grade   = atoi(parts[6].c_str());
            bool avail  = (atoi(parts[7].c_str()) == 1);

            if (type == "ACAD" && countParts >= 10)
                addPointer(new AcademicBookListing(id, tit, auth, don, loc, grade, parts[8], atoi(parts[9].c_str()), avail));
            else if (type == "LEIS" && countParts >= 10)
                addPointer(new LeisureBookListing(id, tit, auth, don, loc, grade, parts[8], parts[9], avail));
            else
                addPointer(new BookListing(id, tit, auth, don, loc, grade, avail));
        }
        inFile.close();
    }

public:
    ExchangeCoordinator(const char *fname, int initCap = 10)
        : capacity(initCap), currentCount(0), fileName(fname)
    {
        registry = new BookListing*[capacity];
        for (int i = 0; i < capacity; i++)
            registry[i] = nullptr;
        BookListing::syncCount(0);
        loadFromFile();
    }

    ~ExchangeCoordinator()
    {
        for (int i = 0; i < currentCount; i++)
        {
            delete registry[i];
            registry[i] = nullptr;
        }
        delete[] registry;
        registry = nullptr;
    }

    // CREATE
    void registerNewBook()
    {
        cout << "\n--- Register Book for Community Exchange ---\n";
        cout << "1. Academic / Textbook\n";
        cout << "2. Leisure / General Reading\n";
        cout << "3. Quick Slip Entry (Type Conversion)\n";
        int typeChoice = readInt("Select book category (1-3): ", 1, 3);

        int id = readInt("Enter unique Listing ID (1 - 99999): ", 1, 99999);
        if (findIndexById(id) != -1)
        {
            cout << "[REJECTED] Duplicate key: Listing ID " << id << " already exists!\n";
            return;
        }

        if (typeChoice == 3)
        {
            string title = readText("Enter book title (2 - 58 chars): ", "Title", 2, 58);
            string donor = readText("Enter donor / depositor name (1 - 38 chars): ", "Donor name", 1, 38);
            BookTag tag(id, title, donor);
            BookListing converted = tag;    // invokes conversion constructor
            if (isDuplicate(converted))
            {
                cout << "[REJECTED] " << donor << " has already deposited \"" << title << "\".\n";
                return;
            }
            addPointer(new BookListing(converted));
            saveAllToFile();
            cout << "\n[SUCCESS] Quick-tag listing registered with ID: " << id << "\n";
            return;
        }

        BookListing baseInput;
        cin >> baseInput;   // invokes overloaded operator>>

        BookListing *newBook = nullptr;
        if (typeChoice == 1)
        {
            string subj = readText("Enter subject / course code (e.g. CAP455): ", "Subject code", 2, 18);
            int year    = readInt("Enter edition year (1950 - 2026): ", 1950, 2026);
            newBook = new AcademicBookListing(
                id, baseInput.getTitle(), baseInput.getAuthor(),
                baseInput.getDonor(), baseInput.getDropLocation(),
                baseInput.getConditionGrade(), subj, year, true);
        }
        else
        {
            string genre = readText("Enter genre / category (e.g. Fiction): ", "Genre", 2, 28);
            string aud   = readText("Enter target audience (e.g. General, Young-Adult): ", "Audience", 2, 18);
            newBook = new LeisureBookListing(
                id, baseInput.getTitle(), baseInput.getAuthor(),
                baseInput.getDonor(), baseInput.getDropLocation(),
                baseInput.getConditionGrade(), genre, aud, true);
        }

        if (isDuplicate(*newBook))
        {
            cout << "[REJECTED] " << newBook->getDonor() << " has already deposited \""
                 << newBook->getTitle() << "\".\n";
            delete newBook;
            return;
        }

        addPointer(newBook);
        saveAllToFile();
        cout << "\n[SUCCESS] " << newBook->getListingType() << " registered with ID: " << id << "\n";
    }

    // READ ALL
    void viewAllListings() const
    {
        cout << "\n============= COMMUNITY BOOK EXCHANGE LISTINGS =============\n";
        if (currentCount == 0)
        {
            cout << "[INFO] No community books registered yet.\n";
            return;
        }
        for (int i = 0; i < currentCount; i++)
            cout << *registry[i];       // invokes overloaded operator<<

        cout << "Total active listings: " << currentCount << "\n";
    }

    // SEARCH & AUDIT
    void searchAndAudit() const
    {
        int id = readInt("\nEnter Listing ID to search: ", 1, 99999);
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "\n[NOT FOUND] No listing with ID " << id << ".\n";
            return;
        }
        cout << "\n[MATCH FOUND]\n";
        cout << *registry[idx];
        registry[idx]->inspectQuality();
    }

    // SAFE UPDATE WITH CONFIRMATION
    void updateBookListing()
    {
        int id = readInt("\nEnter Listing ID to update: ", 1, 99999);
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "\n[NOT FOUND] Listing ID " << id << " does not exist.\n";
            return;
        }

        cout << "\n[CURRENT RECORD]\n" << *registry[idx];
        cout << "Select field to update:\n";
        cout << "1. Toggle Availability Status (Available <-> Claimed)\n";
        cout << "2. Increase Condition Grade by +1\n";
        cout << "3. Update Kiosk / Shelf Location\n";
        cout << "4. Cancel Update\n";

        int choice = readInt("Enter choice (1-4): ", 1, 4);
        if (choice == 4)
        {
            cout << "[INFO] Update cancelled.\n";
            return;
        }

        if (!confirmAction("Apply this update to Listing #" + to_string(id) + "? (Y/N): "))
        {
            cout << "[CANCELLED] Update aborted by user.\n";
            return;
        }

        if (choice == 1)
            !(*registry[idx]);          // uses overloaded unary operator!
        else if (choice == 2)
            (*registry[idx]) += 1;      // uses overloaded operator+=
        else if (choice == 3)
        {
            string newLoc = readText("Enter new kiosk / shelf location (1 - 38 chars): ", "Location", 1, 38);
            registry[idx]->setDropLocation(newLoc);
        }

        saveAllToFile();
        cout << "\n[SUCCESS] Listing #" << id << " updated:\n" << *registry[idx];
    }

    // SAFE DELETE WITH CONFIRMATION
    void deleteBookListing()
    {
        int id = readInt("\nEnter Listing ID to delete: ", 1, 99999);
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "\n[NOT FOUND] Listing ID " << id << " does not exist.\n";
            return;
        }

        cout << "\n[RECORD TO DELETE]\n" << *registry[idx];
        if (!confirmAction("Are you sure you want to delete Listing #" + to_string(id) + "? (Y/N): "))
        {
            cout << "[CANCELLED] Deletion aborted. Record kept.\n";
            return;
        }

        delete registry[idx];           // calls derived destructor + virtual base destructor
        for (int i = idx; i < currentCount - 1; i++)
            registry[i] = registry[i + 1];

        registry[currentCount - 1] = nullptr;
        currentCount--;
        BookListing::syncCount(currentCount);
        saveAllToFile();

        cout << "\n[DELETED] Listing #" << id << " permanently removed.\n";
    }

    // SORT BY ID
    void sortListingsById()
    {
        if (currentCount < 2)
        {
            cout << "\n[INFO] Need at least 2 listings to sort.\n";
            return;
        }
        for (int i = 0; i < currentCount - 1; i++)
        {
            for (int j = 0; j < currentCount - i - 1; j++)
            {
                if (*registry[j + 1] < *registry[j])    // uses overloaded operator<
                {
                    BookListing *temp = registry[j];
                    registry[j] = registry[j + 1];
                    registry[j + 1] = temp;
                }
            }
        }
        saveAllToFile();
        cout << "\n[SUCCESS] Listings sorted by Listing ID.\n";
        viewAllListings();
    }

    // STATISTICS
    void displaySystemSummary() const
    {
        int acad = 0, leis = 0, gen = 0;
        for (int i = 0; i < currentCount; i++)
        {
            string type = registry[i]->getListingType();
            if (type.find("Academic") != string::npos)
                acad++;
            else if (type.find("Leisure") != string::npos)
                leis++;
            else
                gen++;
        }
        cout << "\n[STATISTICS] Total active community listings : " << BookListing::getCount() << "\n";
        cout << "[MEMORY]     Dynamic registry capacity      : " << capacity << " slots\n";
        cout << "[BREAKDOWN]  Academic: " << acad << " | Leisure: " << leis << " | Quick-Tag: " << gen << "\n";
        cout << "[STORAGE]    Persisted in                   : " << fileName << "\n";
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
        cout << "1. Register new community book\n";
        cout << "2. View all books\n";
        cout << "3. Search by ID & run audit\n";
        cout << "4. Update book status/details\n";
        cout << "5. Delete book listing\n";
        cout << "6. Sort books by ID\n";
        cout << "7. System statistics\n";
        cout << "8. Exit\n";

        choice = readInt("Enter your choice (1-8): ", 1, 8);

        switch (choice)
        {
            case 1: coordinator.registerNewBook();      break;
            case 2: coordinator.viewAllListings();      break;
            case 3: coordinator.searchAndAudit();       break;
            case 4: coordinator.updateBookListing();    break;
            case 5: coordinator.deleteBookListing();    break;
            case 6: coordinator.sortListingsById();     break;
            case 7: coordinator.displaySystemSummary(); break;
            case 8: cout << "\nExiting CA3 application. Memory released safely.\n"; break;
        }
    } while (choice != 8);

    return 0;
}