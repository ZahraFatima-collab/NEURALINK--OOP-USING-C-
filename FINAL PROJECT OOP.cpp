// ============================================================
//   NeuraSync - Wellness Integrated Social Network
//   OOP Semester Project - BSAI-B | Riphah International University
//   Team: Junaid, Zahra, Asad
//   Compiler: Dev C++ (C++17)
// ============================================================

// --- STANDARD LIBRARIES ---
#include <iostream>    // cin, cout
#include <string>      // string type
#include <vector>      // dynamic list (like a resizable array)
#include <fstream>     // file read/write (data persistence)
#include <ctime>       // to get current date/time
#include <windows.h>   // Windows console colors + Sleep() animation

using namespace std;

// ============================================================
//  HELPER: Console Color & Animation Utilities
//  (These functions make our app look professional)
// ============================================================

// Sets console text color using Windows API
// Color codes: 1=Blue, 2=Green, 3=Cyan, 4=Red, 6=Yellow, 7=White, 14=Bright Yellow
void setColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

// Resets color back to white
void resetColor() {
    setColor(7);
}

// Prints a string letter by letter with a delay (typewriter effect)
void typePrint(const string& text, int delayMs = 30) {
    for (char ch : text) {
        cout << ch;
        Sleep(delayMs); // pause in milliseconds between each letter
    }
    cout << endl;
}

// Prints a horizontal divider line
void printLine(char symbol = '=', int length = 55) {
    setColor(3); // Cyan color
    for (int i = 0; i < length; i++) cout << symbol;
    cout << endl;
    resetColor();
}

// Prints the NeuraSync logo/banner
void printBanner() {
    system("cls"); // clear the console screen
    setColor(14);  // Bright Yellow
    printLine('=');
    cout << "     _   _                      ____                   " << endl;
    cout << "    | \\ | | ___ _   _ _ __ __ _/ ___| _   _ _ __   ___ " << endl;
    cout << "    |  \\| |/ _ \\ | | | '__/ _` \\___ \\| | | | '_ \\ / __|" << endl;
    cout << "    | |\\  |  __/ |_| | | | (_| |___) | |_| | | | | (__ " << endl;
    cout << "    |_| \\_|\\___|\\__,_|_|  \\__,_|____/ \\__, |_| |_|\\___|" << endl;
    cout << "                                        |___/            " << endl;
    setColor(3);
    cout << "        Wellness Integrated Social Network v1.0" << endl;
    printLine('=');
    resetColor();
}

// Shows a loading bar animation
void showLoading(const string& message) {
    setColor(2); // Green
    cout << "\n  " << message << "  [";
    for (int i = 0; i < 20; i++) {
        Sleep(40);
        cout << "#";
    }
    cout << "] Done!" << endl;
    resetColor();
    Sleep(300);
}


// ============================================================
//  CLASS 1: MoodLog
//  PURPOSE: Stores one mood entry (date + score + journal note)
//  OOP CONCEPT: Encapsulation - data is private, accessed via methods
// ============================================================
class MoodLog {
private:
    // Private data - only accessible through public methods (Encapsulation)
    string date;      // the date of this mood entry
    int    score;     // mood score: 1 (terrible) to 10 (amazing)
    string journal;   // optional journal note from user

public:
    // Constructor - called when we create a new MoodLog object
    MoodLog(string d, int s, string j) {
        date    = d;
        score   = s;
        journal = j;
    }

    // Getter methods - the only way to read private data (Encapsulation)
    string getDate()    { return date; }
    int    getScore()   { return score; }
    string getJournal() { return journal; }

    // Displays this mood entry neatly
    void display() {
        setColor(3);
        cout << "  [" << date << "] ";
        // Show mood emoji based on score
        if      (score >= 8) { setColor(2); cout << "GREAT"; }
        else if (score >= 6) { setColor(14); cout << "GOOD "; }
        else if (score >= 4) { setColor(6);  cout << "MEH  "; }
        else                 { setColor(4);  cout << "LOW  "; }
        resetColor();
        cout << "  Score: " << score << "/10  |  " << journal << endl;
    }

    // Saves this log to a file (one line per entry)
    void saveToFile(ofstream& file) {
        file << date << "|" << score << "|" << journal << "\n";
    }
};


