#include <iostream>
#include <cstdlib>
#include <ctime>
#include <queue>
#include<windows.h>
#include <string>

#define RESET "\033[0m"
#define RED "\x1B[31m"
#define GREEN "\x1B[32m"
#define YELLOW "\x1B[33m"
#define BLUE "\x1B[34m"
#define MAGENTA "\x1B[35m"

using namespace std;

class Dice {
public:
    int roll() const {
        return rand() % 6 + 1;
    }
};

class Player {
public:
    string name;
    int position;
    const char* colorCode;

    Player(const string& name, const char* colorCode) : name(name), position(1), colorCode(colorCode) {}

    void move(int steps) {
        position += steps;
    }

    void setPosition(int pos) {
        position = pos;
    }

    int getPosition() const {
        return position;
    }

    string getName() const {
        return name;
    }

    const char* getColorCode() const {
        return colorCode;
    }
};

class Board {
public:
    void display(Player* player1, Player* player2) const {
        int pos1 = player1->getPosition();
        int pos2 = player2->getPosition();
        cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   *BOARD*   " << RESET << endl;
        cout << endl;
        cout << MAGENTA << "\t\t\t\t\t\t\t\t\t #~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#" << RESET << endl;

        for (int i = 10; i > 0; i--) {
            cout << "\t\t\t\t\t\t\t\t\t ";
            if (i % 2 == 0) {
                cout << MAGENTA << "~ " << RESET;
            } else if (i % 2 == 1) {
                cout << MAGENTA << "# " << RESET;
            }
            for (int j = 0; j < 10; j++) {
                int x = (i % 2 == 0) ? (i * 10) - j : ((i - 1) * 10) + j + 1;

                if (x == pos1 && x == pos2) {
                    cout << player1->getColorCode() << x << RESET << player2->getColorCode() << x << RESET << " ";
                } else if (x == pos1 && x != pos2) {
                    cout << player1->getColorCode() << x << RESET << " ";
                } else if (x == pos2 && x != pos1) {
                    cout << player2->getColorCode() << x << RESET << " ";
                } else if (x == 98 || x == 87 || x == 66 || x == 54 || x == 39 || x == 34 || x == 23 || x == 11) {
                    cout << RED << " ~" << RESET << " ";
                } else if (x == 79 || x == 57 || x == 49 || x == 43 || x == 21 || x == 19 || x == 13 || x == 5) {
                    cout << GREEN << " #" << RESET << " ";
                } else if (x >= 10) {
                    cout << x << " ";
                } else {
                    cout << "0" << x << " ";
                }
            }
            if (i % 2 == 0) {
                cout << MAGENTA << "~" << RESET;
            } else if (i % 2 == 1) {
                cout << MAGENTA << "#" << RESET;
            }
            cout << endl;
        }
        cout << MAGENTA << "\t\t\t\t\t\t\t\t\t #~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#" << RESET << endl;
    }

    int checkSnake(int pos) const {
        switch (pos) {
            case 11: cout << "Oh no! You hit a snake! Go back to position 6." << endl; return 6;
            case 23: cout << "Oh no! You hit a snake! Go back to position 9." << endl; return 9;
            case 34: cout << "Oh no! You hit a snake! Go back to position 2." << endl; return 2;
            case 39: cout << "Oh no! You hit a snake! Go back to position 6." << endl; return 6;
            case 54: cout << "Oh no! You hit a snake! Go back to position 14." << endl; return 14;
            case 66: cout << "Oh no! You hit a snake! Go back to position 56." << endl; return 56;
            case 87: cout << "Oh no! You hit a snake! Go back to position 40." << endl; return 40;
            case 98: cout << "Oh no! You hit a snake! Go back to position 29." << endl; return 29;
            default: return pos;
        }
    }

    int checkLadder(int pos) const {
        switch (pos) {
            case 5: cout << "Great! You climbed a ladder! Go up to position 24." << endl; return 24;
            case 13: cout << "Great! You climbed a ladder! Go up to position 32." << endl; return 32;
            case 19: cout << "Great! You climbed a ladder! Go up to position 45." << endl; return 45;
            case 21: cout << "Great! You climbed a ladder! Go up to position 82." << endl; return 82;
            case 43: cout << "Great! You climbed a ladder! Go up to position 77." << endl; return 77;
            case 49: cout << "Great! You climbed a ladder! Go up to position 91." << endl; return 91;
            case 57: cout << "Great! You climbed a ladder! Go up to position 87." << endl; return 87;
            case 79: cout << "Great! You climbed a ladder! Go up to position 99." << endl; return 99;
            default: return pos;
        }
    }
};

class Game {
public:
    Game(queue<Player*>& playersQueue) : playersQueue(playersQueue), board(), dice() {}

