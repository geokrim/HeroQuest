/*
Giorgos Krimitzakis
AM:2022202300082
dit23082@go.uop.gr

Giorgos Kritsidimas
AM:2022202300116
dit23116@go.uop.gr
*/


#include "heroquest.h"

Board* createBoard(int rows, int cols)
{
    int i,j;
    Board* board = (Board*)malloc(sizeof(Board));
    if(board==NULL)
    {
        printf("Low Memory !!!!\n");
        exit(1);
    }
    board->rows = rows;
    board->cols = cols;

    board->grid = (char**)malloc(rows*sizeof(char*));
    if(board->grid == NULL)
    {
        printf("Low Memory !!!!\n");
        free(board);
        exit(1);
    }
    for(i=0; i<rows; i++)
    {
        board->grid[i] = (char*)malloc(cols*(sizeof(char)));
        if(board->grid[i] == NULL)
        {
            printf("Low Memory !!!!\n");
            for(j =0; j<i; j++) free(board->grid[i]);
            free(board->grid);
            free(board);
            exit(1);
        }
        /// Xekino me ola na ta kano telies  = Empty Board
        for(j=0; j<cols; j++)
        {
            board->grid[i][j] = EMPTY;
        }
    }
    return board;
}

Game* createGame(int rows, int cols, Difficulty difficulty )
{
    Game* game = (Game*)malloc(sizeof(Game));
    if(game == NULL)
    {
        printf("Low Memory !!!!\n");
        exit(1);
    }
    game->board = createBoard(rows,cols);
    game->difficulty  = difficulty;
    game->level = 1;
    game->palyer_turn = 1;
    game->num_heroes = 0;
    game->heroes= NULL;
    game->num_monsters = 0;
    game->monsters = NULL;
    return game;
}

void printBoard(Game* game)
{
    int i,j;
    printf("  ");
    if(game->board->rows>=10)
    {
        printf("  ");
    }
    for(j=0; j<game->board->cols; j++)
    {
        printf("%c ",'A'+j);
    }
    printf("\n-----------------------------\n");
    for(i =0; i<game->board->rows; i++)
    {
        if(game->board->rows>=10 && i+1<10)    printf(" %d| ",i+1);
        else printf("%d| ",i+1);
        for(j =0; j<game->board->cols; j++)
        {
            printf("%c ",game->board->grid[i][j]);
        }
        printf("\n");
    }
    ///plirofories gia tous heroes
    for(i =0; i<game->num_heroes; i++)
    {
        Hero* hero = game->heroes[i];
        printf("%c: life points -> %d\n",hero->symbol,hero->life_points);
    }
    ///plirofories gia ta monsters
    printf("Monsters: %d\n",game->num_monsters);
    printf("Level...: %d\n",game->level);
    printf("Turn....: %s\n",(game->palyer_turn?"Player":"Zargon"));
}

Hero* createHero(HeroType type)
{
    Hero* hero = (Hero*)malloc(sizeof(Hero));
    if(hero == NULL)
    {
        printf("Low Memory !!!!\n");
        exit(1);
    }
    hero->type = type;
    switch(type)
    {
    case HERO_BARBARIAN:
        hero->symbol = BARBARIAN;
        hero->life_points = 8;
        hero->max_squares = 8;
        break;
    case HERO_DWARF:
        hero->symbol = DWARF;
        hero->life_points = 7;
        hero->max_squares = 6;
        break;
    case HERO_ELF:
        hero->symbol = ELF;
        hero->life_points = 6;
        hero->max_squares = 12;
        break;
    case HERO_WIZARD:
        hero->symbol = WIZARD;
        hero->life_points = 4;
        hero->max_squares = 10;
        break;
    }
    hero->position.row =0;
    hero->position.col = 0;
    return hero;
}

Monster* createMonster(int life_points, int row, int col)
{
    Monster* monster = (Monster*)malloc(sizeof(Monster));
    if(monster == NULL)
    {
        printf("Low Memory !!!!\n");
        exit(1);
    }
    monster->life_points = life_points;
    monster->position.row = row;
    monster->position.col = col;
    return monster;
}