// ============================================================
//  CLASS 2: WellnessProfile
//  PURPOSE: Holds all mood logs, calculates trends, detects crisis
//  OOP CONCEPT: Encapsulation + uses MoodLog objects internally
// ============================================================
class WellnessProfile {
private:
    vector<MoodLog> logs;       // list of all mood entries
    int streakDays;             // how many consecutive days logged
    string username;            // whose profile is this

public:
    // Constructor
    WellnessProfile(string uname) {
        username   = uname;
        streakDays = 0;
        loadFromFile(); // load previous logs when object is created
    }

    // Adds a new mood log entry
    void addMood(string date, int score, string journal) {
        MoodLog newLog(date, score, journal); // create MoodLog object
        logs.push_back(newLog);              // add to our list
        streakDays++;                        // increment streak
        saveToFile();                        // save immediately
        showLoading("Saving your mood entry");
    }

    // Returns current streak
    int getStreak() { return streakDays; }

    // Calculates average mood score from last 7 days
    double getWeeklyAverage() {
        if (logs.empty()) return 0.0;

        int count = 0;
        int total = 0;
        int start = (int)logs.size() - 7; // start from 7 entries ago
        if (start < 0) start = 0;

        for (int i = start; i < (int)logs.size(); i++) {
            total += logs[i].getScore();
            count++;
        }
        return (count > 0) ? (double)total / count : 0.0;
    }

    // Crisis Detection: if last 2 scores are both <= 3, alert the user
    // This is our "Emotional Echo Engine" feature!
    bool isCrisisDetected() {
        if (logs.size() < 2) return false;

        int last  = logs[logs.size() - 1].getScore();
        int prev  = logs[logs.size() - 2].getScore();

        return (last <= 3 && prev <= 3); // both are low = crisis alert
    }

    // Displays the crisis warning message
    void showCrisisAlert() {
        setColor(4); // Red
        printLine('!');
        cout << "  !! WELLNESS ALERT - We noticed you've been struggling !!" << endl;
        cout << "  Your last 2 mood scores were very low." << endl;
        cout << "  You are NOT alone. Please reach out:" << endl;
        setColor(14);
        cout << "  -> Talk to a trusted friend or family member" << endl;
        cout << "  -> Umang Pakistan Helpline: 0317-4288665" << endl;
        cout << "  -> Student counselor at your university" << endl;
        setColor(4);
        printLine('!');
        resetColor();
    }

    // Shows the full mood history
    void displayAllLogs() {
        if (logs.empty()) {
            setColor(6);
            cout << "  No mood entries yet. Start logging today!\n";
            resetColor();
            return;
        }
        setColor(14);
        cout << "\n  === Mood History for " << username << " ===\n\n";
        resetColor();
        for (int i = 0; i < (int)logs.size(); i++) {
            logs[i].display();
        }
    }

    // Shows the wellness summary dashboard
    void showDashboard() {
        printLine('-');
        setColor(14);
        cout << "  WELLNESS DASHBOARD - " << username << endl;
        printLine('-');
        resetColor();

        // Streak display
        setColor(2);
        cout << "  Daily Streak  : ";
        resetColor();
        cout << streakDays << " day(s)";
        if (streakDays >= 7)  { setColor(14); cout << "  [WEEK WARRIOR!]"; }
        if (streakDays >= 30) { setColor(4);  cout << "  [MONTHLY MASTER!]"; }
        resetColor();
        cout << endl;

        // Weekly average
        double avg = getWeeklyAverage();
        setColor(2);
        cout << "  7-Day Average : ";
        resetColor();
        cout << avg << "/10  ";
        if      (avg >= 7) { setColor(2);  cout << "[Doing Great!]"; }
        else if (avg >= 5) { setColor(14); cout << "[Stable]"; }
        else               { setColor(4);  cout << "[Needs Attention]"; }
        resetColor();
        cout << endl;

        // Total entries
        setColor(2);
        cout << "  Total Entries : ";
        resetColor();
        cout << logs.size() << " entries" << endl;

        printLine('-');

        // Check for crisis
        if (isCrisisDetected()) {
            showCrisisAlert();
        }
    }

