/*
Giorgos Krimitzakis
AM:2022202300082
dit23082@go.uop.gr

Giorgos Kritsidimas
AM:2022202300116
dit23116@go.uop.gr
*/

#ifndef HEROQUEST_H_INCLUDED
#define HEROQUEST_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <math.h>

///Symbols
#define EMPTY '.'       /// Empty Square
#define WALL '#'        /// Wall
#define FURNITURE '@'   /// Furniture
#define BARBARIAN 'B'   ///
#define DWARF 'D'        ///
#define ELF 'E'         ///
#define WIZARD 'W'      ///
#define NEXT_LEVEL_INCR 2      ///

/// STRUCTURES
/// Point
typedef struct{
    int row;
    int col;
}Position;

/// Board
typedef struct{
   char** grid;   // 2d Array of Charactres
   int rows;      // number of rows
   int cols;      // number of columns
}Board;
/// Characters
/// 1. hero

typedef enum{
    HERO_BARBARIAN,
    HERO_DWARF,
    HERO_ELF,
    HERO_WIZARD
}HeroType;

typedef struct{
    HeroType type;
    char symbol;
    int life_points;
    int max_squares;
    Position position;
} Hero;

/// 2. monster
typedef struct{
   int life_points;
   Position position;
} Monster;

/// Difficulty levels
typedef enum{
    EASY,       /// 1-3 life points per monster with 2 monsters per room
    MEDIUM,     /// 4-6 life points per monster with 4 monsters per room
    HARD        /// 7-9 life points per monster with 6 monsters per room
}Difficulty;


/// Game
typedef struct{
    Board* board;
    Hero** heroes;
    int num_heroes;
    Monster** monsters;
    int num_monsters;
    int level;
    Difficulty difficulty;
    int palyer_turn; /// 1 pay the player , 0 play the computer = Zargon
} Game;
;

/// Functions
Board* createBoard(int, int);
Game* createGame(int, int,Difficulty);
void printBoard(Game*);
Hero* createHero(HeroType);
Monster* createMonster(int,int,int);
void addHero(Game*,HeroType);
void addMonster(Game*, int, int, int);
void initializeBoard(Game*);
int processCommand(Game*, char*);
int isValidMove(Game*, Hero*, char, int);
int moveHero(Game*, Hero* , char , int );
int moveMontser(Game*, Monster*, char , int);
Monster* createMonster(int, int, int);
int isBarbarianTarget(Game*, Hero*, Position);
int isDwarfTarget(Game* game, Hero* hero, Position target);
int isElfTarget(Game* game, Hero* hero, Position target);
int isWizardTarget(Game* game, Hero* hero, Position target);
int isValidTarget(Game* game, Hero* hero, Position target);
int rollAttackDice(int);
int rollDefenceDice(int, int );
void freeMonster(Monster*);
int heroAttack(Game* game, Hero* hero, Position target);
void freeBoard(Board*);
int isHeroTargetForMonster(Game*, Monster*, Position);
void playZargonTurn(Game*);
void freeGame(Game*);


#endif // HEROQUEST_H_INCLUDED
