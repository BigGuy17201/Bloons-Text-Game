#include "Game.h"
using namespace std;

// Name: Game() - Default Constructor
    // Description: Creates a new Game and populates money, round, and health
    // Preconditions: None
    // Postconditions: Initializes all game variables to defaults (constants)
    // including rounds played
Game::Game() {
    m_curRound = START_ROUND; //Starting round
    m_curLife = START_LIFE; //Starting life (num damage before losing game)
    m_curMoney = START_MONEY; //Starting money for player
}
// Name: ~Game
// Description: Destructor
// Preconditions: None
// Postconditions: Deallocates anything dynamically allocated in Game
Game::~Game() {
    m_bloons.clear();
    m_monkeys.clear();
}
// Name: PrintMap()
// Description: For each location on the path, outputs the bloons and the monkeys (or none)
// Precondition: None
// Postcondition: None
void Game::PrintMap() {
    for (int i = 0; i < PATH_LENGTH; i++) {
        cout << "**Location " << i + 1 << "**" << endl;
        cout << "--Monkeys--" << endl;
        for (int x = 0; x < m_monkeys.size(); x++) {
            if (m_monkeys[x]->GetLocation() == i) {
                cout << x + 1 << ". " << m_monkeys[x]->GetType() << " Monkey: Location " << m_monkeys[x]->GetLocation() + 1 << " Damage: " << m_monkeys[x]->GetDamage() << endl;
            }
        }
        cout << endl;
        cout << "<<Bloons>>" << endl;
        for (int y = 0; y < m_bloons.size(); y++) {
            if (m_bloons[y]->GetLocation() == i) {
                cout << "Bloon: " << m_bloons[y]->GetColor() << " Health: " << m_bloons[y]->GetHealth() << endl;
            }
        }
        cout << endl;
    }
}
// Name: ImproveMonkey
// Description: Asks the user which monkey they would like to improve
//              Increases chosen monkey's damage by IMPROVE_VALUE above
// Precondition: Must have monkeys in m_monkeys and have enough money to pay (COST_IMPROVE)
// Postcondition: Monkey's damage is permanently improved
void Game::ImproveMonkey() {
    if (m_curMoney >= COST_IMPROVE && m_monkeys.size() > 0) {
        int num;
        bool val = true;
        while (val == true) {
            cout << "Which monkey would you like to improve (1-" << m_monkeys.size() << ")" << endl;
            for (int x = 0; x < m_monkeys.size(); x++) {
                cout << x + 1 << ". " << m_monkeys[x]->GetType() << " Monkey: Location " << m_monkeys[x]->GetLocation() + 1<< " Damage: " << m_monkeys[x]->GetDamage() << endl;
            }
            cin >> num;
            if (num > 0 && num <= m_monkeys.size()) {
                val = false;
            }
        }
        int nDamage = m_monkeys[num - 1]->GetDamage() + IMPROVE_VALUE;
        m_monkeys[num - 1]->SetDamage(nDamage);
        m_curMoney -= COST_IMPROVE;
    }
    else {
        cout << "Not Enough Money or No Monkeys" << endl;
    }
}
// Name: BuyMonkey
// Description: Asks the user which monkey they would like to buy
//            Reduces m_curMoney and then calls PlaceMonkey (which creates and places new monkey)
// Precondition: Must have enough money to pay (COST_DART, COST_BOOMERANG, or COST_BOMB)
// Postcondition: Specified monkey is added a chosen location on the path
void Game::BuyMonkey() {
    bool val = true;
    int num;
    while (val == true){
        cout << "What type of monkey would you like to buy?\n"
            << "1. Dart Monkey\n"
            << "2. Boomerang Monkey\n"
            << "3. Bomb Monkey\n"
            << "4. Cancel\n";
        cin >> num;
        if (num > 0 && num <= 4) {
            val = false;
        }
    }
    switch (num)
    {
    case 1:
        if (m_curMoney >= COST_DART) {
            m_curMoney -= COST_DART;
            PlaceMonkey(1);
        }
        else {
            cout << "You don't have enough money to buy a Dart Monkey." << endl;
        }
        break;
    case 2:
        if (m_curMoney >= COST_BOOMERANG) {
            m_curMoney -= COST_BOOMERANG;
            PlaceMonkey(2);
        }
        else {
            cout << "You don't have enough money to buy a Boomerang Monkey." << endl;
        }
        break;
    case 3:
        if (m_curMoney >= COST_BOMB) {
            m_curMoney -= COST_BOMB;
            PlaceMonkey(3);
        }
        else {
            cout << "You don't have enough money to buy a Bomb Monkey." << endl;
        }
        break;
    default:
        break;
    }
}

