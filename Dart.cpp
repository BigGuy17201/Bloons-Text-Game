#include "Dart.h"
using namespace std;

// Name: Dart() - Default Constructor
	// Description: Creates a new Dart Monkey
	// Preconditions: None
	// Postconditions: Can create a Dart Monkey
Dart::Dart() {}
// Name: Dart(string type, int damage, int location)
// Description: Creates a new Dart Monkey
// Preconditions: None
// Postconditions: Can create a Dart Monkey
Dart::Dart(string type, int damage, int location) : Monkey(type, damage, location) {}
// Name: ~Dart - Virtual Destructor
// Description: Makes sure everything in child class is deallocated
// Preconditions: None
// Postconditions: Everything dynamically allocated is deallocated
Dart::~Dart() {

}
// Name: Attack
// Description: Iterates through all bloons. Hits first bloon in the same location as dart.
//              Returns total bloon health or damage (whichever is less) for earnings (money)
// Preconditions: Bloon must be in same location as Dart monkey
// Postconditions: Damages one bloon and returns earnings (total pops)
int Dart::Attack(vector<Bloon*> bloons) {
	int pops = 0;
	for (int i = 0; i < bloons.size(); i++) {
		if (bloons[i]->GetLocation() == (GetLocation() - 1) && bloons[i]->GetHealth() > 0) {
			cout << "The dart monkey throws a dart" << endl;
			pops += bloons[i]->Pop(GetDamage());
			return pops;
		}
	}
	return pops;
}