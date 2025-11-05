#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// Abstract base class
class CoreGame {
public:
    virtual ~CoreGame() = default;
    virtual void display() const = 0;
};

// Node class using linked list
template<typename T>
class Node {
private:
    T* data;
    Node* next;

public:
    Node(T* item) : data(item), next(nullptr) {}

    T* get_Data() const { return data; }
    Node* get_Next() const { return next; }
    void set_Next(Node* n) { next = n; }

    ~Node() = default;
};

// Template class for basic operations using linked list
template<typename T>
class GameContainer {
private:
    Node<T>* head;
    int size_l;

public:
    GameContainer() : head(nullptr), size_l(0) {}

    void add(T* item) {
        Node<T>* newNode = new Node<T>(item);
        if (!head) {
            head = newNode;
        } else {
            Node<T>* current = head;
            while (current->get_Next()) {
                current = current->get_Next();
            }
            current->set_Next(newNode);
        }
        size_l++;
    }

    T* find(int id) {
        Node<T>* current = head;
        while (current) {
            if (current->get_Data()->get_Number() == id) {
                return current->get_Data();
            }
            current = current->get_Next();
        }
        return nullptr;
    }

    T* getAt(int index) {
        if (index < 0 || index >= size_l) return nullptr;
        Node<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->get_Next();
        }
        return current->get_Data();
    }

    int get_Size() const { return size_l; }

    //Method for finding the leader of the ranking table
    T* findMaxPoints() {
        if (!head) return nullptr;

        T* topPlayer = head->get_Data();
        Node<T>* current = head->get_Next();

        while (current) {
            if (current->get_Data()->get_Points() > topPlayer->get_Points()) {
                topPlayer = current->get_Data();
            }
            current = current->get_Next();
        }
        return topPlayer;
    }

    ~GameContainer() {
        Node<T>* current = head;
        while (current) {
            Node<T>* next = current->get_Next();
            delete current->get_Data();
            delete current;
            current = next;
        }
    }
};

// Player class containing all the characteristics
class Player : public CoreGame {
private:
    int number;
    string surname;
    string firstName;
    int height;
    double weight;
    int points;
    int yearOfBirth;
    int fights; //Participated fights
    int wins;
    int ties;
    int losses;

public:
    // Constructor
    Player() : number(0), height(0), weight(0.0), points(0),
               yearOfBirth(0), fights(0), wins(0), ties(0), losses(0) {}

    // Destructor
    virtual ~Player() = default;

    // List of our Getters
    int get_Number() const { return number; }
    string get_Surname() const { return surname; }
    string get_FirstName() const { return firstName; }
    int get_Height() const { return height; }
    double get_Weight() const { return weight; }
    int get_Points() const { return points; }
    int getYearOfBirth() const { return yearOfBirth; }
    int get_Fights() const { return fights; }
    int get_Wins() const { return wins; }
    int get_Ties() const { return ties; }
    int get_Losses() const { return losses; }

    // List of our Setters
    void set_Number(int n) { number = n; }
    void set_Surname(const string& s) { surname = s; }
    void set_FirstName(const string& f) { firstName = f; }
    void set_Height(int h) { height = h; }
    void set_Weight(double w) { weight = w; }
    void setYearOfBirth(int y) { yearOfBirth = y; }

    // Combat management methods
    bool canFight() const {
        return fights < 4;
    }
    void Win() {
        if(canFight()) {
            points += 10;
            wins++;
            fights++;
        }
    }

    void Tie() {
        if(canFight()) {
            points += 5;
            ties++;
            fights++;
        }
    }

    void Loss() {
        if(canFight()) {
            losses++;
            fights++;
        }
    }