// Name: PlaceMonkey(int choice)
// Description: Based on monkey purchased in BuyMonkey, asks user where to place new monkey
//              Dynamically allocates new monkey and populates location and adds to m_monkey
// Preconditions: Successfully purchased new monkey
// Postconditions: New monkey is added to m_monkey at chosen location
void Game::PlaceMonkey(int choice) {
    bool val = true;
    int location;
    while (val == true) {
        cout << "Where would you like to place the new monkey? (1-" << PATH_LENGTH << ") " << endl;
        cin >> location;
        if (location > 0 && location <= PATH_LENGTH) {
            val = false;
        }
    }
    if (choice == 1) {
        Dart* newDart = new Dart("Dart", DAMAGE_DART, location - 1);
        m_monkeys.push_back(newDart);
        cout << "New Dart monkey placed in location " << location<< endl;
    }
    else if (choice == 2) {
        Boomerang* newBoom = new Boomerang("Boomerang", DAMAGE_BOOM, location - 1);
        m_monkeys.push_back(newBoom);
        cout << "New Boomerang monkey placed in location " << location << endl;
    }
    else if (choice == 3) {
        Bomb* newBomb = new Bomb("Bomb", DAMAGE_BOMB, location - 1);
        m_monkeys.push_back(newBomb);
        cout << "New Bomb monkey placed in location " << location << endl;
    }
    else {
        cout << "Invalid choice." << endl;
    }
}