void addHero(Game* game, HeroType type)
{
    int i;
    for(i = 0; i<game->num_heroes; i++)
    {
        if(game->heroes[i]->type == type)
        {
            printf("This hero already exist\n");
            return;
        }
    }
    ///ama heroes > 4
    if(game->num_heroes>=4)
    {
        printf("Maximum number of heroes reached!!!\n");
        return;
    }
    Hero* hero = createHero(type);
    game->num_heroes++;
    game->heroes = (Hero**)realloc(game->heroes,game->num_heroes*sizeof(Hero*));
    if(game->heroes == NULL)
    {
        printf("Low Memory !!!!\n");
        exit(1);
    }
    game->heroes[game->num_heroes-1] = hero;
}

void addMonster(Game* game, int life_points, int row, int col)
{
    Monster* monster = createMonster(life_points,row,col);
    game->num_monsters++;
    game->monsters = (Monster**)realloc(game->monsters,game->num_monsters*sizeof(Monster*));
    if(game->monsters == NULL)
    {
        printf("Low Memory !!!!\n");
        exit(1);
    }
    game->monsters[game->num_monsters-1] = monster;
    game->board->grid[row][col] = '0'+life_points;
}

void initializeBoard(Game* game)
{
    int i,j;
    Board* board = game->board;
    int rows = board->rows;
    int cols = board->cols;
    ///tixoi
    for(i =0; i<rows; i++)
    {
        for(j =0; j<cols; j++)
        {
            if(i==0 || i == rows-1 || j==0 || j == cols-1)
            {
                board->grid[i][j] = WALL;
            }
        }
    }
    ///epipla
    int furniture_row = rows/2;
    int furniture_col = cols/2;
    board->grid[furniture_row][furniture_col] = FURNITURE;

    ///prosthiki heroes mono se kenes thesis 
    for(i =0; i<game->num_heroes; i++)
    {
        int row,col;
        do
        {
            row = 1+rand()%(rows-2);
            col = 1+rand()%(cols-2);
        }
        while(board->grid[row][col]!= EMPTY);

        board->grid[row][col] = game->heroes[i]->symbol;
        game->heroes[i]->position.row = row;
        game->heroes[i]->position.col = col;
    }

    int monsters_per_board;
    int min_life, max_life;
    switch(game->difficulty)
    {
    case EASY:
        monsters_per_board = 2;
        min_life = 1;
        max_life = 3;
        break;
    case MEDIUM:
        monsters_per_board = 4;
        min_life = 4;
        max_life = 6;
        break;
    case HARD:
        monsters_per_board = 6;
        min_life = 7;
        max_life = 9;
        break;
    }
    for(i =0; i<monsters_per_board; i++)
    {
        int row, col, life;
        do
        {
            row = 1+rand()%(rows-2);
            col = 1+rand()%(cols-2);
        }
        while(board->grid[row][col]!= EMPTY);

        life = min_life + rand()%(max_life-min_life+1);
        addMonster(game,life,row,col);
    }
}

int isValidMove(Game* game, Hero* hero, char direction, int squares)
{
    int i;
    int row = hero->position.row;
    int col = hero->position.col;
    int new_row = row;
    int new_col = col;
    if(squares<=0 || squares > hero->max_squares)
    {
        return 0;
    }
    for(i=0; i<squares; i++)
    {
        switch(direction)
        {
        case 'U':
            new_row--;
            break;
        case 'u':
            new_row--;
            break;
        case 'D':
            new_row++;
            break;
        case 'd':
            new_row++;
            break;
        case 'L':
            new_col--;
            break;
        case 'l':
            new_col--;
            break;
        case 'R':
            new_col++;
            break;
        case 'r':
            new_col++;
            break;
        default:
            return 0;
        }
        if(new_row<0 || new_row>=game->board->rows || new_col<0 || new_col>=game->board->cols ) return 0;
        if(game->board->grid[new_row][new_col] != EMPTY ) return 0;
    }
    return 1;
}