    // --- FILE PERSISTENCE (saves data to a .txt file) ---
    void saveToFile() {
        // filename is unique per user e.g. "junaid_mood.txt"
        string filename = username + "_mood.txt";
        ofstream file(filename); // open file for writing

        if (file.is_open()) {
            file << streakDays << "\n"; // first line = streak count
            for (int i = 0; i < (int)logs.size(); i++) {
                logs[i].saveToFile(file); // each log saves itself
            }
            file.close();
        }
    }

    void loadFromFile() {
        string filename = username + "_mood.txt";
        ifstream file(filename); // open file for reading

        if (!file.is_open()) return; // no file yet = new user, skip

        // Read streak
        file >> streakDays;
        file.ignore(); // skip newline after streak number

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            // Parse "date|score|journal" format
            string date, journal;
            int score = 0;
            int firstPipe  = line.find('|');
            int secondPipe = line.find('|', firstPipe + 1);

            date    = line.substr(0, firstPipe);
            score   = stoi(line.substr(firstPipe + 1, secondPipe - firstPipe - 1));
            journal = line.substr(secondPipe + 1);

            logs.push_back(MoodLog(date, score, journal));
        }
        file.close();
    }
};


// ============================================================
//  CLASS 3 (ABSTRACT): Post
//  PURPOSE: Base class for all posts in the system
//  OOP CONCEPT: Abstraction + Polymorphism (virtual display method)
// ============================================================
class Post {
protected:
    // Protected: accessible by this class AND child classes
    string content;     // the post message
    string author;      // who wrote it
    int    heardCount;  // reaction: "Heard" (instead of like)
    int    supportCount;// reaction: "Support"
    int    inspiringCount; // reaction: "Inspiring"

public:
    // Constructor
    Post(string a, string c) {
        author        = a;
        content       = c;
        heardCount    = 0;
        supportCount  = 0;
        inspiringCount = 0;
    }

    // Virtual destructor (good OOP practice for base classes)
    virtual ~Post() {}

    // PURE VIRTUAL function - every child class MUST implement this
    // This is what makes Post an Abstract Class
    virtual void display() = 0;

    // These reaction methods are shared by all post types
    void addHeard()     { heardCount++; }
    void addSupport()   { supportCount++; }
    void addInspiring() { inspiringCount++; }

    // Shows the reaction counts
    void showReactions() {
        setColor(3);
        cout << "    Reactions -> ";
        setColor(2);  cout << "[Heard: "     << heardCount << "] ";
        setColor(14); cout << "[Support: "   << supportCount << "] ";
        setColor(6);  cout << "[Inspiring: " << inspiringCount << "]";
        resetColor();
        cout << endl;
    }

    string getAuthor()  { return author; }
    string getContent() { return content; }
};


// ============================================================
//  CLASS 4: SupportPost (Child of Post)
//  PURPOSE: A named post where author is visible
//  OOP CONCEPT: Inheritance from Post
// ============================================================
class SupportPost : public Post {
private:
    string circle; // which support circle this was posted in

public:
    // Constructor calls parent constructor using : Post(a, c)
    SupportPost(string author, string content, string circleName)
        : Post(author, content) {
        circle = circleName;
    }

    // OVERRIDE the display() method (Polymorphism)
    void display() override {
        printLine('-', 50);
        setColor(2);
        cout << "  [" << circle << "] ";
        setColor(14);
        cout << author << " says:" << endl;
        resetColor();
        cout << "  \"" << content << "\"" << endl;
        showReactions();
    }
};


// ============================================================
//  CLASS 5: AnonymousPost (Child of Post)
//  PURPOSE: A post where author identity is hidden
//  OOP CONCEPT: Inheritance + Polymorphism (different display behavior)
// ============================================================
class AnonymousPost : public Post {
public:
    // Constructor
    AnonymousPost(string author, string content)
        : Post(author, content) {
        // author stored privately but NOT shown in display
    }

    // OVERRIDE display() differently than SupportPost
    void display() override {
        printLine('-', 50);
        setColor(4);
        cout << "  [ANONYMOUS CONFESSION]" << endl;
        resetColor();
        cout << "  \"" << content << "\"" << endl;
        showReactions();
        // Note: author's identity is intentionally hidden here
    }
};


