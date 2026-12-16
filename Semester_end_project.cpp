#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;



struct Ship {
    string name;
    char letter;
    int length;
    int cells[5][2];
    int hits;
};



Ship ships[5] = {
    { "Titanic", 'C', 5,{}, 0 },
    { "Cargo", 'B', 4,{}, 0 },
    { "Yacht", 'R', 3,{}, 0 },
    { "Titan", 'S', 3,{}, 0 },
    { "Mini", 'D', 2,{}, 0 }
};



Ship computerShips[5] = {
    { "Titanic", 'C', 5,{}, 0 },
    { "Cargo", 'B', 4,{}, 0 },
    { "Yacht", 'R', 3,{}, 0 },
    { "Titan", 'S', 3,{}, 0 },
    { "Mini", 'D', 2,{}, 0 }
};



char fleet[10][10];
char shots[10][10];
int shipNumber[10][10];
char computerFleet[10][10];
char computerShots[10][10];
int computerShipNumber[10][10];



bool playerSunk[5];
bool computerSunk[5];



int playerTurn = 0;
int difficulty = 2;
int targetRow = 0;
int targetCol = 0;



void setupBoard();
void setupComputerBoard();
void showBoards();
void showComputerShots();
void showComputerFleet();
bool putShip(int index, int row, int col, char direction);
bool putComputerShip(int index, int row, int col, char direction);
void putFleet();
bool readFleet();
void randomFleet();
void randomComputerFleet();
void playerShot();
void computerShot();
void demoShot();
bool tryCell(int row, int col);
bool isActiveHit(int row, int col);
bool findTarget();
void probabilityShot(int& bestRow, int& bestCol);
bool playerWon();
bool computerWon();
int totalShots(char grid[10][10]);
int totalHits(char grid[10][10]);
void statistics();
void save();
bool load();
void startGame();
void demoGame();
void game();
void instructions();
char getChoice();
int getNumber();



int main() 
{
    srand(time(0));
    char choice;
    cout << "======= BATTLESHIP GAME =======" << endl;
    while (true) {
        cout << endl;
        cout << "1. New Game" << endl;
        cout << "2. Load Game" << endl;
        cout << "3. Demo Game" << endl;
        cout << "4. Help" << endl;
        cout << "5. Quit" << endl;
        cout << "Enter choice: ";
        choice = getChoice();
        if (choice == '1') {
            startGame();
        }
        else if (choice == '2') {
            if (load()) {
                cout << "Game loaded successfully!" << endl;
                game();
            }
            else {
                cout << "Unable to load game!" << endl;
            }
        }
        else if (choice == '3') {
            demoGame();
        }
        else if (choice == '4') {
            instructions();
        }
        else if (choice == '5') {
            cout << "Thank you for playing!" << endl;
            break;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}



char getChoice() 
{
    string input;
    if (!(cin >> input))
        exit(0);
    if (input.length() != 1)
        return '?';
    return input[0];
}



int getNumber() 
{
    string input;
    if (!(cin >> input))
        exit(0);
    if (input.length() == 0 || input.length() > 2)
        return -1;
    for (int i = 0; i < (int)input.length(); i++) {
        if (input[i] < '0' || input[i] > '9')
            return -1;
    }
    int number = 0;
    for (int i = 0; i < (int)input.length(); i++) {
        number = number * 10 + (input[i] - '0');
    }
    return number;
}



void setupBoard() 
{
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            fleet[i][j] = '.';
            shots[i][j] = '.';
            shipNumber[i][j] = -1;
        }
    }
    for (int i = 0; i < 5; i++) {
        ships[i].hits = 0;
        playerSunk[i] = false;
    }
}



void setupComputerBoard() 
{
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            computerFleet[i][j] = '.';
            computerShots[i][j] = '.';
            computerShipNumber[i][j] = -1;
        }
    }
    for (int i = 0; i < 5; i++) {
        computerShips[i].hits = 0;
        computerSunk[i] = false;
    }
}