    // Operator overloading of (>>)
    friend istream& operator>>(istream& is, Player& player) {
        cout << "Enter player number: ";
        if (!(is >> player.number)) {
            is.clear();
            is.ignore(1000, '\n');
            return is;
        }

        cout << "Enter surname: ";
        if (!(is >> player.surname)) {
            is.clear();
            is.ignore(1000, '\n');
            return is;
        }

        cout << "Enter first name: ";
        if (!(is >> player.firstName)) {
            is.clear();
            is.ignore(1000, '\n');
            return is;
        }

        cout << "Enter height (cm): ";
        if (!(is >> player.height)) {
            is.clear();
            is.ignore(1000, '\n');
            return is;
        }

        cout << "Enter weight (kg): ";
        if (!(is >> player.weight)) {
            is.clear();
            is.ignore(1000, '\n');
            return is;
        }

        cout << "Enter year of birth: ";
        if (!(is >> player.yearOfBirth)) {
            is.clear();
            is.ignore(1000, '\n');
            return is;
        }

        player.points = 0;
        player.fights = 0;
        player.wins = 0;
        player.ties = 0;
        player.losses = 0;

        return is;
    }

    // Operator overloading of (<<)
    friend ostream& operator<<(ostream& os, const Player& player) {
        os << player.firstName << " " << player.surname
           << ", " << player.yearOfBirth
           << ", " << player.height << "cm"
           << ", " << player.weight << "kg"
           << ", participated in " << player.fights << " combat games: "
           << player.wins << " x won, " << player.ties << " x tie, "
           << player.losses << " x lost which lead to (( " << player.points << ")) points";
        return os;
    }

    // Operator overloading of (>=)
    bool operator>=(const Player& other) const {
        return points >= other.points;
    }

    // Virtual function
    void display() const override {
        cout << *this << endl;
    }

    // Helper function to convert integer to string
    string intToString(int num) const {
        if (num == 0) return "0";

        string result = "";
        bool negative = false;

        if (num < 0) {
            negative = true;
            num = -num;
        }

        while (num > 0) {
            result = char('0' + (num % 10)) + result;
            num /= 10;
        }

        if (negative) {
            result = "-" + result;
        }

        return result;
    }

    // Helper function to convert double to string
    string doubleToString(double num) const {
        int intPart = (int)num;
        double fracPart = num - intPart;

        string result = intToString(intPart);

        if (fracPart > 0.01) {  // Only show decimal if significant
            result += ".";
            fracPart *= 10;
            result += char('0' + (int)fracPart);
        }

        return result;
    }

    // Method to compare physical attributes
    string compareWith(const Player& other) const {
        string result = firstName + " " + surname;

        int heightDiff;
        double weightDiff;
        heightDiff = height - other.height;
        weightDiff = weight - other.weight;

        if(heightDiff > 0) {
            result += " is " + intToString(heightDiff) + " cm taller";
        } else if(heightDiff < 0) {
            result += " is " + intToString(-heightDiff) + " cm shorter";
        } else {
            result += " has the same height";
        }

        result += " and ";

        if(weightDiff > 0) {
            result += doubleToString(weightDiff) + " kg heavier";
        } else if(weightDiff < 0) {
            result += doubleToString(-weightDiff) + " kg lighter";
        } else {
            result += " has the same weight";
        }

        result += " than " + other.firstName + " " + other.surname;

        return result;
    }
};

// Combat class using linked list
class Combat {
private:
    Player* player1;
    Player* player2;
    Player* winner;
    bool isTie;
    Combat* next;

public:
    Combat(Player* p1, Player* p2) : player1(p1), player2(p2), winner(nullptr), isTie(false), next(nullptr) {}

    void set_Winner(Player* w) { winner = w; }
    void set_Tie(bool tie) { isTie = tie; }
    void set_Next(Combat* n) { next = n; }

    Player* get_Winner() const { return winner; }
    bool get_Tie() const { return isTie; }
    Combat* get_Next() const { return next; }
    Player* get_Player1() const { return player1; }
    Player* get_Player2() const { return player2; }
};

// Combat manager using linked list
class CombatList {
private:
    Combat* head;

public:
    CombatList() : head(nullptr) {}

    void addCombat(Combat* combat) {
        if(!head) {
            head = combat;
        } else {
            Combat* current = head;
            while(current->get_Next()) {
                current = current->get_Next();
            }
            current->set_Next(combat);
        }
    }

    ~CombatList() {
        Combat* current = head;
        while(current) {
            Combat* next = current->get_Next();
            delete current;
            current = next;
        }
    }
};