// ============================================================
//  CLASS 6: SupportCircle
//  PURPOSE: A community group focused on a specific wellness topic
//  OOP CONCEPT: Encapsulation + composition (uses Post objects)
// ============================================================
class SupportCircle {
private:
    string             circleName;   // e.g., "Anxiety", "Burnout"
    vector<string>     members;      // usernames who joined
    vector<Post*>      posts;        // list of Post pointers (polymorphism!)

public:
    // Constructor
    SupportCircle(string name) {
        circleName = name;
    }

    // Destructor - clean up Post objects from memory
    ~SupportCircle() {
        for (int i = 0; i < (int)posts.size(); i++) {
            delete posts[i]; // free the memory we allocated
        }
    }

    // Adds a member to this circle
    void joinCircle(string username) {
        // Check if already a member
        for (int i = 0; i < (int)members.size(); i++) {
            if (members[i] == username) {
                setColor(6);
                cout << "  You already joined " << circleName << "!\n";
                resetColor();
                return;
            }
        }
        members.push_back(username);
        setColor(2);
        cout << "  You joined the " << circleName << " Support Circle!\n";
        resetColor();
    }

    // Checks if a user is in this circle
    bool isMember(string username) {
        for (int i = 0; i < (int)members.size(); i++) {
            if (members[i] == username) return true;
        }
        return false;
    }

    // Adds a support post
    void addSupportPost(string author, string content) {
        // 'new' creates a SupportPost object on the heap
        posts.push_back(new SupportPost(author, content, circleName));
    }

    // Adds an anonymous post
    void addAnonPost(string author, string content) {
        posts.push_back(new AnonymousPost(author, content));
    }

    // Displays all posts in this circle
    void displayFeed() {
        setColor(14);
        cout << "\n  === " << circleName << " Support Circle Feed ===\n";
        resetColor();

        if (posts.empty()) {
            setColor(6);
            cout << "  No posts yet. Be the first to share!\n";
            resetColor();
            return;
        }

        // POLYMORPHISM IN ACTION:
        // We call display() on a Post* pointer.
        // C++ automatically calls the correct version
        // (SupportPost::display OR AnonymousPost::display)
        for (int i = 0; i < (int)posts.size(); i++) {
            posts[i]->display(); // virtual dispatch!
        }
    }

    // Adds a reaction to the last post
    void reactToLastPost(int reactionType) {
        if (posts.empty()) {
            cout << "  No posts to react to!\n";
            return;
        }
        Post* lastPost = posts[posts.size() - 1];
        if      (reactionType == 1) lastPost->addHeard();
        else if (reactionType == 2) lastPost->addSupport();
        else if (reactionType == 3) lastPost->addInspiring();
        setColor(2);
        cout << "  Reaction added!\n";
        resetColor();
    }

    string getName()        { return circleName; }
    int    getMemberCount() { return (int)members.size(); }
    int    getPostCount()   { return (int)posts.size(); }
};


// ============================================================
//  CLASS 7: User
//  PURPOSE: Represents a registered user of NeuraSync
//  OOP CONCEPT: Encapsulation (private data, public methods)
// ============================================================
class User {
private:
    string username;
    string password;
    string displayName;
    bool   isLoggedIn;

public:
    // Constructor
    User() {
        isLoggedIn = false;
    }

    // Registration
    bool registerUser(string uname, string pass, string dname) {
        // Check if username file already exists
        ifstream checkFile(uname + "_user.txt");
        if (checkFile.is_open()) {
            checkFile.close();
            setColor(4);
            cout << "  Username already taken! Try another.\n";
            resetColor();
            return false;
        }

        username    = uname;
        password    = pass;
        displayName = dname;
        saveToFile();
        isLoggedIn = true;
        return true;
    }

    // Login
    bool login(string uname, string pass) {
        ifstream file(uname + "_user.txt");
        if (!file.is_open()) {
            setColor(4);
            cout << "  User not found!\n";
            resetColor();
            return false;
        }

        string savedPass, savedDisplay;
        getline(file, savedPass);
        getline(file, savedDisplay);
        file.close();

        if (savedPass == pass) {
            username    = uname;
            password    = savedPass;
            displayName = savedDisplay;
            isLoggedIn  = true;
            return true;
        } else {
            setColor(4);
            cout << "  Wrong password!\n";
            resetColor();
            return false;
        }
    }

    void logout() { isLoggedIn = false; }