void startGame() 
{
    setupBoard();
    setupComputerBoard();
    playerTurn = 0;
    while (true) {
        cout << endl;
        cout << "======= SELECT DIFFICULTY =======" << endl;
        cout << "1. Easy random shots" << endl;
        cout << "2. Medium hunt and target" << endl;
        cout << "3. Hard probability search" << endl;
        cout << "Enter difficulty 1-3: ";
        char level = getChoice();
        if (level == '1') {
            difficulty = 1;
            cout << "Difficulty set to EASY." << endl;
            break;
        }
        else if (level == '2') {
            difficulty = 2;
            cout << "Difficulty set to MEDIUM." << endl;
            break;
        }
        else if (level == '3') {
            difficulty = 3;
            cout << "Difficulty set to HARD." << endl;
            break;
        }
        else {
            cout << "Invalid choice! Enter 1, 2, or 3." << endl;
        }
    }
    while (true) {
        cout << endl;
        cout << "======= NEW GAME =======" << endl;
        cout << "1. Manual placement" << endl;
        cout << "2. Random placement" << endl;
        cout << "3. Load fleet from file" << endl;
        cout << "Enter choice: ";
        char choice = getChoice();
        if (choice == '1') {
            putFleet();
            break;
        }
        else if (choice == '2') {
            randomFleet();
            break;
        }
        else if (choice == '3') {
            if (readFleet()) {
                break;
            }
            else {
                setupBoard();
                cout << "Choose another placement option." << endl;
            }
        }
        else {
            cout << "Invalid choice! Enter 1, 2, or 3." << endl;
        }
    }
    randomComputerFleet();
    cout << endl << "Fleet placed successfully!" << endl;
    game();
}



void demoGame() 
{
    setupBoard();
    setupComputerBoard();
    randomFleet();
    randomComputerFleet();
    playerTurn = 0;
    difficulty = 3;
    cout << endl << "======= DEMO GAME STARTED =======" << endl;
    while (!playerWon() && !computerWon()) {
        showBoards();
        if (playerTurn == 0) {
            demoShot();
            if (playerWon())
                break;
            playerTurn = 1;
        }
        else {
            computerShot();
            if (computerWon())
                break;
            playerTurn = 0;
        }
        cout << endl << "Press N for next turn or Q to stop demo: ";
        char step = getChoice();
        if (step == 'Q' || step == 'q') {
            cout << "Demo stopped." << endl;
            return;
        }
    }
    cout << endl;
    if (playerWon())
        cout << "DEMO PLAYER WINS!" << endl;
    else
        cout << "COMPUTER WINS!" << endl;
    showComputerFleet();
    statistics();
}



void game() 
{
    bool restart = false;
    while (!playerWon() && !computerWon()) {
        showBoards();
        if (playerTurn == 0) {
            int before = totalShots(shots);
            playerShot();
            if (totalShots(shots) == before)
                continue;
            if (playerWon())
                break;
            playerTurn = 1;
        }
        else {
            computerShot();
            if (computerWon())
                break;
            playerTurn = 0;
            while (true) {
                cout << endl;
                cout << "[C] Continue  |  [S] Save Game  |  [R] Restart Game" << endl;
                cout << "Enter choice: ";
                char turnChoice = getChoice();
                if (turnChoice == 'C' || turnChoice == 'c') {
                    break;
                }
                else if (turnChoice == 'S' || turnChoice == 's') {
                    save();
                    break;
                }
                else if (turnChoice == 'R' || turnChoice == 'r') {
                    cout << "Restarting game..." << endl;
                    restart = true;
                    break;
                }
                else {
                    cout << "Invalid choice! Enter C, S, or R." << endl;
                }
            }
        }
        if (restart)
            break;
    }
    if (restart) {
        startGame();
        return;
    }
    cout << endl;
    if (playerWon())
        cout << "CONGRATULATIONS! YOU WIN!" << endl;
    else
        cout << "COMPUTER WINS!" << endl;
    showComputerFleet();
    statistics();
    while (true) 
    {
        cout << endl;
        cout << "Do you want to play again? Y/N: ";
        char again = getChoice();
        if (again == 'Y' || again == 'y') {
            startGame();
            break;
        }
        else if (again == 'N' || again == 'n') {
            break;
        }
        else {
            cout << "Invalid choice! Enter Y or N." << endl;
        }
    }
}



