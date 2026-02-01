#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
#include <vector>
#include <limits>
#include <cstdlib>
#include <ctime>

void textWriter(std::string txt, int waitDur);

enum playerStates {
	spawn,
	sporenhain,
	DieJagdgründederKrone,
	Dryadenruh,
	Nebelgrund,
};

struct weapon {
	int damage;
};

struct enemy {
	std::string name;
	int health;
	int damage;
	double xp;

	void takeHealth(double damage) {
		health -= damage;
	}

	enemy(std::string name, int health, int damage, double xp)
		: name(name), health(health), damage(damage), xp(xp) {}
};

struct player_struct {

	playerStates playerState = playerStates::spawn;
	std::string name;
	int health = 5;
	int maxHealth = 5;
	int level = 1;
	double xp = 0;


	std::vector<weapon> weaponInv;
	weapon currentWeapon;

	void giveWeapon(int damage) {
		weapon newWeapon;
		newWeapon.damage = damage;
		weaponInv.push_back(newWeapon);
	}

	void takeHealth(int damage) {
		health -= damage;
	}
	void giveHealth(int heal) {
		health += heal;
	}
	void heal() {
		health = maxHealth;
	}
	void givelevel(double xpGet) {
		xp += xpGet;
		if (xp >= level) {
			textWriter("Ferne Stimme: Du bist jetzt level " + std::to_string(level) + "\n", 10);
			xp = 0;
			maxHealth += 1;
		}
		else {
			textWriter("Ferne Stimme: Du hast (" + std::to_string(xp) + ") von (" + std::to_string(level) + ") xp\n", 10);
		}
	}
};

void handleSpawn();
void writeBeginning(std::ifstream& script, player_struct& player);
void scriptReader(std::ifstream& script, int time);
void newLineSpammer(int count);
void teleportToNewRegion(player_struct& player);
void battle(const enemy* Enemys, player_struct* player);
void handleSporenHain(const enemy Enemys[3], player_struct* player);

int main() {

	srand(time(0));
	std::ifstream script("script.txt");


	player_struct player;
	player.playerState = playerStates::spawn;

	player.giveWeapon(1);
	player.currentWeapon = player.weaponInv[0];

	enemy Glühkäfer("Glühkäfer-Schwärme", 1, 1, 0.1);
	enemy Irrlichter("Irrlichter", 2, 1, 0.2);
	enemy Pilzkolos("Pilzkoloss", 3, 1, 0.4);

	enemy sporenhainEnemys[3] = { Glühkäfer, Pilzkolos, Irrlichter };


	while (true) {
		switch (player.playerState) {
			case 0:
				writeBeginning(script, player);
			break;
			case 1:
				handleSporenHain(sporenhainEnemys, &player);
			break;
		}
	}



	return 0;
}

void handleSpawn() {

}

void writeBeginning(std::ifstream& script, player_struct& player) {

	scriptReader(script, 10);
	std::cin >> player.name;
	scriptReader(script, 10);
	std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	newLineSpammer(100);
	scriptReader(script, 200);
	newLineSpammer(50);
	std::this_thread::sleep_for(std::chrono::milliseconds(1000));

	std::cout << "====================================\n";
	std::cout << "----Wilkommen im Wald Silvarûn----\n";
	std::cout << "====================================\n\n";
	textWriter("Ferne Stimme : Wo wird dich deine Reise wohl führen ? \n1.Sporenhain\n2.Die Jagdgründe der Krone\n3.Dryadenruh\n4.Nebelgrund\n", 10);

	player.giveWeapon(1);
	player.currentWeapon = player.weaponInv[0];

	teleportToNewRegion(player);
	

}

void textWriter(std::string txt, int waitDur) {

	for (char chars : txt) {
		std::cout << chars;
		std::this_thread::sleep_for(std::chrono::milliseconds(waitDur));
	}
}

void scriptReader(std::ifstream& script, int time) {
	std::string input;
	while (std::getline(script, input)) {
		if (input == "%") {
			break;
		}
		textWriter(input + "\n", time);
	}
}

void newLineSpammer(int count) {
	for (int i = 0; i < count; i++) {
		std::cout << "\n";
	}
}

void teleportToNewRegion(player_struct& player) {
	int destination;
	while (true) {
		std::cin >> destination;
		if (destination > 0 && destination < 5) {
			if (destination - 1 > player.playerState) {
				textWriter("Ferne Stimme: Zerstöre nicht meine Chance!!!....................sei der Waidmann mir dir", 10);
			}
			else if (destination - 1 == player.playerState) {
				textWriter("Ferne Stimme: Gute Wahl... enttäusche mich nicht", 10);
			}
			else if (destination == player.playerState) {
				textWriter("Ferne Stimme: Verharre hier nicht für immer!", 10);
			}
			else {
				textWriter("Ferne Stimme: So komme i... du hier nie raus!!!", 10);
			}
		}
		else {
			textWriter("Ferne Stimme: Vertrau mir und wähle einer meiner Optionen, sonst wirst du nicht lange überleben\n", 10);
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
		newLineSpammer(100);
		player.playerState = static_cast<playerStates>(destination);
		break;
	}
}

void handleSporenHain(const enemy Enemys[3], player_struct* player) {
	std::cout << "====================================\n";
	std::cout << "----Wilkommen in Sporenhain----\n";
	std::cout << "====================================\n\n";
	battle(Enemys, player);
}

void battle(const enemy* Enemys, player_struct* player) {


	int random = rand() % 101;
	int attacker;

	if (random <= 40) {
		attacker = 0;
	}
	else if (random <= 70) {
		attacker = 1;
	}
	else {
		attacker = 2;
	}
	enemy tempEnemy(Enemys[attacker].name, Enemys[attacker].health, Enemys[attacker].damage, Enemys[attacker].xp);

	textWriter("Ferne Stimme: Du triffst auf ein " + tempEnemy.name + "... töte es\n", 10);

	while (true) {
		textWriter("Ferne Stimme: Er hat " + std::to_string(tempEnemy.health) + " leben!\n", 10);
		textWriter("Ferne Stimme: Du greifst an und verursachtst " + std::to_string(player->currentWeapon.damage) + "\n", 10);
		tempEnemy.takeHealth(player->currentWeapon.damage);
		if (tempEnemy.health <= 0) {
			textWriter("Ferne Stimme: Der Gegner ist gefallen\n", 10);
			player->givelevel(tempEnemy.xp);
			player->heal();
			break;
		}
		else {
			textWriter("Ferne Stimme: " + tempEnemy.name + "fügt dir " + std::to_string(tempEnemy.damage) + " Schaden zu\n" ,10);
			textWriter("Ferne Stimme: Du hast nur noch " + std::to_string(player->health) + " Leben übrig\n", 10);
		}
	}
}