int moveHero(Game* game, Hero* hero, char direction, int squares)
{
    int i;
    if(!isValidMove(game,hero,direction,squares))
    {
        return 0;
    }
    game->board->grid[hero->position.row][hero->position.col] = EMPTY;

    for(i=0; i<squares; i++)
    {
        switch(direction)
        {
        case 'U':
            hero->position.row--;
            break;
        case 'u':
            hero->position.row--;
            break;
        case 'D':
            hero->position.row++;
            break;
        case 'd':
            hero->position.row++;
            break;
        case 'L':
            hero->position.col--;
            break;
        case 'l':
            hero->position.col--;
            break;
        case 'R':
            hero->position.col++;
            break;
        case 'r':
            hero->position.col++;
            break;
        }
    }
    game->board->grid[hero->position.row][hero->position.col] = hero->symbol;
    return 1;
}

int processCommand(Game* game, char* command)
{
    int i;
    if(command == NULL || command[0] =='\0')
    {
        printf("Invalid command\n");
        return 0;
    }
    else if(command[0] == 'x' || command[0] == 'X')
    {
        game->palyer_turn = 0;
        printf("Player turn ended!!!\n");
        return 1;
    }
    else if(command[0] == 'q' || command[0] == 'Q')
    {
        char ans;
        getchar();
        printf("End game. Are you sure (Y/N) -> ");
        scanf("%c",&ans);
        if(ans=='Y' || ans=='y')
        {
            printf("Game terminated  by player\n");
            return 2; ///break main loop
        }
        return 0;
    }

    /// B>R3
    /// B>A*C3
    char command_copy[100];
    strncpy(command_copy, command,99);
    command_copy[99] = '\0';
    char* hero_code_str = strtok(command_copy,">");
    char* action_str = strtok(NULL,">");
    if(hero_code_str == NULL || action_str ==NULL)
    {
        printf("Invalid command\n");
        return 0;
    }

    Hero* hero = NULL;
    for(i =0; i< game-> num_heroes; i++)
    {
        if(game->heroes[i]->symbol == hero_code_str[0])
        {
            hero = game->heroes[i];
            break;
        }
    }
    if(hero ==NULL)
    {
        printf("Invalid Hero Symbol\n");
        return 0;
    }
    char action = action_str[0]; /// Prepei na elegxo pollaples entoles metakinisis px B>U2R3
    if(   action == 'u' || action == 'U'
            || action == 'd' || action == 'D'
            || action == 'l' || action == 'L'
            || action == 'r' || action == 'R')
    {
        ///Pollaples kiniseis
        int total_squares_moved = 0;
        char* current_pos = action_str;
        int success = 1;
        while(*current_pos != '\0')
        {
            char direction = *current_pos;
            current_pos++;
            if(direction != 'u' && direction != 'U' && direction != 'd' && direction != 'D'
                    && direction != 'l' && direction != 'L' && direction != 'r' && direction != 'R')
            {
                printf("Invalid Direction in movement sequennce : %c\n",direction);
                success = 0;
                break;
            }
            char num_str[10];
            int num_len = 0;
            while(*current_pos>='0' && *current_pos<='9' && num_len<9)
            {
                num_str[num_len++] = *current_pos;
                current_pos++;
            }
            num_str[num_len] = '\0';
            if(num_len == 0)
            {
                printf("Missing number of  squares after direction: %c\n",direction);
                success = 0;
                break;
            }
            int squares = atoi(num_str);
            if(squares<=0)
            {
                printf("Invalid number of squares to move\n");
                success = 0;
                break;
            }
            total_squares_moved +=squares;
            if(total_squares_moved > hero->max_squares)
            {
                printf("Total movement exceeds maximum squares %d\n",hero->max_squares);
                success = 0;
                break;
            }
            if(!moveHero(game,hero,direction,squares))
            {
                printf("Invalid move %c%d!!\n",direction,squares);
                success = 0;
                break;
            }
        }
        if(success)
        {
            printf("Hero Moved successfully\n");
            return 1;
        }
        else
        {
            printf("Move failed\n");
            return 0;
        }
    }
    else if(action == 'a' || action == 'A')
    {
        if(toupper(action_str[1])!='*')
        {
            printf("Invalid Attack command, use A*D2 format\n");
            return 0;
        }
        char* target_str = action_str+2;
        if(strlen(target_str)<2)
        {
            printf("Invalid target coordinates\n");
            return 0;
        }
        int target_col = target_str[0]-'A';
        int target_row = atoi(target_str+1)-1;
        Position target = {target_row, target_col};
        if(!heroAttack(game,hero, target))
        {
            printf("Invalid Attack\n");
            return 0;
        }
        return 1;
    }
    else
    {
        printf("Invalid action Only Move, atack(A), Skip(X), Quit(Q)\n");
        return 0;
    }

    //return 0;
}