void showBoards() 
{
    cout << endl;
    cout << "         YOUR FLEET                 ";
    cout << "SHOTS FIRED" << endl;
    cout << "    ";
    for (int j = 1; j <= 10; j++)
        cout << j << " ";
    cout << "         ";
    for (int j = 1; j <= 10; j++)
        cout << j << " ";
    cout << endl;
    for (int i = 0; i < 10; i++) {
        cout << char('A' + i) << "  ";
        for (int j = 0; j < 10; j++)
            cout << fleet[i][j] << " ";
        cout << "       " << char('A' + i) << "  ";
        for (int j = 0; j < 10; j++)
            cout << shots[i][j] << " ";
        cout << endl;
    }
    cout << endl << "Ship Letters:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << ships[i].letter << " = " << ships[i].name << " (" << ships[i].length << ")" << endl;
    }
    cout << ". = Empty, X = Hit, O = Miss" << endl;
    showComputerShots();
}



void showComputerShots() 
{
    cout << endl << "       COMPUTER SHOTS AT YOUR FLEET" << endl;
    cout << "   ";
    for (int j = 1; j <= 10; j++)
        cout << j << " ";
    cout << endl;
    for (int i = 0; i < 10; i++) {
        cout << char('A' + i) << "  ";
        for (int j = 0; j < 10; j++)
            cout << computerShots[i][j] << " ";
        cout << endl;
    }
}



void showComputerFleet() 
{
    cout << endl << "======= COMPUTER FLEET =======" << endl;
    cout << "   ";
    for (int j = 1; j <= 10; j++)
        cout << j << " ";
    cout << endl;
    for (int i = 0; i < 10; i++) {
        cout << char('A' + i) << "  ";
        for (int j = 0; j < 10; j++)
            cout << computerFleet[i][j] << " ";
        cout << endl;
    }
}



bool putShip(int index, int row, int col, char direction) 
{
    int length = ships[index].length;
    if (direction != 'H' && direction != 'V')
        return false;
    if (row < 0 || row >= 10 || col < 0 || col >= 10)
        return false;
    if (direction == 'H' && col + length > 10)
        return false;
    if (direction == 'V' && row + length > 10)
        return false;
    for (int i = 0; i < length; i++) {
        int r = row;
        int c = col;
        if (direction == 'H')
            c = col + i;
        else
            r = row + i;
        if (fleet[r][c] != '.')
            return false;
    }
    for (int i = 0; i < length; i++) {
        int r = row;
        int c = col;
        if (direction == 'H')
            c = col + i;
        else
            r = row + i;
        fleet[r][c] = ships[index].letter;
        shipNumber[r][c] = index;
        ships[index].cells[i][0] = r;
        ships[index].cells[i][1] = c;
    }
    return true;
}



bool putComputerShip(int index, int row, int col, char direction) 
{
    int length = computerShips[index].length;
    if (direction != 'H' && direction != 'V')
        return false;
    if (row < 0 || row >= 10 || col < 0 || col >= 10)
        return false;
    if (direction == 'H' && col + length > 10)
        return false;
    if (direction == 'V' && row + length > 10)
        return false;
    for (int i = 0; i < length; i++) {
        int r = row;
        int c = col;
        if (direction == 'H')
            c = col + i;
        else
            r = row + i;
        if (computerFleet[r][c] != '.')
            return false;
    }
    for (int i = 0; i < length; i++) {
        int r = row;
        int c = col;
        if (direction == 'H')
            c = col + i;
        else
            r = row + i;
        computerFleet[r][c] = computerShips[index].letter;
        computerShipNumber[r][c] = index;
        computerShips[index].cells[i][0] = r;
        computerShips[index].cells[i][1] = c;
    }
    return true;
}