    void play() {
    while (!playersQueue.empty()) {
        Player* currentPlayer = playersQueue.front();
        playersQueue.pop();
        playerTurn(*currentPlayer);

        if (currentPlayer->getPosition() >= 100) {
            cout << "\t\t\t\t\t\t\t\t\t " << YELLOW << "<" << currentPlayer->getName() << " wins! ;)>" << RESET << endl;
            break; // End the game after the winner is found
        }

        playersQueue.push(currentPlayer);  // Enqueue the player back for the next turn

        // Add another check here to see if the other player has won after both have had their turn
        if (!playersQueue.empty() && playersQueue.front()->getPosition() >= 100) {
            cout << "\t\t\t\t\t\t\t\t\t " << YELLOW << "<" << playersQueue.front()->getName() << " wins! ;)>" << RESET << endl;
            break; // End the game after the second player wins
        }
    }
}


    

private:
    queue<Player*>& playersQueue;
    Board board;
    Dice dice;

    void playerTurn(Player& player) {
        cout << endl;
        cout << "\t\t\t\t\t\t\t\t\t  Press " << RED << "enter" << RESET << " to change turns:" << endl;
        cin.ignore();
        system("cls");
        cout << "   Note:" << RED << " RED denotes '~ (SNAKE)', " << GREEN << "GREEN denotes '# (LADDER)' ," << YELLOW << " YELLOW denotes 'Player 1'," << BLUE << " CYAN denotes 'PLAYER 2'" << endl;

        cout << MAGENTA << "" << RESET << endl;
        cout << "\t\t\t\t\t\t\t\t\t\t" << player.getColorCode() << "* " << player.getName() << "'s turn *" << RESET << endl;

        int roll = dice.roll();
        cout << "\t\t\t\t\t\t\t\t\t" << "  Dice rolled: " << roll << endl;
        displayDice(roll);

        int newPosition = player.getPosition() + roll;

        // Ensure player does not surpass the 100th square
        if (newPosition > 100) {
            newPosition = 100;
        }

        newPosition = board.checkSnake(newPosition);
        newPosition = board.checkLadder(newPosition);
        player.setPosition(newPosition);

        cout << "\t\t\t\t\t\t\t\t\t  " << player.getColorCode() << player.getName() << RESET << " is currently at Position: " << player.getColorCode() << player.getPosition() << RESET << endl << endl;
        board.display(playersQueue.front(), playersQueue.back());  // Display the board with all players
    }

    void displayDice(int roll) const {
        system("color A0");
        switch (roll) {
            case 1:
                cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |       |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |   @   |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |       |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                break;
            case 2:
                cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @     |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |       |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |     @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                break;
            case 3:
                cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @     |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |   @   |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |     @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                break;
            case 4:
                cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |       |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                break;
            case 5:
                cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |   @   |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                break;
            case 6:
                cout << MAGENTA << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   | @   @ |" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   +-------+" << endl;
                break;
        }
    }
};
// Function to display the welcome message
void displayWelcomeMessage() {
    system("color A0"); // Change console color at the beginning
    system("cls");
    cout << "\t\t\t\t\t\t\t\t\t**Welcome to Snakes and Ladders Game!**" << endl;
    cout << endl;
    cout << "\t\t\t\t\t\t\t\t\tDeveloped by:" << endl;
    cout << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t-------------" << endl;
    cout << "\t\t\t\t\t\t\t\t\t\tFatima-tu-zahra (030)" << endl;
    cout << "\t\t\t\t\t\t\t\t\t\tAmna Shafiq (020)" << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t-------------" << endl;
    cout << endl;
}

// Function to animate snake and ladder
void displayMovingSnakeAndLadder() {
    system("color A0"); // Change console color at the beginning
    const string snake = "\t\t\t\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~@";  // Snake body parts represented by "~"
    
    const int length = snake.length();  // Get the length of the snake line

    for (int i = 0; i < length; ++i) {
        system("cls");
        displayWelcomeMessage();
        
        // Display snake and ladder with offset i
        cout << string(i, ' ') << snake  << endl;
        
        Sleep(100); // Delay for animation
    }
    cout << endl;
    cout << endl;
}

int main() {
    srand(time(0)); // Initialize random seed
     displayMovingSnakeAndLadder();

    string player1Name, player2Name;

    // Ask user to input names for both players
    cout << "Enter name for Player 1: ";
    getline(cin, player1Name);
    cout << "Enter name for Player 2: ";
    getline(cin, player2Name);

    Player player1(player1Name, YELLOW);
    Player player2(player2Name, BLUE);

    queue<Player*> playersQueue;
    playersQueue.push(&player1);
    playersQueue.push(&player2);

    Game game(playersQueue);
    game.play();

    return 0;
}