void freeBoard(Board* board)
{
    int i;
    if(board==NULL) return;
    for(i =0; i<board->rows; i++)
    {
        free(board->grid[i]);
    }
    free(board->grid);
    free(board);
}

void nextLevel(Game* game)
{
    int  i;
    printf("All monsters defeated. Next level %d\n",++game->level);

    int new_rows = game->board->rows + NEXT_LEVEL_INCR;
    int new_cols = game->board->rows + NEXT_LEVEL_INCR;
    ///Prosorini apothikefsi heroes
    Hero** saved_heroes = game->heroes;
    int saved_num_heroes = game->num_heroes;
    for(i =0; i<game->num_heroes; i++)
    {
        int row, col;
        do
        {
            row = 1+rand()%(new_rows -2);
            col = 1+rand()%(new_cols -2);
        }while(game->board->grid[row][col]!=EMPTY);
        saved_heroes[i]->position.row = row;
        saved_heroes[i]->position.col = col;
    }

    ///apeleftherosi mnimhs apo proigoymeno level
    freeBoard(game->board);
    for(i =0; i<game->num_monsters; i++)
    {
        freeMonster(game->monsters[i]);
    }
    free(game->monsters);

    ///neo board
    game->board = createBoard(new_rows,new_cols);
    game->monsters = NULL;
    game->num_monsters =0;

    initializeBoard(game);

    game->heroes = saved_heroes;
    game->num_heroes = saved_num_heroes;
    for(i =0; i<game->num_heroes; i++){
        Hero* hero = game->heroes[i];
        game->board->grid[hero->position.row][hero->position.col] = hero->symbol;
    }
}

int isBarbarianTarget(Game* game, Hero* hero, Position target)
{
    int row_diff = abs(hero->position.row - target.row);
    int col_diff = abs(hero->position.col - target.col);
    return ((row_diff ==1 && col_diff ==0) || (row_diff==0 && col_diff==1));
}

int isDwarfTarget(Game* game, Hero* hero, Position target)
{
    int row_diff = abs(hero->position.row - target.row);
    int col_diff = abs(hero->position.col - target.col);
    return ((row_diff <=1 && col_diff <=1) && (row_diff !=0 || col_diff!=0));
}

int isElfTarget(Game* game, Hero* hero, Position target)
{
    int row_diff = abs(hero->position.row - target.row);
    int col_diff = abs(hero->position.col - target.col);
    if((row_diff ==0 && col_diff >1) || (col_diff ==0 || row_diff>1))
    {
        int start_row = hero->position.row;
        int start_col = hero->position.col;
        int end_row = target.row;
        int end_col = target.col;
        int row_step;
        if(end_row > start_row) row_step = 1;
        else
        {
            if(end_row<start_row) row_step = -1;
            else row_step = 0;
        }
        int col_step;
        if(end_col > start_col) col_step = 1;
        else
        {
            if(end_col<start_col) col_step = -1;
            else col_step = 0;
        }
        int row = start_row+row_step;
        int col = start_col+col_step;
        while(row!=end_row || col!=end_col)
        {
            if(game->board->grid[row][col] != EMPTY) return 0;
            row+=row_step;
            col+=col_step;
        }
        return 1;
    }
    return 0;
}