void putFleet() {
    cout << endl << "======= SHIP PLACEMENT =======" << endl;
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            cout << endl << "Ship: " << ships[i].name;
            cout << " (Length: " << ships[i].length << ")" << endl;
            cout << "Enter starting row A-J: ";
            char rowLetter = getChoice();
            if (rowLetter >= 'a' && rowLetter <= 'j')
                rowLetter = rowLetter - 32;
            cout << "Enter starting column 1-10: ";
            int col = getNumber();
            cout << "Enter direction H/V: ";
            char direction = getChoice();
            if (direction == 'h')
                direction = 'H';
            if (direction == 'v')
                direction = 'V';
            int row = rowLetter - 'A';
            if (putShip(i, row, col - 1, direction)) {
                cout << "Ship placed successfully!" << endl;
                placed = true;
            }
            else {
                cout << "Invalid position! Try again." << endl;
            }
        }
    }
}



bool readFleet() 
{
    ifstream file("fleet.txt");
    if (!file) {
        cout << "File not found!" << endl;
        return false;
    }
    for (int i = 0; i < 5; i++) {
        string rowStr;
        string colStr;
        string dirStr;
        if (!(file >> rowStr >> colStr >> dirStr)) {
            cout << "Invalid file data!" << endl;
            return false;
        }
        if (rowStr.length() != 1 || dirStr.length() != 1) {
            cout << "Invalid file format!" << endl;
            return false;
        }
        char rowLetter = rowStr[0];
        if (rowLetter >= 'a' && rowLetter <= 'j')
            rowLetter = rowLetter - 32;
        char direction = dirStr[0];
        if (direction == 'h')
            direction = 'H';
        if (direction == 'v')
            direction = 'V';
        if (colStr.length() == 0 || colStr.length() > 2) {
            cout << "Invalid column in file!" << endl;
            return false;
        }
        int col = 0;
        for (int k = 0; k < (int)colStr.length(); k++) {
            if (colStr[k] < '0' || colStr[k] > '9') {
                cout << "Invalid column in file!" << endl;
                return false;
            }
            col = col * 10 + (colStr[k] - '0');
        }
        int row = rowLetter - 'A';
        if (!putShip(i, row, col - 1, direction)) {
            cout << "Invalid fleet position in file!" << endl;
            return false;
        }
    }
    string extra;
    if (file >> extra) {
        cout << "Extra data found in fleet file!" << endl;
        return false;
    }
    file.close();
    cout << "Fleet loaded from file successfully" << endl;
    return true;
}



void randomFleet() 
{
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            int row = rand() % 10;
            int col = rand() % 10;
            char direction = 'H';
            if (rand() % 2 == 1)
                direction = 'V';
            placed = putShip(i, row, col, direction);
        }
    }
}



void randomComputerFleet() {
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            int row = rand() % 10;
            int col = rand() % 10;
            char direction = 'H';
            if (rand() % 2 == 1)
                direction = 'V';
            placed = putComputerShip(i, row, col, direction);
        }
    }
}



