#include "Basic.h"
using namespace std;

// Name: Basic() - Default Constructor
	// Description: Creates a new Basic Bloon
	// Preconditions: None
	// Postconditions: Can create a Basic Bloon
Basic::Basic() : Bloon() {}
// Name: Basic(int health, int location)
// Description: Creates a new basic bloon with health at a specific location
// if health = 1, red, 2=blue, 3=green, 4=yellow, 5=pink, >=6=black
// Preconditions: None
// Postconditions: Can create a basic bloon
Basic::Basic(int health, int loc) : Bloon(health, loc) {
	switch (health)
	{
	case 1:
		m_color = "red";
		break;
	case 2:
		m_color = "blue";
		break;
	case 3:
		m_color = "green";
		break;
	case 4:
		m_color = "yellow";
		break;
	case 5:
		m_color = "pink";
		break;
	case 6:
		m_color = "black";
		break;
	default:
		cout << "Invalid Input" << endl;
		break;
	}
}
// Name: ~Basic - Virtual Destructor
// Description: Makes sure everything in child class is deallocated
// Preconditions: None
// Postconditions: Everything dynamically allocated is deallocated
Basic::~Basic() {
	
}
// Name: Pop
// Description: Changes the color of the bloon based on how many health it has left
// red = 1, blue = 2, green = 3, yellow = 4, pink = 5, black >=6
// Preconditions: None
// Postconditions: Returns number of pops that occurred
// Number of pops is the lesser of (health left of bloon) or (damage caused by monkey)
int Basic::Pop(int damage) {
	int pops = 0;
	if (m_color == "red") {
		m_color = "";
		cout << "The Red Bloon Pops" << endl;
		cout << "The bloon is now gone!" << endl;
		SetHealth(0);
		SetLocation(-1);
		pops++;
	}
	else if (m_color == "blue") {
		if (damage >= 2) {
			m_color = "";
			cout << "The Blue Bloon Pops" << endl;
			cout << "The bloon is now gone!" << endl;
			SetHealth(0);
			SetLocation(-1);
			pops += 2;
		}
		else {
			m_color = "red";
			cout << "The Blue Bloon Pops" << endl;
			cout << "The bloon is now Red!" << endl;
			SetHealth(1);
			pops++;
		}
	}
	else if (m_color == "green") {
		if (damage >= 3) {
			m_color = "";
			cout << "The Green Bloon Pops" << endl;
			cout << "The bloon is now gone!" << endl;
			SetHealth(0);
			SetLocation(-1);
			pops += 3;
		}
		else if (3 - damage == 2) {
			m_color = "blue";
			cout << "The Green Bloon Pops" << endl;
			cout << "The bloon is now Blue!" << endl;
			SetHealth(2);
			pops += 2;
		}
		else {
			m_color = "red";
			cout << "The Green Bloon Pops" << endl;
			cout << "The bloon is now Red!" << endl;
			SetHealth(1);
			pops++;
		}
	}
	else if (m_color == "yellow") {
		if (damage >= 4) {
			m_color = "";
			cout << "The Yellow Bloon Pops" << endl;
			cout << "The bloon is now gone!" << endl;
			SetHealth(0);
			SetLocation(-1);
			pops += 4;
		}
		else if (4 - damage == 3) {
			m_color = "green";
			cout << "The Yellow Bloon Pops" << endl;
			cout << "The bloon is now Green!" << endl;
			SetHealth(3);
			pops += 3;
		}
		else if (4 - damage == 2) {
			m_color = "blue";
			cout << "The Yellow Bloon Pops" << endl;
			cout << "The bloon is now Blue!" << endl;
			SetHealth(2);
			pops += 2;
		}
		else {
			m_color = "red";
			cout << "The Yellow Bloon Pops" << endl;
			cout << "The bloon is now Red!" << endl;
			SetHealth(1);
			pops++;
		}
	}
	else if (m_color == "pink") {
		if (damage >= 5) {
			m_color = "";
			cout << "The Pink Bloon Pops" << endl;
			cout << "The bloon is now gone!" << endl;
			SetHealth(0);
			SetLocation(-1);
			pops += 5;
		}
		else if (5 - damage == 4) {
			m_color = "yellow";
			cout << "The Pink Bloon Pops" << endl;
			cout << "The bloon is now Yellow!" << endl;
			SetHealth(4);
			pops += 4;
		}
		else if (5 - damage == 3) {
			m_color = "green";
			cout << "The Pink Bloon Pops" << endl;
			cout << "The bloon is now Green!" << endl;
			SetHealth(3);
			pops += 3;
		}
		else if (5 - damage == 2) {
			m_color = "blue";
			cout << "The Pink Bloon Pops" << endl;
			cout << "The bloon is now Blue!" << endl;
			SetHealth(2);
			pops += 2;
		}
		else {
			m_color = "red";
			cout << "The Pink Bloon Pops" << endl;
			cout << "The bloon is now Red!" << endl;
			SetHealth(1);
			pops++;
		}
	}
	else if (m_color == "black") {
		if (damage >= 6) {
			m_color = "";
			cout << "The Black Bloon Pops" << endl;
			cout << "The bloon is now gone!" << endl;
			SetHealth(0);
			SetLocation(-1);
			pops += 6;
		}
		else if (6 - damage == 5) {
			m_color = "pink";
			cout << "The Black Bloon Pops" << endl;
			cout << "The bloon is now Pink!" << endl;
			SetHealth(5);
			pops += 5;
		}
		else if (6 - damage == 4) {
			m_color = "yellow";
			cout << "The bloon is now Yellow!" << endl;
			SetHealth(4);
			pops += 4;
		}
		else if (6 - damage == 3) {
			m_color = "green";
			cout << "The Black Bloon Pops" << endl;
			cout << "The bloon is now Green!" << endl;
			SetHealth(3);
			pops += 3;
		}
		else if (6 - damage == 2) {
			m_color = "blue";
			cout << "The Black Bloon Pops" << endl;
			cout << "The bloon is now Blue!" << endl;
			SetHealth(2);
			pops += 2;
		}
		else {
			m_color = "red";
			cout << "The Black Bloon Pops" << endl;
			cout << "The bloon is now Red!" << endl;
			SetHealth(1);
			pops++;
		}
	}
	return pops;
}
// Name: GetColor()
  // Description: Returns the current color of a bloon
  // Preconditions: None
  // Postconditions: None
string Basic::GetColor() {
	return m_color;
}