    // Getters
    string getUsername()    { return username; }
    string getDisplayName() { return displayName; }
    bool   getIsLoggedIn()  { return isLoggedIn; }

    // Save user credentials to file
    void saveToFile() {
        ofstream file(username + "_user.txt");
        if (file.is_open()) {
            file << password    << "\n";
            file << displayName << "\n";
            file.close();
        }
    }
};


// ============================================================
//  CLASS 8: NeuraFeed (Main Application Controller)
//  PURPOSE: Ties everything together; the main app hub
//  OOP CONCEPT: Composition - contains User, WellnessProfile, Circles
// ============================================================
class NeuraFeed {
private:
    User             currentUser;
    WellnessProfile* wellnessProfile; // pointer (created after login)
    SupportCircle*   circles[5];      // 5 predefined support circles
    int              circleCount;

    // Gets today's date as a string
    string getTodayDate() {
        time_t now = time(0);
        tm*    t   = localtime(&now);
        char   buf[20];
        sprintf(buf, "%02d/%02d/%d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
        return string(buf);
    }

    // Mood logging menu
    void moodMenu() {
        system("cls");
        printBanner();
        setColor(14);
        cout << "\n  === LOG YOUR MOOD ===\n\n";
        resetColor();

        cout << "  How are you feeling today? (1=Terrible, 10=Amazing): ";
        int score;
        cin >> score;
        cin.ignore();

        if (score < 1 || score > 10) {
            setColor(4);
            cout << "  Invalid score! Enter 1-10.\n";
            resetColor();
            Sleep(1500);
            return;
        }

        cout << "  Write a short journal note (optional, press Enter to skip): ";
        string journal;
        getline(cin, journal);
        if (journal.empty()) journal = "No note today.";

        wellnessProfile->addMood(getTodayDate(), score, journal);

        setColor(2);
        cout << "\n  Mood logged successfully!\n";
        resetColor();

        // Check for crisis after every mood entry
        if (wellnessProfile->isCrisisDetected()) {
            wellnessProfile->showCrisisAlert();
        }

        Sleep(1500);
    }

    // Support Circles menu
    void circlesMenu() {
        int choice = -1;
        while (choice != 0) {
            system("cls");
            printBanner();
            setColor(14);
            cout << "\n  === SUPPORT CIRCLES ===\n\n";
            resetColor();

            // Display all circles
            for (int i = 0; i < circleCount; i++) {
                cout << "  [" << (i + 1) << "] " << circles[i]->getName();
                setColor(3);
                cout << "  (" << circles[i]->getMemberCount() << " members, "
                     << circles[i]->getPostCount() << " posts)";
                resetColor();
                cout << endl;
            }
            cout << "  [0] Back\n\n";
            cout << "  Choose a circle: ";
            cin >> choice;
            cin.ignore();

            if (choice >= 1 && choice <= circleCount) {
                circleDetailMenu(circles[choice - 1]);
            }
        }
    }

    // Inside a specific circle
    void circleDetailMenu(SupportCircle* circle) {
        int choice = -1;
        while (choice != 0) {
            system("cls");
            printBanner();
            setColor(14);
            cout << "\n  === " << circle->getName() << " CIRCLE ===\n\n";
            resetColor();
            cout << "  [1] View Feed\n";
            cout << "  [2] Join this Circle\n";
            cout << "  [3] Post (Named)\n";
            cout << "  [4] Post Anonymously\n";
            cout << "  [5] React to Latest Post\n";
            cout << "  [0] Back\n\n";
            cout << "  Choice: ";
            cin >> choice;
            cin.ignore();

            if (choice == 1) {
                system("cls");
                circle->displayFeed();
                cout << "\n  Press Enter to continue...";
                cin.get();
            }
            else if (choice == 2) {
                circle->joinCircle(currentUser.getUsername());
                Sleep(1500);
            }
            else if (choice == 3) {
                if (!circle->isMember(currentUser.getUsername())) {
                    setColor(4);
                    cout << "  Join this circle first!\n";
                    resetColor();
                    Sleep(1500);
                    continue;
                }
                cout << "  Write your post: ";
                string msg;
                getline(cin, msg);
                circle->addSupportPost(currentUser.getDisplayName(), msg);
                setColor(2); cout << "  Posted!\n"; resetColor();
                Sleep(1200);
            }
            else if (choice == 4) {
                cout << "  Write your anonymous confession: ";
                string msg;
                getline(cin, msg);
                circle->addAnonPost(currentUser.getUsername(), msg);
                setColor(2); cout << "  Anonymous post published!\n"; resetColor();
                Sleep(1200);
            }
            else if (choice == 5) {
                cout << "  React: [1] Heard  [2] Support  [3] Inspiring: ";
                int r;
                cin >> r;
                cin.ignore();
                circle->reactToLastPost(r);
                Sleep(1200);
            }
        }
    }

    // Auth screen
    bool authScreen() {
        int choice = -1;
        while (choice != 1 && choice != 2) {
            system("cls");
            printBanner();
            setColor(14);
            typePrint("\n  Welcome to NeuraSync — Your Wellness Community", 25);
            resetColor();
            cout << "\n  [1] Login\n  [2] Register\n  [0] Exit\n\n  Choice: ";
            cin >> choice;
            cin.ignore();

            if (choice == 0) return false;

            if (choice == 1) {
                string u, p;
                cout << "\n  Username: "; getline(cin, u);
                cout << "  Password: "; getline(cin, p);
                if (currentUser.login(u, p)) {
                    showLoading("Logging you in");
                    return true;
                }
                Sleep(1500);
                choice = -1;
            }
            else if (choice == 2) {
                string u, p, d;
                cout << "\n  Choose username : "; getline(cin, u);
                cout << "  Choose password : "; getline(cin, p);
                cout << "  Display name   : "; getline(cin, d);
                if (currentUser.registerUser(u, p, d)) {
                    showLoading("Creating your account");
                    return true;
                }
                Sleep(1500);
                choice = -1;
            }
        }
        return false;
    }

public:
    // Constructor - sets up the 5 support circles
    NeuraFeed() {
        wellnessProfile = nullptr;
        circleCount     = 5;

        circles[0] = new SupportCircle("Anxiety");
        circles[1] = new SupportCircle("Burnout");
        circles[2] = new SupportCircle("Grief");
        circles[3] = new SupportCircle("Academic Stress");
        circles[4] = new SupportCircle("Motivation");
    }

    // Destructor - clean up dynamic memory
    ~NeuraFeed() {
        delete wellnessProfile;
        for (int i = 0; i < circleCount; i++) {
            delete circles[i];
        }
    }

    // Main application loop
    void run() {
        if (!authScreen()) return; // exit if user cancels

        // Create wellness profile for the logged-in user
        wellnessProfile = new WellnessProfile(currentUser.getUsername());

        int choice = -1;
        while (choice != 0) {
            system("cls");
            printBanner();

            // Greeting
            setColor(2);
            cout << "\n  Hello, " << currentUser.getDisplayName() << "!";
            setColor(3);
            cout << "  Streak: " << wellnessProfile->getStreak() << " days  ";
            setColor(14);
            cout << "  7-Day Avg: " << wellnessProfile->getWeeklyAverage() << "/10\n";
            resetColor();

            printLine('-');
            cout << "  [1] Log Today's Mood\n";
            cout << "  [2] View Mood History\n";
            cout << "  [3] Wellness Dashboard\n";
            cout << "  [4] Support Circles\n";
            cout << "  [0] Logout & Exit\n";
            printLine('-');
            cout << "  Choice: ";

            cin >> choice;
            cin.ignore();

            if      (choice == 1) moodMenu();
            else if (choice == 2) {
                system("cls");
                wellnessProfile->displayAllLogs();
                cout << "\n  Press Enter to continue...";
                cin.get();
            }
            else if (choice == 3) {
                system("cls");
                wellnessProfile->showDashboard();
                cout << "\n  Press Enter to continue...";
                cin.get();
            }
            else if (choice == 4) circlesMenu();
        }

        setColor(3);
        typePrint("\n  Take care of yourself. See you tomorrow!", 30);
        resetColor();
        Sleep(1500);
    }
};


// ============================================================
//  MAIN FUNCTION - Entry point of the program
// ============================================================
int main() {
    // Set console title
    SetConsoleTitle("NeuraSync - Wellness Integrated Social Network");

    // Create and run the application
    NeuraFeed app;
    app.run();

    return 0;
}