void playerShot() 
{
    cout << endl << "======= YOUR TURN =======" << endl;
    cout << "Enter row A-J: ";
    char rowLetter = getChoice();
    if (rowLetter >= 'a' && rowLetter <= 'j')
        rowLetter = rowLetter - 32;
    cout << "Enter column 1-10: ";
    int col = getNumber();
    int row = rowLetter - 'A';
    col = col - 1;
    if (row < 0 || row >= 10 || col < 0 || col >= 10) {
        cout << "Invalid coordinate!" << endl;
        return;
    }
    if (shots[row][col] != '.') {
        cout << "You already fired at this position!" << endl;
        return;
    }
    int index = computerShipNumber[row][col];
    if (index == -1) {
        shots[row][col] = 'O';
        cout << "Miss!" << endl;
    }
    else {
        shots[row][col] = 'X';
        computerShips[index].hits++;
        cout << "Hit! You hit the " << computerShips[index].name << "!" << endl;
        if (computerShips[index].hits == computerShips[index].length) {
            computerSunk[index] = true;
            cout << "You sunk the " << computerShips[index].name << "!" << endl;
        }
    }
}



void demoShot() 
{
    int row;
    int col;
    cout << endl << "======= DEMO PLAYER TURN =======" << endl;
    do {
        row = rand() % 10;
        col = rand() % 10;
    } while (shots[row][col] != '.');
    cout << "Demo player fired at " << char('A' + row) << " " << col + 1 << endl;
    int index = computerShipNumber[row][col];
    if (index == -1) {
        shots[row][col] = 'O';
        cout << "Demo player missed!" << endl;
    }
    else {
        shots[row][col] = 'X';
        computerShips[index].hits++;
        cout << "Demo player hit the " << computerShips[index].name << "!" << endl;
        if (computerShips[index].hits == computerShips[index].length) {
            computerSunk[index] = true;
            cout << "Demo player sunk the " << computerShips[index].name << "!" << endl;
        }
    }
}



bool tryCell(int row, int col) {
    if (row < 0 || row >= 10 || col < 0 || col >= 10)
        return false;
    if (computerShots[row][col] != '.')
        return false;
    targetRow = row;
    targetCol = col;
    return true;
}



bool isActiveHit(int row, int col) 
{
    if (row < 0 || row >= 10 || col < 0 || col >= 10)
        return false;
    if (computerShots[row][col] != 'X')
        return false;
    int s = shipNumber[row][col];
    if (s != -1 && playerSunk[s])
        return false;
    return true;
}



bool findTarget() 
{
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (!isActiveHit(i, j))
                    continue;
                bool horizontal = isActiveHit(i, j - 1) || isActiveHit(i, j + 1);
                bool vertical = isActiveHit(i - 1, j) || isActiveHit(i + 1, j);
                if (pass == 0 && horizontal) {
                    if (tryCell(i, j - 1))
                        return true;
                    if (tryCell(i, j + 1))
                        return true;
                }
                if (pass == 0 && vertical) {
                    if (tryCell(i - 1, j))
                        return true;
                    if (tryCell(i + 1, j))
                        return true;
                }
                if (pass == 1) {
                    if (tryCell(i - 1, j))
                        return true;
                    if (tryCell(i + 1, j))
                        return true;
                    if (tryCell(i, j - 1))
                        return true;
                    if (tryCell(i, j + 1))
                        return true;
                }
            }
        }
    }
    return false;
}



void probabilityShot(int& bestRow, int& bestCol) {
    int score[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            score[i][j] = 0;
        }
    }
    for (int s = 0; s < 5; s++) {
        if (playerSunk[s])
            continue;
        int len = ships[s].length;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j <= 10 - len; j++) {
                bool valid = true;
                for (int k = 0; k < len; k++) {
                    if (computerShots[i][j + k] != '.') {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    for (int k = 0; k < len; k++) {
                        score[i][j + k]++;
                    }
                }
            }
        }
        for (int i = 0; i <= 10 - len; i++) {
            for (int j = 0; j < 10; j++) {
                bool valid = true;
                for (int k = 0; k < len; k++) {
                    if (computerShots[i + k][j] != '.') {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    for (int k = 0; k < len; k++) {
                        score[i + k][j]++;
                    }
                }
            }
        }
    }
    int maxScore = -1;
    bestRow = 0;
    bestCol = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (computerShots[i][j] == '.' && score[i][j] > maxScore) {
                maxScore = score[i][j];
                bestRow = i;
                bestCol = j;
            }
        }
    }
}