// Handling errors using class
class GameError {
private:
    string message;
public:
    GameError(const string& msg) : message(msg) {}
    string what() const { return message; }
};

// Main game management class
class CombatGameManager {
private:
    GameContainer<Player> players;
    CombatList combats;

public:
    void createPlayer() {
        Player* newPlayer = nullptr;
        // Handling errors using try and catch
        try {
            newPlayer = new Player();
            cin >> *newPlayer;

            // Check for maximum players first (Error code 1)
            if(players.get_Size() >= 6) {
                throw 1;
            }

            // Check for unique number (Error code 2)
            if(players.find(newPlayer->get_Number()) != nullptr) {
                throw 2;
            }

            players.add(newPlayer);
            cout << "Player created successfully!" << endl;

        } catch(int errorCode) {
            if(errorCode == 1) {
                cout << "Error: Maximum 6 players allowed!" << endl;
            } else if(errorCode == 2) {
                cout << "Error: Player number must be unique!" << endl;
            }
            if(newPlayer) {
                delete newPlayer;
            }
        } catch(const GameError& e) {
            cout << "Error creating player: " << e.what() << endl;
            if(newPlayer) {
                delete newPlayer;
            }
        }
    }

    void manageCombat() {
        try {
            if(players.get_Size() < 2) {
                throw 3;
            }

            int player1Num, player2Num;
            cout << "Enter first player number: ";
            cin >> player1Num;
            cout << "Enter second player number: ";
            cin >> player2Num;

            if(player1Num == player2Num) {
                throw 4;
            }

            Player* p1 = players.find(player1Num);
            Player* p2 = players.find(player2Num);

            if(!p1 || !p2) {
                throw 5;
            }

            if(!p1->canFight() || !p2->canFight()) {
                throw 6;
            }

            cout << "Combat result (1: Player 1 wins, 2: Player 2 wins, 3: Tie): ";
            int result;
            cin >> result;

            Combat* combat = new Combat(p1, p2);

            switch(result) {
                case 1:
                    p1->Win();
                    p2->Loss();
                    combat->set_Winner(p1);
                    cout << "Winner: " << p1->get_FirstName() << " " << p1->get_Surname() << endl;
                    cout << p1->compareWith(*p2) << endl;
                    break;
                case 2:
                    p2->Win();
                    p1->Loss();
                    combat->set_Winner(p2);
                    cout << "Winner: " << p2->get_FirstName() << " " << p2->get_Surname() << endl;
                    cout << p2->compareWith(*p1) << endl;
                    break;
                case 3:
                    p1->Tie();
                    p2->Tie();
                    combat->set_Tie(true);
                    cout << "Combat ended in a tie!" << endl;
                    break;
                default:
                    delete combat;
                    throw 7;
            }

            combats.addCombat(combat);
            cout << "Combat recorded successfully!" << endl;

        } catch(int errorCode) {
            if(errorCode == 3) {
                cout << "Need at least 2 players to start a combat!" << endl;
            } else if(errorCode == 4) {
                cout << "Player cannot fight against themselves!" << endl;
            } else if(errorCode == 5) {
                cout << "One or both players not found!" << endl;
            } else if(errorCode == 6) {
                cout << "One or both players have reached maximum fights (3)!" << endl;
            } else if(errorCode == 7) {
                cout << "Invalid result!" << endl;
            }
        } catch(const GameError& e) {
            cout << "Error managing combat: " << e.what() << endl;
        }
    }

    void outputAllPlayers() {
        try {
            if(players.get_Size() == 0) {
                throw 8;
            }

            cout << "\n=== All Players ===" << endl;
            for(int i = 0; i < players.get_Size(); i++) {
                Player* player = players.getAt(i);
                if(player) {
                    cout << *player << endl;
                }
            }

        } catch(int errorCode) {
            if(errorCode == 8) {
                cout << "No players registered!" << endl;
            }
        } catch(const GameError& e) {
            cout << "Error outputting players: " << e.what() << endl;
        }
    }

