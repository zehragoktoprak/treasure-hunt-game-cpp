
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <fstream>
using namespace std;

// Name: Zehra Goktoprak
// Course: Object Oriented Programming
// Project: Treasure Hunt Game

class Position
{
private:
    int row;
    int col;

public:
    Position(int r = 0, int c = 0){
        row = r ;
        col = c ;
    }
    int getRow() const {
        return row ;
    }
    int getCol() const {
        return col ;
    }
    bool operator==(const Position& p) const {
        return row == p.row && col == p.col ;
    } 
};

class GameObject{
    protected:
        Position position;
    public:
          GameObject(const Position& p = Position())
              : position(p){

              }
          Position getPosition() const {
            return position;
          }
        virtual char getSymbol() const = 0;
        virtual ~GameObject(){

        }
};

class Player : public GameObject {
private:
    string name;
    int health;
    int score;
    int moves;
public:
    Player(string n = "Player")
    : GameObject(Position(0,0)),
    name(n),
    health(100),
    score(0),
    moves(0){}
    void move(const Position& direction ){
        int nerRow = position.getRow() + direction.getRow();
        int newCol = position.getCol() + direction.getCol();
        position = Position(nerRow, newCol);
        moves++;
    }
    void addScore(int value){
        score += value;
    }
    void takeDamage(int damage){
        health -= damage;
        if(health < 0){
            health = 0;
        }
    }
    int getHealth() const {
        return health;
    }
    int getScore() const {
        return score;
    }
    int getMoves() const {
        return moves;
    }
    char getSymbol() const override {
        return 'P';
    }
    friend ostream& operator<<(ostream& out, const Player& p) {
        out << " Health: " << p.health
            << " Score: " << p.score
            << " Moves: " << p.moves << "/50";
            return out;
    }

};
class Enemy : public GameObject {
    private:
        int damage;
        bool active;
    public:
        Enemy(const Position& p = Position())
        : GameObject(p),
        damage(25),
        active(true){

        }
        bool isActive() const {
            return active;
        }
        void attack(Player& player) {
            if (active){
                player.takeDamage(damage);
                active = false;
            }
        }
        char getSymbol() const override {
            return 'E';
        }
};

class Treasure : public GameObject {
    private:
        int value;
        bool collected;
    public:
        Treasure(const Position& p = Position())
        : GameObject(p),
        value(20),
        collected(false){

        }
    bool isCollected() const {
        return collected;
    }
    void collect(Player& player){
        if(!collected){
            player.addScore(value);
            collected=true;
        }
    }
    char getSymbol() const override {
        return 'T';
    }
};

void initializeBoard( char board[10][10]){
    for(int i=0; i<10; i++){
        for(int j=0; j<10; j++){
            board[i][j] = '.';
        }
    }
}

void displayBoard( const char board[10][10]){
    for(int i=0; i<10; i++){
        for(int j=0; j<10; j++){
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

Position getDirection(char key){
    switch(key){

    case 'W':
    case 'w':
         return Position(-1,0);
    case 'S':
    case 's':
         return Position(1,0);
    case 'A':
    case 'a':
         return Position(0,-1);
    case 'D':
    case 'd':
         return Position(0,1);
    default:
        return Position(0,0);
    }
}

bool isValidMove( const Position& target, const char board[10][10]){
    int row = target.getRow();
    int col = target.getCol();

    if ( row < 0 || row >= 10 || col < 0 || col >= 10){
        return false ;
    }
    if ( board[row][col] == '#'){
        return false;
    }
    return true;
}

Position randomPosition(){
    int row = rand() % 10;
    int col = rand() % 10;

    return Position(row, col);
}

Position getEmptyPosition( const char board[10][10]){
    Position p;
    do {
        p = randomPosition();
    }while ( board[p.getRow()][p.getCol()] != '.');

    return p;
}

void initializeObjects(char board[10][10], Enemy enemies[5], Treasure treatsures[5], Position obstacles[10]){
    board[0][0] = 'P' ;
    board[9][9] = 'X' ;

    for (int i=0; i<5; i++){
        Position p = getEmptyPosition(board);
        treatsures[i] = Treasure(p);
        board[p.getRow()][p.getCol()] = 'T';
    }

    for (int i=0; i<5; i++){
        Position p = getEmptyPosition(board);
        enemies[i] = Enemy(p);
        board[p.getRow()][p.getCol()] = 'E';
    }

    for (int i=0; i<10; i++){
        Position p = getEmptyPosition(board);
        obstacles[i] = p;
        board[p.getRow()][p.getCol()] = '#';
    }
}

int shortestPath(const char board[10][10],
                 const Position& start,
                 const Position& target)
{
    int distance[10][10];

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            distance[i][j] = -1;
        }
    }

    queue<Position> q;

    q.push(start);

    distance[start.getRow()][start.getCol()] = 0;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!q.empty())
    {
        Position current = q.front();
        q.pop();

        int row = current.getRow();
        int col = current.getCol();

        if (current == target)
        {
            return distance[row][col];
        }

        for (int i = 0; i < 4; i++)
        {
            int newRow = row + dr[i];
            int newCol = col + dc[i];

            Position next(newRow, newCol);

            if (isValidMove(next, board))
            {
                if (board[newRow][newCol] != 'E' &&
                    distance[newRow][newCol] == -1)
                {
                    distance[newRow][newCol] =
                        distance[row][col] + 1;

                    q.push(next);
                }
            }
        }
    }

    return -1;
}