void computerShot() {
    int row;
    int col;
    cout << endl << "======= COMPUTER TURN =======" << endl;
    if (difficulty >= 2 && findTarget()) {
        row = targetRow;
        col = targetCol;
    }
    else if (difficulty == 3) {
        probabilityShot(row, col);
    }
    else {
        do {
            row = rand() % 10;
            col = rand() % 10;
        } while (computerShots[row][col] != '.');
    }
    cout << "Computer fired at " << char('A' + row) << " " << col + 1 << endl;
    int index = shipNumber[row][col];
    if (index == -1) {
        computerShots[row][col] = 'O';
        cout << "Computer missed!" << endl;
    }
    else {
        computerShots[row][col] = 'X';
        ships[index].hits++;
        cout << "Computer hit your " << ships[index].name << "!" << endl;
        if (ships[index].hits == ships[index].length) {
            playerSunk[index] = true;
            cout << "Computer sunk your " << ships[index].name << "!" << endl;
        }
    }
}



bool playerWon() 
{
    for (int i = 0; i < 5; i++) {
        if (!computerSunk[i])
            return false;
    }
    return true;
}



bool computerWon() 
{
    for (int i = 0; i < 5; i++) {
        if (!playerSunk[i])
            return false;
    }
    return true;
}



int totalShots(char grid[10][10]) {
    int count = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == 'X' || grid[i][j] == 'O')
                count++;
        }
    }
    return count;
}



int totalHits(char grid[10][10]) 
{
    int count = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == 'X')
                count++;
        }
    }
    return count;
}



void statistics() 
{
    int playerShots = totalShots(shots);
    int playerHits = totalHits(shots);
    int compShots = totalShots(computerShots);
    int compHits = totalHits(computerShots);
    double playerAccuracy = 0;
    double compAccuracy = 0;
    if (playerShots > 0)
        playerAccuracy = playerHits * 100.0 / playerShots;
    if (compShots > 0)
        compAccuracy = compHits * 100.0 / compShots;
    cout << endl << "======= GAME STATISTICS =======" << endl;
    cout << endl << "PLAYER:" << endl;
    cout << "Shots: " << playerShots << endl;
    cout << "Hits: " << playerHits << endl;
    cout << "Accuracy: " << playerAccuracy << "%" << endl;
    cout << endl << "COMPUTER:" << endl;
    cout << "Shots: " << compShots << endl;
    cout << "Hits: " << compHits << endl;
    cout << "Accuracy: " << compAccuracy << "%" << endl;
}



void save() 
{
    ofstream file("savegame.txt");
    if (!file) {
        cout << "Unable to save game!" << endl;
        return;
    }
    file << "BATTLESHIP" << endl;
    file << playerTurn << endl;
    file << difficulty << endl;
    for (int i = 0; i < 5; i++) {
        int row = ships[i].cells[0][0];
        int col = ships[i].cells[0][1];
        char direction = 'H';
        if (ships[i].cells[1][0] != row)
            direction = 'V';
        file << row << " " << col << " " << direction << endl;
    }
    for (int i = 0; i < 5; i++) {
        int row = computerShips[i].cells[0][0];
        int col = computerShips[i].cells[0][1];
        char direction = 'H';
        if (computerShips[i].cells[1][0] != row)
            direction = 'V';
        file << row << " " << col << " " << direction << endl;
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++)
            file << shots[i][j];
        file << endl;
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++)
            file << computerShots[i][j];
        file << endl;
    }
    file.close();
    cout << "Game saved successfully!" << endl;
}