int isWizardTarget(Game* game, Hero* hero, Position target)
{
    int row_diff = abs(hero->position.row - target.row);
    int col_diff = abs(hero->position.col - target.col);
    return ((row_diff ==0 || col_diff ==0) && (row_diff!=0 || col_diff !=0));
}

int isValidTarget(Game* game, Hero* hero, Position target)
{
    if(  target.row<0 || target.row>=game->board->rows
            ||target.col<0 || target.col>=game->board->cols)
    {
        return 0;
    }
    ///If not monster in the position
    char cell = game->board->grid[target.row][target.col];
    if(cell<'1' || cell>'9') return 0;

    ///typos hero
    switch (hero->type)
    {
    case HERO_BARBARIAN:
        return isBarbarianTarget(game,hero,target);
    case HERO_DWARF:
        return isDwarfTarget(game,hero,target);
    case HERO_ELF:
        return isElfTarget(game,hero,target);
    case HERO_WIZARD:
        return isWizardTarget(game,hero,target);
    default:
        return 0;
    }
}

int rollAttackDice(int num_dice)
{
    int i;
    int skulls = 0;
    for(i =0; i<num_dice; i++)
    {
        if(rand()%6<3)   //50%
        {
            skulls++;
        }
    }
    return skulls;
}

int rollDefenceDice(int num_dice, int is_hero)
{

    int i;
    int shields = 0;
    for(i=0; i<num_dice; i++)
    {
        int roll = rand()%6;
        if(is_hero && roll<2)
        {
            shields++;
        }
        else if(!is_hero && roll<1)
        {
            shields++;
        }
    }
    return shields;
}

void freeMonster(Monster* monster)
{
    free(monster);
}

int heroAttack(Game* game, Hero* hero, Position target)
{
    int i;
    if(!isValidTarget(game,hero,target))
    {
        return 0;
    }
    Monster* monster  = NULL;
    int monster_index = -1;
    for(i =0; i<game->num_monsters; i++)
    {
        if(game->monsters[i]->position.row == target.row && game->monsters[i]->position.col == target.col)
        {
            monster = game->monsters[i];
            monster_index = i;
            break;
        }
    }
    if(monster == NULL) return 0;

    int attack_skulls = rollAttackDice(3);
    int defence_shields = rollDefenceDice(2,0);
    int damage = attack_skulls - defence_shields;
    if(damage<0) damage = 0;
    monster->life_points -= damage;
    if(monster->life_points<=0)
    {
        game->board->grid[monster->position.row][monster->position.col] = EMPTY;
        freeMonster(monster);
        for(i = monster_index; i<game->num_monsters-1; i++)
        {
            game->monsters[i] = game->monsters[i+1];
        }
        game->num_monsters--;
        /// Reallocate the array of monsters
        if(game->num_monsters>0)
        {
            game->monsters = (Monster**)realloc(game->monsters, game->num_monsters*sizeof(Monster*));
            if(game->monsters==NULL && game->num_monsters>0)
            {
                printf("Memory is full\n");
                exit(1);
            }
        }
        else
        {
            free(game->monsters);
            game->monsters = NULL;
        }
        ///next level
    }
    else
    {
        game->board->grid[monster->position.row][monster->position.col] = '0'+monster->life_points;
    }
    printf("Hero attacked with %d skulls, monster defended with %d shields and lost %d body points.\n",attack_skulls,defence_shields,damage);
    return 1;
}

void freeGame(Game* game)
{
    int i;
    for(i =0; i<game->num_heroes; i++)
    {
        free(game->heroes[i]);
    }
    free(game->heroes);
    for(i =0; i<game->num_monsters; i++)
    {
        freeMonster(game->monsters[i]);
    }
    free(game->monsters);
    freeBoard(game->board);
    free(game);
}