bool isWinnable(const char board[10][10],
                const Treasure treasures[5])
{
    Position current(0, 0);

    int totalMoves = 0;

    for (int i = 0; i < 5; i++)
    {
        Position target = treasures[i].getPosition();

        int steps = shortestPath(board, current, target);

        if (steps == -1)
        {
            return false;
        }

        totalMoves += steps;

        current = target;
    }

    int exitSteps = shortestPath(
        board, current, Position(9, 9)
    );

    if (exitSteps == -1)
    {
        return false;
    }

    totalMoves += exitSteps;

    return totalMoves <= 50;
}

void checkCollisions(Player& player,
                     Enemy enemies[5],
                     Treasure treasures[5])
{
    Position current = player.getPosition();

    for (int i = 0; i < 5; i++)
    {
        if (enemies[i].isActive() &&
            current == enemies[i].getPosition())
        {
            enemies[i].attack(player);
            cout << "Enemy attack! -25 health" << endl;
        }
    }

    for (int i = 0; i < 5; i++)
    {
        if (!treasures[i].isCollected() &&
            current == treasures[i].getPosition())
        {
            treasures[i].collect(player);
            cout << "Treasure collected! +20 points" << endl;
        }
    }
}

void updateBoard(char board[10][10],
                 const Player& player,
                 const Enemy enemies[5],
                 const Treasure treasures[5],
                 const Position obstacles[10])
{
    initializeBoard(board);

    board[9][9] = 'X';

    for (int i = 0; i < 10; i++)
    {
        Position p = obstacles[i];

        board[p.getRow()][p.getCol()] = '#';
    }

    for (int i = 0; i < 5; i++)
    {
        if (enemies[i].isActive())
        {
            Position p = enemies[i].getPosition();

            board[p.getRow()][p.getCol()] =
                enemies[i].getSymbol();
        }
    }

    for (int i = 0; i < 5; i++)
    {
        if (!treasures[i].isCollected())
        {
            Position p = treasures[i].getPosition();

            board[p.getRow()][p.getCol()] =
                treasures[i].getSymbol();
        }
    }

    Position p = player.getPosition();

    board[p.getRow()][p.getCol()] =
        player.getSymbol();
}

bool checkWin(const Player& player)
{
    return player.getHealth() > 0 &&
           player.getScore() == 100 &&
           player.getPosition() == Position(9, 9) &&
           player.getMoves() <= 50;
}

bool checkLose(const Player& player)
{
    return player.getHealth() <= 0 ||
           player.getMoves() >= 50;
}

void saveScore(const Player& player)
{
    ofstream file("scores.txt", ios::app);

    if (!file)
    {
        cout << "Score could not be saved." << endl;
        return;
    }

    file << player.getScore() << endl;
}

void displayHighScores()
{
    ifstream file("scores.txt");

    if (!file)
    {
        cout << "No score records." << endl;
        return;
    }

    int score;
    int best = 0;

    cout << "Saved scores: ";

    while (file >> score)
    {
        cout << score << " ";

        if (score > best)
        {
            best = score;
        }
    }

    cout << endl;
    cout << "High score: " << best << endl;
}

void fixedLayout(char board[10][10],
                 Enemy enemies[5],
                 Treasure treasures[5],
                 Position obstacles[10])
{
    initializeBoard(board);

    board[0][0] = 'P';
    board[9][9] = 'X';

    Position t[5] = {
        {0, 2}, {0, 5}, {0, 9},
        {3, 9}, {6, 9}
    };

    Position e[5] = {
        {2, 1}, {3, 2}, {4, 3},
        {5, 4}, {6, 5}
    };

    Position o[10] = {
        {1, 1}, {1, 3}, {2, 3},
        {3, 4}, {4, 5}, {5, 6},
        {6, 7}, {7, 1}, {8, 2},
        {8, 7}
    };

    for (int i = 0; i < 5; i++)
    {
        treasures[i] = Treasure(t[i]);
        enemies[i] = Enemy(e[i]);

        board[t[i].getRow()][t[i].getCol()] = 'T';
        board[e[i].getRow()][e[i].getCol()] = 'E';
    }

    for (int i = 0; i < 10; i++)
    {
        obstacles[i] = o[i];

        board[o[i].getRow()][o[i].getCol()] = '#';
    }
}

int main()
{
    srand(time(0));

    char board[10][10];

    Player player("Zehra");
    Enemy enemies[5];
    Treasure treasures[5];
    Position obstacles[10];

    bool validMap = false;

for (int attempt = 0; attempt < 100; attempt++)
{
    initializeBoard(board);

    initializeObjects(board, enemies,
                      treasures, obstacles);

    if (isWinnable(board, treasures))
    {
        validMap = true;
        break;
    }
}

if (!validMap)
{
    fixedLayout(board, enemies,
                treasures, obstacles);
}
    cout << "TREASURE HUNT GAME" << endl;

    while (true)
    {
        cout << endl;
        cout << player << endl;
        displayBoard(board);

        char key;

        cout << "Enter your move (W/A/S/D): ";

        if (!(cin >> key))
        {
            return 0;
        }

        Position direction = getDirection(key);
        Position current = player.getPosition();

        Position target(
            current.getRow() + direction.getRow(),
            current.getCol() + direction.getCol()
        );

        if (direction == Position(0, 0) ||
            !isValidMove(target, board))
        {
            cout << "Invalid move!" << endl;
            continue;
        }

        player.move(direction);

        checkCollisions(player, enemies, treasures);

        updateBoard(board, player, enemies,
                    treasures, obstacles);

        if (player.getHealth() <= 0)
        {
            cout << "GAME OVER! No health left." << endl;
            break;
        }

        if (checkWin(player))
        {
            cout << "YOU WIN!" << endl;
            break;
        }

        if (checkLose(player))
        {
            cout << "GAME OVER! Move limit reached." << endl;
            break;
        }
    }

    cout << endl;
    cout << player << endl;

    displayBoard(board);

    saveScore(player);
displayHighScores();

    return 0;
}