bool load() 
{
    ifstream file("savegame.txt");
    if (!file)
        return false;
    string word;
    if (!(file >> word) || word != "BATTLESHIP")
        return false;
    int savedTurn;
    int savedDifficulty;
    if (!(file >> savedTurn))
        return false;
    if (savedTurn != 0 && savedTurn != 1)
        return false;
    if (!(file >> savedDifficulty))
        return false;
    if (savedDifficulty < 1 || savedDifficulty > 3)
        return false;
    setupBoard();
    setupComputerBoard();
    int row;
    int col;
    char direction;
    for (int i = 0; i < 5; i++) {
        if (!(file >> row >> col >> direction))
            return false;
        if (!putShip(i, row, col, direction))
            return false;
    }
    for (int i = 0; i < 5; i++) {
        if (!(file >> row >> col >> direction))
            return false;
        if (!putComputerShip(i, row, col, direction))
            return false;
    }
    for (int i = 0; i < 10; i++) {
        string line;
        if (!(file >> line) || line.length() != 10)
            return false;
        for (int j = 0; j < 10; j++) {
            shots[i][j] = line[j];
            if (shots[i][j] != '.' && shots[i][j] != 'X' && shots[i][j] != 'O')
                return false;
            if (shots[i][j] == 'X' && computerShipNumber[i][j] == -1)
                return false;
            if (shots[i][j] == 'O' && computerShipNumber[i][j] != -1)
                return false;
        }
    }
    for (int i = 0; i < 10; i++) {
        string line;
        if (!(file >> line) || line.length() != 10)
            return false;
        for (int j = 0; j < 10; j++) {
            computerShots[i][j] = line[j];
            if (computerShots[i][j] != '.' && computerShots[i][j] != 'X' && computerShots[i][j] != 'O')
                return false;
            if (computerShots[i][j] == 'X' && shipNumber[i][j] == -1)
                return false;
            if (computerShots[i][j] == 'O' && shipNumber[i][j] != -1)
                return false;
        }
    }
    string extra;
    if (file >> extra)
        return false;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (shots[i][j] == 'X') {
                int index = computerShipNumber[i][j];
                computerShips[index].hits++;
                if (computerShips[index].hits == computerShips[index].length)
                    computerSunk[index] = true;
            }
            if (computerShots[i][j] == 'X') {
                int index = shipNumber[i][j];
                ships[index].hits++;
                if (ships[index].hits == ships[index].length)
                    playerSunk[index] = true;
            }
        }
    }
    if (playerWon() || computerWon())
        return false;
    playerTurn = savedTurn;
    difficulty = savedDifficulty;
    file.close();
    return true;
}



void instructions() 
{
    cout << endl << "======= BATTLESHIP INSTRUCTIONS =======" << endl;
    cout << endl << "1. OBJECTIVE:" << endl;
    cout << "   Sink all 5 of the computer's hidden ships before it sinks yours." << endl;
    cout << endl << "2. FLEET SHIPS:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "   - " << ships[i].name << " (" << ships[i].letter << "): "
            << ships[i].length << " cells" << endl;
    }
    cout << endl << "3. HOW TO PLAY:" << endl;
    cout << "   - Place your ships manually, randomly, or from 'fleet.txt'." << endl;
    cout << "   - On your turn, enter a row letter (A-J) and column number (1-10)." << endl;
    cout << endl << "4. BOARD SYMBOLS:" << endl;
    cout << "   - . = Empty water" << endl;
    cout << "   - X = Hit" << endl;
    cout << "   - O = Miss" << endl;
    cout << endl << "5. DIFFICULTY LEVELS:" << endl;
    cout << "   - Easy: Computer shoots randomly." << endl;
    cout << "   - Medium: Computer uses hunt and target mode." << endl;
    cout << "   - Hard: Computer uses probability search and target mode." << endl;
    cout << endl << "6. CONTROLS:" << endl;
    cout << "   - After each round press 'C' to continue, 'S' to save, or 'R' to restart." << endl;
}