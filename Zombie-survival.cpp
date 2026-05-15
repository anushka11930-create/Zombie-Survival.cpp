#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

class Player {
public:
    int health = 100;
    int score = 0;

    void attack(int &zombieHealth) {
        int damage = rand() % 30 + 10; // 10–40 damage
        zombieHealth -= damage;
        cout << "You hit zombie for " << damage << " damage!\n";
    }
};

class Zombie {
public:
    int health;

    Zombie() {
        health = rand() % 60 + 20; // 20–80 HP
    }

    void attack(Player &p) {
        int damage = rand() % 20 + 5;
        p.health -= damage;
        cout << "Zombie attacks you for " << damage << " damage!\n";
    }
};

int main() {
    srand(time(0));

    Player player;
    vector<Zombie> zombies;

    int wave = 1;

    cout << "Zombie Survival Game Started!\n";

    while (player.health > 0) {
        cout << "\n--- Wave " << wave << " ---\n";

        // Spawn zombies
        zombies.clear();
        int zombieCount = rand() % 3 + 1;
        for (int i = 0; i < zombieCount; i++) {
            zombies.push_back(Zombie());
        }

        // Fight zombies
        for (int i = 0; i < zombies.size(); i++) {
            cout << "\nZombie " << i + 1 << " appears! HP: " << zombies[i].health << "\n";

            while (zombies[i].health > 0 && player.health > 0) {
                cout << "\nYour HP: " << player.health
                     << " | Zombie HP: " << zombies[i].health << "\n";

                cout << "Choose action (1-Attack, 2-Run): ";
                int choice;
                cin >> choice;

                if (choice == 1) {
                    player.attack(zombies[i].health);

                    if (zombies[i].health > 0) {
                        zombies[i].attack(player);
                    }
                } 
                else {
                    cout << "You ran away!\n";
                    player.health -= 10;
                    cout << "You lost 10 health while escaping!\n";
                    break;
                }

                if (player.health <= 0) {
                    cout << "\n☠ You Died!\n";
                    return 0;
                }
            }

            if (zombies[i].health <= 0) {
                cout << "Zombie defeated!\n";
                player.score += 10;
            }
        }

        cout << "\nWave cleared! +20 health bonus\n";
        player.health += 20;
        player.score += 5;
        wave++;
    }

    cout << "\nGame Over!\n";
    cout << "Final Score: " << player.score << endl;

    return 0;
}