int moveMontser(Game* game, Monster* monster, char direction, int squares)
{
    int i;
    int row = monster->position.row;
    int col = monster->position.col;
    int new_row = row;
    int new_col = col;

    if(squares<=0 || squares >10)
    {
        return 0;
    }

    for(i =0; i<squares; i++)
    {
        switch(direction)
        {
        case 'U':
            new_row--;
            break;
        case 'D':
            new_row++;
            break;
        case 'L':
            new_col--;
            break;
        case 'R':
            new_col++;
            break;
        default:
            return 0;
        }
        ///elegxw an h nea thesh einai metaksi oriwn
        if(new_row<0 || new_row>=game->board->rows || new_col<0 || new_col>=game->board->cols)
        {
            return 0;
        }
        /// an h thesi einai adeia
        if(game->board->grid[new_row][new_col] != EMPTY)
        {
            return 0;
        }
    }
    ///kinhsh montser
    game->board->grid[monster->position.row][monster->position.col] = EMPTY;
    monster->position.row = new_row;
    monster->position.col = new_col;
    game->board->grid[new_row][new_col] = '0'+monster->life_points;
    return 1;
}

int isHeroTargetForMonster(Game* game, Monster* monster, Position target)
{
    int row_diff = abs(monster->position.row - target.row);
    int col_diff = abs(monster->position.col - target.col);
    return ((row_diff ==1 && col_diff ==0) || (row_diff ==0 && col_diff ==1));
}

int monsterAttack(Game* game, Monster* monster, Position target)
{
    int i;
    ///an h thesi einai ektos oriwn
    if(target.row<0 || target.row>= game->board->rows ||
            target.col<0 || target.col>= game->board->cols)
    {
        return 0;
    }
    ///ama yparxei hero se aythn thn thesi
    char cell = game->board->grid[target.row][target.col];
    if(cell != BARBARIAN && cell != DWARF && cell != ELF && cell != WIZARD)
    {
        return 0;
    }
    if(!isHeroTargetForMonster(game,monster,target))
    {
        return 0;
    }
    ///briskw ton hero
    Hero* hero = NULL;
    int hero_index = -1;
    for(i=0; i<game->num_heroes; i++)
    {
        if(game->heroes[i]->position.row == target.row && game->heroes[i]->position.col == target.col)
        {
            hero = game->heroes[i];
            hero_index = i;
            break;
        }
    }

    if(hero==NULL)
    {
        return 0;
    }
    int attack_skulls = rollAttackDice(2);
    int defense_shields = rollDefenceDice(3,1);

    ///ypologisi damage
    int damage = attack_skulls - defense_shields;
    if(damage<0) damage =0;
    hero->life_points -= damage;
    ///ama o hero pethanei
    if(hero->life_points<=0)
    {
        game->board->grid[hero->position.row][hero->position.col] = EMPTY;
        free(hero);
        for(i = hero_index; i<game->num_heroes-1; i++)
        {
            game->heroes[i]=game->heroes[i+1];
        }
        game->num_heroes--;

        if(game->num_heroes>0)
        {
            game->heroes = (Hero**)realloc(game->heroes,game->num_heroes*sizeof(Hero*));
            if(game->heroes== NULL && game->num_heroes>0)
            {
                printf("Out of memory!!!\n");
                exit(1);
            }
        }
        else
        {
            free(game->heroes);
            game->heroes = NULL;
        }
        ///elegxos an to paixnidi teleiwse
        if(game->num_heroes==0)
        {
            printf("Game Over.. Zargon is the winer!!!\n");
            freeGame(game);
            exit(0);
        }
    }
    printf("Monster attacked with %d skull(s)\nHero defended with %d shiled(s)\nAnd lost %d body point(s)\n",
           attack_skulls, defense_shields, damage);
    return 1;
}

