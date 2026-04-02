#include "Boomerang.h"
using namespace std;

// Name: Boomerang() - Default Constructor
	// Description: Creates a new Boomerang Monkey
	// Preconditions: None
	// Postconditions: Can create a Boomerang Monkey
Boomerang::Boomerang() {}
// Name: Boomerang(string type, int damage, int location)
// Description: Creates a new Boomerang Monkey
// Preconditions: None
// Postconditions: Can create a Boomerang Monkey
Boomerang::Boomerang(string type, int damage, int location) : Monkey(type, damage, location) {}
// Name: ~Boomerang - Virtual Destructor
// Description: Makes sure everything in child class is deallocated
// Preconditions: None
// Postconditions: Everything dynamically allocated is deallocated
Boomerang::~Boomerang() {

}
// Name: Attack
// Description: Iterates through all bloons. For each bloon in the same location as boomerang,
//              hits each bloon twice (once out and once back)
//              Returns total bloon health or damage (whichever is less) for earnings (money)
// Preconditions: Bloons must be in same location as Boomerang Monkey
// Postconditions: Damages each bloon and returns earnings (total pops)
int Boomerang::Attack(vector<Bloon*> bloons) {
	int pops = 0;
	for (int i = 0; i < bloons.size(); i++) {
		if (bloons[i]->GetLocation() == (GetLocation() - 1) && bloons[i]->GetHealth() > 0) {
			cout << "The boomerang monkey throws a boomerang" << endl;
			pops += bloons[i]->Pop(GetDamage());
		}
	}
	if (bloons.size() > 0) {
		for (int x = bloons.size(); x > 0; x--) {
			if (bloons[x - 1]->GetLocation() == (GetLocation() - 1) && bloons[x-1]->GetHealth() > 0) {
				cout << "The boomerang monkey throws a boomerang" << endl;
				pops += bloons[x - 1]->Pop(GetDamage());
			}
		}
	}
	return pops;

}