// Name: StartGame()
// Description: Welcomes the player to the game. Continually calls MainMenu until user quits
// Preconditions: None
// Postconditions: Thanks user when quitting
void Game::StartGame() {
    cout << "Welcome to UMBC Bloons!" << endl;
    int num = 0;
    while (num != 6) { // run till return 6
        num = MainMenu();
    }
}
// Name: MainMenu()
// Description: Checks to see if player still has life. If m_curLife <= 0, game ends with loss.
//              Display menu (View Map, Buy New Monkey, Improve Existing Monkey
//              Progress Round, Check Stats, or Quit).
//              Calls function related to user choice.
// Preconditions: None
// Postconditions: Game continues until quit or player runs out of life
int Game::MainMenu() {
    if (m_curLife < 1) {
        cout<<"Sorry, you have lost the game."<<endl;
        Stats();
        cout << "Thanks for playing!" << endl;
        return 6;
    }
    int choice;
    cout << "What would you like to do?\n"
        << "1. View Map\n"
        << "2. Buy New Monkey\n"
        << "3. Improve Existing Monkey\n"
        << "4. Progress Round\n"
        << "5. Check Stats\n"
        << "6. Quit\n";
    cin >> choice;
    switch (choice) {
    case 1:
        PrintMap();
        return 1;
        break;
    case 2:
        BuyMonkey();
        return 2;
        break;
    case 3:
        ImproveMonkey();
        return 3;
        break;
    case 4:
        PlayRound();
        return 4;
        break;
    case 5:
        Stats();
        return 5;
        break;
    case 6:
        cout << "Thanks for playing!" << endl;
        return 6;
        break;
    default:
        cout << "Invalid Input " << endl;
        break;
    }
    return 0;
}
// Name: Stats()
// Description: Displays the information about the game
//              (current round, number of monkeys, money, and lives left)
// Preconditions: None
// Postconditions: None
void Game::Stats() {
    cout << "* *CURRENT STATS * *" << endl;
    cout << "Current Round : " << m_curRound << endl;
    cout << "Monkeys Working : " << m_monkeys.size() << endl;
    cout << "Current Money : " << m_curMoney << endl;
    cout << "Current Life : " << m_curLife << endl;
}
// Name: PlayRound()
// Description: Announces beginning and end of round
//              Calls PopulateBloons once then ResolveBattle once.
//              Calls RemovePopped (5 times due to erase function)
//              Calls MoveBloons once then calls CheckPath (5 times due to erase call)
//              Increments curRound
// Preconditions: None
// Postconditions: Round progresses
void Game::PlayRound() {
    cout << "Starting Round " << m_curRound << endl;
    PopulateBloons();
    ResolveBattle();
    int num = 0;
    while (num < 6) {
        RemovePopped();
            num++;
    }
    MoveBloons();
    num = 0;
    while (num < 6) {
        CheckPath();
        num++;
    }
    m_curRound++;
    cout << "Round " << m_curRound - 1 << " Completed" << endl;
}
// Name: PopulateBloons
// Description: Each round, dynamically allocated bloons added to path in position START_BLOON
//              Bloons have a minimum of 1 health.
//              For each round, the number of new bloons increases matching the round number
//              For example: Round 1 = 1 red bloon (health 1)
//              Round 2 = 1 red bloon (health 1) and 1 blue bloon (health 2)
//              Round 3 = 1 red (health 1) and 1 blue (health 2) and 1 green (health 3)
//              Round 4 = 1 red, 1 blue, 1 green, and 1 yellow (health 4) and so forth
//              Notifies user that a new bloon (with color) has appeared.
// Preconditions: Round is at least 1
// Postconditions: All new bloons populated
void Game::PopulateBloons() {
    if (m_curRound <= 6) {
        if (m_curRound == 1) {
            Basic* newBloon = new Basic(1, START_BLOON);
            m_bloons.push_back(newBloon);
            cout << "A New Red Bloon Appears!" << endl;
        }
        else if (m_curRound == 2) {
            Basic* newBloon = new Basic(1, START_BLOON);
            Basic* newBloon2 = new Basic(2, START_BLOON);
            m_bloons.push_back(newBloon);
            m_bloons.push_back(newBloon2);
            cout << "A New Red Bloon Appears!" << endl;
            cout << "A New Blue Bloon Appears!" << endl;
        }
        else if (m_curRound == 3) {
            Basic* newBloon = new Basic(1, START_BLOON);
            m_bloons.push_back(newBloon);
            Basic* newBloon2 = new Basic(2, START_BLOON);
            m_bloons.push_back(newBloon2);
            Basic* newBloon3 = new Basic(3, START_BLOON);
            m_bloons.push_back(newBloon3);
            cout << "A New Red Bloon Appears!" << endl;
            cout << "A New Blue Bloon Appears!" << endl;
            cout << "A New Green Bloon Has Appears!" << endl;
        }
        else if (m_curRound == 4) {
            Basic* newBloon = new Basic(1, START_BLOON);
            m_bloons.push_back(newBloon);
            Basic* newBloon2 = new Basic(2, START_BLOON);
            m_bloons.push_back(newBloon2);
            Basic* newBloon3 = new Basic(3, START_BLOON);
            m_bloons.push_back(newBloon3);
            Basic* newBloon4 = new Basic(4, START_BLOON);
            m_bloons.push_back(newBloon4);
            cout << "A New Red Bloon Appears!" << endl;
            cout << "A New Blue Bloon Appears!" << endl;
            cout << "A New Green Bloon Has Appears!" << endl;
            cout << "A New Yellow Bloon Has Appears!" << endl;
        }
        else if (m_curRound == 5) {
            Basic* newBloon = new Basic(1, START_BLOON);
            m_bloons.push_back(newBloon);
            Basic* newBloon2 = new Basic(2, START_BLOON);
            m_bloons.push_back(newBloon2);
            Basic* newBloon3 = new Basic(3, START_BLOON);
            m_bloons.push_back(newBloon3);
            Basic* newBloon4 = new Basic(4, START_BLOON);
            m_bloons.push_back(newBloon4);
            Basic* newBloon5 = new Basic(5, START_BLOON);
            m_bloons.push_back(newBloon5);
            cout << "A New Red Bloon Appears!" << endl;
            cout << "A New Blue Bloon Appears!" << endl;
            cout << "A New Green Bloon Has Appears!" << endl;
            cout << "A New Yellow Bloon Has Appears!" << endl;
            cout << "A New Pink Bloon Has Appears!" << endl;
        }
        else if (m_curRound == 6) {
            Basic* newBloon = new Basic(1, START_BLOON);
            m_bloons.push_back(newBloon);
            Basic* newBloon2 = new Basic(2, START_BLOON);
            m_bloons.push_back(newBloon2);
            Basic* newBloon3 = new Basic(3, START_BLOON);
            m_bloons.push_back(newBloon3);
            Basic* newBloon4 = new Basic(4, START_BLOON);
            m_bloons.push_back(newBloon4);
            Basic* newBloon5 = new Basic(5, START_BLOON);
            m_bloons.push_back(newBloon5);
            Basic* newBloon6 = new Basic(6, START_BLOON);
            m_bloons.push_back(newBloon6);
            cout << "A New Red Bloon Appears!" << endl;
            cout << "A New Blue Bloon Appears!" << endl;
            cout << "A New Green Bloon Has Appears!" << endl;
            cout << "A New Yellow Bloon Has Appears!" << endl;
            cout << "A New Pink Bloon Has Appears!" << endl;
            cout << "A New Black Bloon Has Appears!" << endl;
        }
    } 
    else {
        int op = m_curRound - 6;
        Basic* newBloon = new Basic(1, START_BLOON);
        m_bloons.push_back(newBloon);
        Basic* newBloon2 = new Basic(2, START_BLOON);
        m_bloons.push_back(newBloon2);
        Basic* newBloon3 = new Basic(3, START_BLOON);
        m_bloons.push_back(newBloon3);
        Basic* newBloon4 = new Basic(4, START_BLOON);
        m_bloons.push_back(newBloon4);
        Basic* newBloon5 = new Basic(5, START_BLOON);
        m_bloons.push_back(newBloon5);
        Basic* newBloon6 = new Basic(6, START_BLOON);
        m_bloons.push_back(newBloon6);
        cout << "A New Red Bloon Appears!" << endl;
        cout << "A New Blue Bloon Appears!" << endl;
        cout << "A New Green Bloon Has Appears!" << endl;
        cout << "A New Yellow Bloon Has Appears!" << endl;
        cout << "A New Pink Bloon Has Appears!" << endl;
        cout << "A New Black Bloon Has Appears!" << endl;
        for (int i = 0; i < op; i++) {
            Basic* newBloon6 = new Basic(6, START_BLOON);
            m_bloons.push_back(newBloon6);
            cout << "A New Black Bloon Has Appears!" << endl;
        }
    }
}
// Name: ResolveBattle()
// Description: Each monkey attacks the whole bloon vector.
//              For each pop, curMoney is increased.
// Preconditions: Monkeys and bloons exist
// Postconditions: Damage is dealt to bloons
void Game::ResolveBattle() {
    for (int i = 0; i < m_monkeys.size(); i++) {
        m_curMoney += m_monkeys[i]->Attack(m_bloons);
    }
}
// Name: RemovePopped()
// Description: Iterates through m_bloons and if health is <= 0, bloon is deallocated and
//              removed from m_bloons
//         HINT: m_bloons.erase(m_bloons.begin() + counter) will erase at location
// Preconditions: Monkeys and bloons exist
// Postconditions: Bloons are removed
void Game::RemovePopped() {
    for (int i = 0; i < m_bloons.size(); i++) {
        if (m_bloons[i]->GetHealth() < 1) {
            m_bloons.erase(m_bloons.begin() + i);
        }
    }
}
// Name: MoveBloons
// Description: For each bloon that still lives, it moves one location down the path
// Preconditions: Monkeys and bloons exist
// Postconditions: Bloons increment their location
void Game::MoveBloons() {
    for (int i = 0; i < m_bloons.size(); i++) {
        if (m_bloons[i]->GetHealth() > 0) {
            int loc = m_bloons[i]->GetLocation();
            m_bloons[i]->SetLocation(loc + 1);
        }
    }
    cout << "The bloons move along the path" << endl;
}
// Name: CheckPath
// Description: Iterates over m_bloons to see if location is equal to (or greater than)
//              PATH_LENGTH. If location is equal to PATH_LENGTH, causes damage to player.
//              Damage to player is one per health of bloon.
//              If 10 green bloons (health 3) hit player, player takes 30 damage
//              Bloons that hurt player are deallocated and erased from m_bloons
//              HINT: m_bloons.erase(m_bloons.begin() + counter) will erase at location
// Preconditions: Monkeys and bloons exist
// Postconditions: Bloons are removed
void Game::CheckPath() {
    int dmg = 0;
    for (int i = 0; i < m_bloons.size(); i++) {
        if (m_bloons[i]->GetLocation() >= PATH_LENGTH) {
            int num = m_bloons[i]->GetHealth();
            dmg += num;
            cout << "A Bloon made it to the end of the path and you took " << num << " damage." << endl;
            m_bloons.erase(m_bloons.begin() + i);
        }
    }
    m_curLife -= dmg;
}