void playZargonTurn(Game* game)
{
    int i,j;
    printf("Zargon's turn:\n");
    for(i = 0; i<game->num_monsters; i++)
    {
        Monster* monster = game->monsters[i];
        int has_attacked =0;
        for(j =0; j<game->num_heroes; j++)
        {
            Hero* hero = game->heroes[j];
            if(isHeroTargetForMonster(game, monster, hero->position))
            {
                monsterAttack(game,monster,hero->position);
                has_attacked = 1;
                break;
            }
        }
        if(!has_attacked && game->num_heroes>0)
        {
            ///brisko ton pio kontino hero
            Hero* closest_hero = game->heroes[0];
            int min_distance = abs(monster->position.row - closest_hero->position.row)+
                               abs(monster->position.col - closest_hero->position.col);
            for(j =1; j<game->num_heroes; j++)
            {
                Hero* hero = game->heroes[j];
                int distance = abs(monster->position.row - hero->position.row)+
                               abs(monster->position.col - hero->position.col);
                if(distance<min_distance)
                {
                    closest_hero = hero;
                    min_distance = distance;
                }
            }

            ///kinoyme ston pio kontino hero
            int row_diff = closest_hero->position.row - monster->position.row;
            int col_diff = closest_hero->position.col - monster->position.col;
            char direction;
            int squares = 1;
            if(abs(row_diff)>abs(col_diff))
            {
                if(row_diff>0) direction = 'D';
                else direction = 'U';
            }
            else
            {
                if(col_diff>0) direction = 'R';
                else direction = 'L';
            }
            moveMontser(game,monster,direction,squares);
        }

    }
}
/// ////////////////////////////////////////////////////////////////////////////////////// MAIN ///////////////////////
int main()
{
    srand(time(NULL));
    int rows, cols;
    Difficulty difficulty;
    printf("Enter the Board rows : ");
    scanf("%d",&rows); ///elegxo an einai thetikoi akeraioi kai oxi poly megaloi
    printf("Enter the Board cols : ");
    scanf("%d",&cols);
    printf("Select Difficulty (0:Easy, 1:Medioum 2:Hard) : ");
    int diff_choice;
    scanf("%d",&diff_choice); //elegxos an aeinai mono 0,1,2,
    switch(diff_choice)
    {
    case 0:
        difficulty = EASY;
        break;
    case 1:
        difficulty = MEDIUM;
        break;
    case 2:
        difficulty = HARD;
        break;
    default:
        difficulty = EASY;
        break;
    }
    Game* game = createGame(rows,cols, difficulty);
    int hero_choice;
    do
    {
        printf("Select heroes (1:Barbarian, 2:Dwarf, 3:Elf, 4:Wizard, 0:Done) : ");
        scanf("%d",&hero_choice);
        switch(hero_choice)
        {
        case 1:
            addHero(game,HERO_BARBARIAN);
            break;
        case 2:
            addHero(game,HERO_DWARF);
            break;
        case 3:
            addHero(game,HERO_ELF);
            break;
        case 4:
            addHero(game,HERO_WIZARD);
            break;
        }
    }
    while(hero_choice!=0 && game->num_heroes<4);

    initializeBoard(game);

    char command[100];
    int result;
    while(1)
    {
        printBoard(game);
        if(game->palyer_turn)
        {
            printf("Enter command (e.g. B>R3 to move Barbarian 3 squares right) : ");///R right, L left, U Up, D down
            scanf("%s",command);
            result = processCommand(game,command);
            if(result == 2)
            {
                printf("Game Over!\n");
                break;
            }
            /// o paixtis apofasise na min paixei
            if(result == 1)
            {

                playZargonTurn(game);
                game->palyer_turn = 1;
            }
        }
        else
        {
            playZargonTurn(game);
            game->palyer_turn = 1;
        }
        if(game->num_heroes==0)
        {
            printf("Game Over! All Heroes have died\n");
            break;
        }
        if(game->num_monsters==0)
        {
            nextLevel(game);
            printf("Next Level\n");
        }
    }

    freeGame(game);
    return 0;
}