    void outputWinner() {
        try {
            if(players.get_Size() == 0) {
                throw 9;
            }

            Player* winner = players.findMaxPoints();

            if(winner) {
                cout << "\n=== Overall Winner ===" << endl;
                cout << *winner << endl;
            } else {
                throw 10;
            }

        } catch(int errorCode) {
            if(errorCode == 9) {
                cout << "No players registered!" << endl;
            } else if(errorCode == 10) {
                cout << "No winner found!" << endl;
            }
        } catch(const GameError& e) {
            cout << "Error finding winner: " << e.what() << endl;
        }
    }

    void saveToFile() {
        try {
            ofstream file("combat_records.txt");
            if(!file.is_open()) {
                throw GameError("Cannot open file for writing");
            }

            for(int i = 0; i < players.get_Size(); i++) {
                Player* player = players.getAt(i);
                if(player) {
                    file << intToString(player->get_Number()) << " "
                         << player->get_Surname() << " "
                         << player->get_FirstName() << " "
                         << intToString(player->get_Height()) << " "
                         << doubleToString(player->get_Weight()) << " "
                         << intToString(player->getYearOfBirth()) << " "
                         << intToString(player->get_Points()) << " "
                         << intToString(player->get_Fights()) << endl;
                }
            }

            file.close();
            cout << "Data saved to file successfully!" << endl;

        } catch(const GameError& e) {
            cout << "Error saving to file: " << e.what() << endl;
        }
    }

    void loadFromFile() {
        try {
            ifstream file("combat_records.txt");
            if(!file.is_open()) {
                cout << "No saved data file found." << endl;
                return;
            }

            string line;
            while(getline(file, line)) {
                Player* player = new Player();

                int num, height, year, points, fights;
                string surname, firstName;
                double weight;

                if(parsePlayerData(line, num, surname, firstName, height, weight, year, points, fights)) {
                    player->set_Number(num);
                    player->set_Surname(surname);
                    player->set_FirstName(firstName);
                    player->set_Height(height);
                    player->set_Weight(weight);
                    player->setYearOfBirth(year);

                    players.add(player);
                } else {
                    delete player;
                }
            }

            file.close();
            cout << "Data loaded from file successfully!" << endl;

        } catch(const GameError& e) {
            cout << "Error loading from file: " << e.what() << endl;
        }
    }

    // Helper function to convert integer to string
    string intToString(int num) {
        if (num == 0) return "0";

        string result = "";
        bool negative = false;

        if (num < 0) {
            negative = true;
            num = -num;
        }

        while (num > 0) {
            result = char('0' + (num % 10)) + result;
            num /= 10;
        }

        if (negative) {
            result = "-" + result;
        }

        return result;
    }

    // Helper function to convert double to string
    string doubleToString(double num) {
        int intPart = (int)num;
        double fracPart = num - intPart;

        string result = intToString(intPart);

        if (fracPart > 0.01) {  // Only show decimal if significant
            result += ".";
            fracPart *= 10;
            result += char('0' + (int)fracPart);
        }

        return result;
    }

    // Helper function for parsing player data from file
    bool parsePlayerData(const string& line, int& num, string& surname, string& firstName,
                        int& height, double& weight, int& year, int& points, int& fights) {
        // Simple parsing implementation would go here
        // For now, returning false to indicate parsing not implemented
        return false;
    }
};

// Main function with menu
int main() {
    CombatGameManager manager;
    int choice;

    cout << "=== Combat Game Management System ===" << endl;
    cout << "Loading saved data..." << endl;
    manager.loadFromFile();

    do {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Create Player" << endl;
        cout << "2. Manage Combat Game" << endl;
        cout << "3. Output All Players" << endl;
        cout << "4. Output Winner" << endl;
        cout << "5. Save Data to File" << endl;
        cout << "6. Exit Program" << endl;
        cout << "Choose option (1-6): ";

        cin >> choice;

        switch(choice) {
            case 1:
                manager.createPlayer();
                break;
            case 2:
                manager.manageCombat();
                break;
            case 3:
                manager.outputAllPlayers();
                break;
            case 4:
                manager.outputWinner();
                break;
            case 5:
                manager.saveToFile();
                break;
            case 6:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }

    } while(choice != 6);

    return 0;
}
