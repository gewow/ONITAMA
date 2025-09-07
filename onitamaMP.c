 /*
 < >
 Description:
 <This program is a C implementation of the multiplayer game Onitama.>
 Programmed by:
 <Melangelo P. Guanzon>
 <S11>
 Last modified:
 <July 27, 2025>
 Version:
 <3.0>
 [Acknowledgements:
 - stdio.h, string.h, stdlib.h, time.h: Standard C libraries
 - Fisher-Yates shuffle algorithm for card randomization
 - ANSI escape codes for colored console output
 -https://www.youtube.com/watch?v=_gOuDY-ndQM padding strings for alignment tutorial]
 */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define numCards 16
#define maxPlayerCards 2
#define MAX_IN_PLAY 5
#define extraCard 1
#define fiveXfive 5
#define mid 2 
#define MAX_PAWNS 4
#define MAX_VALID_MOVES 4
#define MAX_MOVES 100

typedef char string5[6]; //for color
typedef char string15[16]; //for text file name

//coordinate on the board
typedef struct {
    int x, y;
}coordinates;

//struct for moveCards
typedef struct {
    int moves;
    char moveBoard [fiveXfive][fiveXfive];
    string5 color;
    string15 moveName;
    coordinates validMoves[MAX_VALID_MOVES]; //valid moves in respect to position of pawn/masterPawn
} moveCard;

//struct for players
//note to future: don't forget to set the values of the coordinates
typedef struct{
    moveCard cards[maxPlayerCards];
    string5 color;
    coordinates pawns[MAX_PAWNS];
    coordinates masterPawn;
    coordinates arcTemple;
    string15 name;
    coordinates movesMade[MAX_MOVES] ;
    int nPawns;
    int nMasterPawn;
    int nArcTemple;
    int nMovesMade;

} player;



int validateChoice(int choice, int size);
void printMenu();
int count(char board[][fiveXfive], char pawn);
int checkN(int arr[], int size, int key);
int xDistance(int x1, int x2);
int yDistance(int y1, int y2);
int inBounds(coordinates Coordinates);
coordinates newCoordinates(coordinates chosenCoordinate, coordinates piece);
int checkOverlap(coordinates chosenCoordinate, coordinates piece, player *Player);
int moveIsValid(coordinates targetPos, coordinates piece, moveCard card, player *currentPlayer);
int checkDeletePawn(coordinates chosenCoordinates, player *Player);
void moveElements(player *Player, int indexOfPawn);
void deletePawn(coordinates targetPosition, player *opponent, char board[][fiveXfive]);
int switchPlayer(int currentPlayer);
int pawnIndex(coordinates *chosenPawn, player *Player);
void updateCoordinates(coordinates chosenCoordinates, coordinates *chosenPawn, player *Player, char board[][fiveXfive]);
int validPiece(coordinates *chosenPawn, player *Player);
int getCardChoice(player *currentPlayer);
moveCard getChosenCard(player *currentPlayer, int cardChoice);
void displayPlayerPieces(player *currentPlayer);
int hasValidMovesWithCard(coordinates piece, moveCard card, player *currentPlayer);
coordinates getPieceFromUser(player *currentPlayer);
coordinates getTargetFromUser(coordinates chosenPiece, moveCard chosenCard, player *currentPlayer);
int handleCardChange(player *currentPlayer, int *cardChoice, moveCard *chosenCard);
coordinates selectValidPieceAndCard(player *currentPlayer, moveCard *chosenCard, int *cardChoice);
void executeMove(coordinates targetPosition, coordinates chosenPiece, player *currentPlayer, player *opponent, char board[][fiveXfive], moveCard *sideCard, int cardChoice);
void printCards(moveCard cards[]);
void printCardDetails(moveCard card);
void accessCard(moveCard cards[]);
void accessFile(moveCard *card, string15 textFile);
void initializeMoves(moveCard cards[], string15 textFiles[], char board[][fiveXfive]);
void shuffleCards(moveCard cards[]);
void drawCard(moveCard cards[], moveCard gameCards[]);
void drawPlayerCard(moveCard cards[], player *Player1, player *Player2);
void drawSideCard(moveCard cards[], moveCard *sideCard);
void generateBoard(char board[][fiveXfive]);
void checkBoard(char board[][fiveXfive]);
void showUI(char board[][fiveXfive], player *Player1, player *Player2, moveCard *sideCard);
void getValidDisplacement(moveCard *card, char board[][fiveXfive], const char* playerColor);
void rotateCards(player *currentPlayer, int usedCardIndex, moveCard *sideCard, char board[][fiveXfive]);
void initializePlayers(player *Player1, player *Player2, char board[][fiveXfive]);
void showPossibleMoves(coordinates piece, moveCard card, player *currentPlayer);
void handleMenu(int choice, moveCard cards[], moveCard inGameCards[], moveCard *sideCard, player *Player1, player *Player2, char board[][fiveXfive]);
void playerTurn(player *currentPlayer, player *opponent, char board[][fiveXfive], moveCard *sideCard);
int checkWinner(player *Player1, player *Player2);
void gameFunction(player *Player1, player *Player2, moveCard inGameCards[], moveCard *sideCard, char board[][fiveXfive]);


int main(){

    //draw 2 cards from the for each player
    //each player will have 2 cards
    //one extra card in the middle

    moveCard cards[numCards]; //array of move structs
    moveCard inGameCards[MAX_IN_PLAY]; //array of cards being used in the game
    moveCard sideCard; //side card
    char onitamaBoard[fiveXfive][fiveXfive]; //Onitama Board
    coordinates Points;

    player player1; //player struct for player 1
    player player2; //player struct for player 2

    int choice;

    string15 textFiles[16] = {
        "Boar.txt",
        "Crab.txt",
        "Crane.txt",
        "Cobra.txt",
        "Dragon.txt",
        "Eel.txt",
        "Elephant.txt",
        "Frog.txt",
        "Goose.txt",
        "Horse.txt",
        "Mantis.txt",
        "Monkey.txt",
        "Ox.txt",
        "Rabbit.txt",
        "Rooster.txt",
        "Tiger.txt"
    };
    
    srand(time(NULL)); //seed RNG   

    do {
        generateBoard(onitamaBoard);
        initializeMoves(cards, textFiles, onitamaBoard); //populates cards array with the moves
        printMenu();

        printf("\033[1;33m");
        printf("CHOICE: ");
        scanf("%d", &choice);
        printf("\033[0m");

        handleMenu(choice, cards, inGameCards, &sideCard, &player1, &player2, onitamaBoard);

    } while (choice != 0);


    return 0;
}

/*
 Validates if a user's menu choice is within the acceptable range
 Precondition: choice is an integer, size represents the number of valid choices
 @param choice the user's menu selection
 @param size the number of elements in the valid choices array
 @return 1 if choice is valid, 0 if invalid
*/

int validateChoice(int choice, int size)
{
    int i, valid;
    int choices[5] = {1, 2, 3, 4, 0};
    valid = 0;

    for (i = 0; i < size; i++){
        if (choices[i] == choice){
            valid = 1;
        }
    }

    return valid;
}

/*
 Displays the main menu options for the Onitama game
 Precondition: none
 @param none
 @return none (void function)
*/

void printMenu(){
    printf("\033[1;33m");
    printf("\n\n=============================\n");
        printf("     WELCOME TO ONITAMA     \n");
        printf("=============================\n");
        printf("+--------------------------+\n");
        printf("|      ONITAMA MENU        |\n");
        printf("+--------------------------+\n");
        printf("New Game - (1)\n");
        printf("View Cards List - (2)\n");
        printf("Hall Of Fame - (3)\n");
        printf("Credits - (4)\n");
        printf("Exit - (0)\n");
     printf("\033[0m");
}

/*
 Counts the occurrences of a specific character on the game board
 Precondition: board is a valid 5x5 character array, pawn is a valid character
 @param board the 5x5 game board array
 @param pawn the character to count on the board
 @return the total number of occurrences of the specified character
*/

int count(char board[][fiveXfive], char pawn)
{
    int i, j, totalChar;

    totalChar = 0;

    for (i = 0; i < fiveXfive; i++){
        for (j = 0; j < fiveXfive; j++){
            if (board[i][j] == pawn){
                totalChar++;
            }
        }
    }
    
    return totalChar;
}

/*
 Checks if a specific key value exists in an integer array
 Precondition: arr is a valid integer array, size is non-negative
 @param arr the integer array to search
 @param size the number of elements in the array
 @param key the value to search for
 @return 1 if key is found, 0 if not found
*/

int checkN(int arr[], int size, int key){
    int i, flag;
    flag = 0;
    for (i = 0; i < size; i++){
        if (arr[i] == key){
            flag = 1;
        }
    }
    return flag;
}

/*
 Calculates the horizontal distance between two x coordinates
 Precondition: x1 and x2 are valid integer coordinates
 @param x1 the first x coordinate
 @param x2 the second x coordinate
 @return the difference between x2 and x1
*/

int xDistance(int x1, int x2)
{
    return x2 - x1;
}

/*
 Calculates the vertical distance between two y coordinates
 Precondition: y1 and y2 are valid integer coordinates
 @param y1 the first y coordinate
 @param y2 the second y coordinate
 @return the difference between y2 and y1
*/

int yDistance(int y1, int y2)
{
    return y2 - y1;
}


/*
 Reads move card data from a text file and populates a moveCard structure
 Precondition: textFile is a valid filename, card is a valid moveCard pointer
 @param card pointer to the moveCard structure to populate
 @param textFile the name of the file containing card data
 @return none (void function)
*/

void accessFile(moveCard *card, string15 textFile)
{
    FILE *fp;
    int i;

    fp = fopen(textFile, "r");

    if (fp == NULL){
        printf("Error opening file.\n");
    }

    fscanf(fp, "%s", card->color);

    //read each line of the board
    for (i = 0; i < fiveXfive; i++){
        fscanf(fp, "%s", card->moveBoard[i]);  // each line is a full row
    }

    fclose(fp);
}

/*
 Calculates valid move displacements for a move card based on player color
 Precondition: card is valid moveCard pointer, board is valid 5x5 array, playerColor is "blue" or "red"
 @param card pointer to the moveCard to update with valid moves
 @param board the 5x5 game board array
 @param playerColor the color of the player ("blue" or "red")
 @return none (void function)
*/

void getValidDisplacement(moveCard *card, char board[][fiveXfive], const char* playerColor) {
    int i, j, moveIndex = 0;
    
    // Count total moves first
    card->moves = count(card->moveBoard, 'x');
    
    // Find all char x positions and calculate displacements
    for (i = 0; i < fiveXfive && moveIndex < card->moves; i++) {
        for (j = 0; j < fiveXfive && moveIndex < card->moves; j++) {
            if (card->moveBoard[i][j] == 'x') {
                // Calculate displacement from center (mid = 2)
                int distanceX = i - mid;
                int distanceY = j - mid;
                
                // INVERT MOVES FOR BLUE PLAYER (top player)
                if (strcmp(playerColor, "blue") == 0) {
                    distanceX = -distanceX;
                    distanceY = -distanceY;
                }
                
                card->validMoves[moveIndex].x = distanceX;
                card->validMoves[moveIndex].y = distanceY;
                moveIndex++;
            }
        }
    }
}

/*
 Calculates move displacements for both players' cards with proper orientation
 Precondition: Player1 and Player2 are valid player pointers, board is valid 5x5 array
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @param board the 5x5 game board array
 @return none (void function)
*/

void calculatePlayerCardDisplacements(player *Player1, player *Player2, char board[][fiveXfive]) {
    int i;
    
    // Calculate displacements for Player 1's cards (blue - inverted)
    for (i = 0; i < maxPlayerCards; i++) {
        getValidDisplacement(&Player1->cards[i], board, "blue");
    }
    
    // Calculate displacements for Player 2's cards (red - normal)
    for (i = 0; i < maxPlayerCards; i++) {
        getValidDisplacement(&Player2->cards[i], board, "red");
    }
}

/*
 Initializes all move cards by reading from text files and setting move names
 Precondition: cards is valid moveCard array, textFiles contains valid filenames, board is valid
 @param cards array of moveCard structures to initialize
 @param textFiles array of text file names containing card data
 @param board the 5x5 game board array
 @return none (void function)
*/

void initializeMoves(moveCard cards[], string15 textFiles[], char board[][fiveXfive])
{
    int i;

    for (i = 0; i < numCards; i++){
        accessFile(&cards[i], textFiles[i]); //sets move to the struct
        strcpy(cards[i].moveName, textFiles[i]); //sets move name to struct
    }
}

/*
 Sets up initial positions and properties for both players
 Precondition: Player1 and Player2 are valid player pointers, board is valid 5x5 array
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @param board the 5x5 game board array
 @return none (void function)
*/

void initializePlayers(player *Player1, player *Player2, char board[][fiveXfive]) {
    // Set up Player 1 (Blue, Top)
    Player1->nPawns = 4;
    Player1->nMasterPawn = 1;
    Player1->nArcTemple = 1;
    Player1->nMovesMade = 0; 
    strcpy(Player1->color, "blue");

    Player1->arcTemple = (coordinates){0, 2};
    Player1->masterPawn = (coordinates){0, 2};
    Player1->pawns[0] = (coordinates){0, 0};
    Player1->pawns[1] = (coordinates){0, 1};
    Player1->pawns[2] = (coordinates){0, 3};
    Player1->pawns[3] = (coordinates){0, 4};

    // Set up Player 2 (Red, Bottom)
    Player2->nPawns = 4;
    Player2->nMasterPawn = 1;
    Player2->nArcTemple = 1;
    Player2->nMovesMade = 0;
    strcpy(Player2->color, "red");

    Player2->arcTemple = (coordinates){4, 2};
    Player2->masterPawn = (coordinates){4, 2};
    Player2->pawns[0] = (coordinates){4, 0};
    Player2->pawns[1] = (coordinates){4, 1};
    Player2->pawns[2] = (coordinates){4, 3};
    Player2->pawns[3] = (coordinates){4, 4};
}

/*
 Randomly shuffles the array of move cards 
 Precondition: cards is a valid array of moveCard structures
 @param cards array of moveCard structures to shuffle
 @return none (void function)
*/

void shuffleCards(moveCard cards[])
{
    moveCard tempArr[numCards];//temp arr
    string15 moveName;
    int i, value, arr[numCards];
    i = 0;

    //stores numbers 1-16 randomly in int arr
    while (i < numCards) {
        value = rand() % numCards; 
        if (checkN(arr, i, value) != 1) { // Only check filled elements!
            arr[i] = value;
            i++;
        }
    }

    //moves a random card from cards arr into tempArr
    for (i = 0; i < numCards; i++){
        tempArr[i] = cards[arr[i]];
    }

    //copies tempArr contents into arr for final shuffled cards
    for (i = 0; i < numCards; i++){
        cards[i] = tempArr[i];
    }
}

/*
 Draws the first 5 cards from the shuffled deck for use in the game
 Precondition: cards is a valid shuffled moveCard array, gameCards has space for 5 cards
 @param cards the shuffled deck of all move cards
 @param gameCards array to store the 5 cards selected for the game
 @return none (void function)
*/

void drawCard(moveCard cards[], moveCard gameCards[])
{
    int i;
    for (i = 0; i < MAX_IN_PLAY; i++){
        gameCards[i] = cards[i];
    }
}

/*
 Assigns 2 cards each to both players from the drawn game cards
 Precondition: cards contains at least 4 valid moveCards, players are valid pointers
 @param cards array of cards drawn for the game
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @return none (void function)
*/

void drawPlayerCard(moveCard cards[], player *Player1, player *Player2)
{
    Player1->cards[0] = cards[0];
    Player1->cards[1] = cards[1];
    Player2->cards[0] = cards[2];
    Player2->cards[1] = cards[3];
}

/*
 Assigns the 5th card as the side card for card rotation
 Precondition: cards contains at least 5 valid moveCards, sideCard is valid pointer
 @param cards array of cards drawn for the game
 @param sideCard pointer to the side card structure
 @return none (void function)
*/

void drawSideCard(moveCard cards[], moveCard *sideCard)
{
    *sideCard = cards[4];
}

/*
 Swaps a used player card with the side card and recalculates displacements
 Precondition: currentPlayer is valid, usedCardIndex is 0 or 1, sideCard and board are valid
 @param currentPlayer pointer to the player who used a card
 @param usedCardIndex the index (0 or 1) of the card that was used
 @param sideCard pointer to the side card structure
 @param board the 5x5 game board array
 @return none (void function)
*/

void rotateCards(player *currentPlayer, int usedCardIndex, moveCard *sideCard, char board[][fiveXfive]) {
    moveCard temp = currentPlayer->cards[usedCardIndex];
    currentPlayer->cards[usedCardIndex] = *sideCard;
    *sideCard = temp;
    
    //recalculate displacements for the new card with correct player orientation
    getValidDisplacement(&currentPlayer->cards[usedCardIndex], board, currentPlayer->color);
    
}


/*
 Initializes the 5x5 game board with empty spaces and player pieces
 Precondition: board is a valid 5x5 character array
 @param board the 5x5 game board array to initialize
 @return none (void function)
*/

void generateBoard(char board[][fiveXfive])
{
    int i, j;

    for (i = 0; i < fiveXfive; i++){
        for (j = 0; j < fiveXfive; j++){
            board[i][j] = '.';
        }
    }

    for (i = 0; i < fiveXfive; i++){
        if (i == 2){
            board[0][i] = 'X';
        }
        else{
            board[0][i] = 'x';
        }
    }

    for (i = 0; i < fiveXfive; i++){
        if (i == 2){
            board[4][i] = 'X';
        }
        else{
            board[4][i] = 'x';
        }
    }
}

/*
 Prints the current state of the game board to console for debugging
 Precondition: board is a valid 5x5 character array
 @param board the 5x5 game board array to display
 @return none (void function)
*/

void checkBoard(char board[][fiveXfive])
{
    int i, j;

    for (i = 0; i < fiveXfive; i++){
        for (j = 0; j < fiveXfive; j++){
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

/*
 Displays the complete game interface including board, cards, and pieces
 Precondition: all parameters are valid structures and arrays
 @param board the 5x5 game board array
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @param sideCard pointer to the side card structure
 @return none (void function)
*/

void showUI(char board[][fiveXfive], player *Player1, player *Player2, moveCard *sideCard) {
    int i, j;
    int card_width = fiveXfive; // 5
    int gap = 3; // spaces between cards
    int pad_left = 8; // spaces to center everything

    printf("\n\n");

    //print top card names (aligned)
    printf("%*s%-*s%*s%-*s\n", pad_left, "", card_width, Player1->cards[0].moveName, gap, "", card_width, Player1->cards[1].moveName);

    //print top card grids
    for (i = 0; i < fiveXfive; i++) {
        printf("%*s", pad_left, "");
        for (j = 0; j < fiveXfive; j++) {
            printf("%c", Player1->cards[0].moveBoard[i][j]);
        }
        printf("%*s", 10, "");
        for (j = 0; j < fiveXfive; j++) {
            printf("%c", Player1->cards[1].moveBoard[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    //print board and side card name (aligned, side card further right)
    int side_gap = 12; // You can increase this for more space
    printf("%*s   +-----+%*s%-*s\n", pad_left, "", side_gap, "", card_width, sideCard->moveName);

    //print board with border and side card
    for (i = 0; i < fiveXfive; i++) {
        printf("%*s   |", pad_left, "");
        for (j = 0; j < fiveXfive; j++) {
            int isPlayer1Pawn = 0, isPlayer2Pawn = 0;
            //check if this cell is a Player 1 pawn or master pawn
            for (int p = 0; p < Player1->nPawns; p++) {
                if (Player1->pawns[p].x == i && Player1->pawns[p].y == j) isPlayer1Pawn = 1;
            }
            if (Player1->masterPawn.x == i && Player1->masterPawn.y == j) isPlayer1Pawn = 1;
            //check if this cell is a Player 2 pawn or master pawn
            for (int p = 0; p < Player2->nPawns; p++) {
                if (Player2->pawns[p].x == i && Player2->pawns[p].y == j) isPlayer2Pawn = 1;
            }
            if (Player2->masterPawn.x == i && Player2->masterPawn.y == j) isPlayer2Pawn = 1;

            if (isPlayer1Pawn) {
                printf("\033[1;34m%c\033[0m", board[i][j]); // Blue
            } else if (isPlayer2Pawn) {
                printf("\033[1;31m%c\033[0m", board[i][j]); // Red
            } else {
                printf("%c", board[i][j]);
            }
        }
        printf("|%*s", side_gap, "");
        for (j = 0; j < fiveXfive; j++) {
            printf("%c", sideCard->moveBoard[i][j]);
        }
        printf("\n");
    }
    printf("%*s   +-----+\n", pad_left, "");
    printf("\n");

    //print bottom card names (aligned)
    printf("%*s%-*s%*s%-*s\n", pad_left, "", card_width, Player2->cards[0].moveName, gap, "", card_width, Player2->cards[1].moveName);

    //print bottom card grids
    for (i = 0; i < fiveXfive; i++) {
        printf("%*s", pad_left, "");
        for (j = 0; j < fiveXfive; j++){
            printf("%c", Player2->cards[0].moveBoard[i][j]);
        } 
        printf("%*s", 10, "");
        for (j = 0; j < fiveXfive; j++) {
            printf("%c", Player2->cards[1].moveBoard[i][j]);
        }
        printf("\n");
    }
}


/*
 Displays all valid moves for a selected piece using a specific card
 Precondition: piece is valid coordinates, card is valid moveCard, currentPlayer is valid
 @param piece the coordinates of the selected piece
 @param card the move card being used
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void showPossibleMoves(coordinates piece, moveCard card, player *currentPlayer) {
    int i, newX, newY, moveCount = 0, j; // FIXED: Initialize moveCount to 0
    coordinates possibleMove;
    
    printf("\nValid moves for piece at (%d, %d):\n", piece.x, piece.y);
    

    // printf("DEBUG: Card has %d moves\n", card.moves);
    // for (j = 0; j < card.moves; j++) {
    //     printf("DEBUG: validMoves[%d] = (%d, %d)\n", j, card.validMoves[j].x, card.validMoves[j].y);
    // }
    
    for (i = 0; i < card.moves; i++) {
        //calculate new position by adding displacement to current piece position
        newX = piece.x + card.validMoves[i].x;
        newY = piece.y + card.validMoves[i].y;
        possibleMove.x = newX;
        possibleMove.y = newY;
        
        //use your existing moveIsValid function
        if (moveIsValid(possibleMove, piece, card, currentPlayer)) {
            printf("(%d, %d) ", newX, newY);
            moveCount++;
        } 
    }
    
    if (moveCount == 0) {
        printf("No valid moves available for this piece with this card.");
    }
    printf("\n");
}

/*
 Checks if given coordinates are within the 5x5 game board boundaries
 Precondition: Coordinates is a valid coordinates structure
 @param Coordinates the coordinates to check
 @return 1 if coordinates are within bounds (0-4), 0 if out of bounds
*/

int inBounds(coordinates Coordinates)
{
    if (Coordinates.x >= 0 && Coordinates.x <= 4 && Coordinates.y >= 0 && Coordinates.y <= 4){
        return 1;
    }
    else{
        return 0;
    }
}

/*
 Calculates new position coordinates based on displacement from chosen coordinate to piece
 Precondition: chosenCoordinate and piece are valid coordinates
 @param chosenCoordinate the target destination coordinates
 @param piece the current piece coordinates
 @return the new coordinates after applying the displacement
*/

coordinates newCoordinates(coordinates chosenCoordinate, coordinates piece)
{
    int xDisplacement, yDisplacement, newX, newY;
    coordinates newPosition;

    xDisplacement = xDistance(chosenCoordinate.x, piece.x);
    yDisplacement = yDistance(chosenCoordinate.y, piece.y);

   newPosition.x = piece.x + xDisplacement;
   newPosition.y = piece.y + yDisplacement;

   return newPosition;
}

/*
 Checks if target position overlaps with any of the current player's own pieces
 Precondition: targetPosition and piece are valid coordinates, currentPlayer is valid
 @param targetPosition the destination coordinates to check
 @param piece the piece being moved
 @param currentPlayer pointer to the current player structure
 @return 1 if overlap exists, 0 if position is free of own pieces
*/

int checkOverlap(coordinates targetPosition, coordinates piece, player *currentPlayer) {
    int i, flag = 0;

    //check if target position overlaps with own regular pawns
    for (i = 0; i < currentPlayer->nPawns; i++) {
        if (targetPosition.x == currentPlayer->pawns[i].x && targetPosition.y == currentPlayer->pawns[i].y) {
            flag = 1;;
        }
    }

    //check if target position overlaps with own master pawn
    if (targetPosition.x == currentPlayer->masterPawn.x && targetPosition.y == currentPlayer->masterPawn.y) {
        flag = 1;
    }

    return flag;
}

/*
 Validates if a move to target position is legal according to card rules
 Precondition: all parameters are valid structures and coordinates
 @param targetPos the destination coordinates
 @param piece the piece being moved
 @param card the move card being used
 @param currentPlayer pointer to the current player structure
 @return 1 if move is valid, 0 if invalid
*/

int moveIsValid(coordinates targetPos, coordinates piece, moveCard card, player *currentPlayer) {
    int i, expectedX, expectedY, moveFound = 0;
    
    //first check if target position is in bounds
    if (inBounds(targetPos) == 0) {
        return 0;
    }
    
    //check if target position is occupied by own pieces
    if (checkOverlap(targetPos, piece, currentPlayer) == 1) {
        return 0;
    }
    
    //check if the move matches one of the card's valid moves
    for (i = 0; i < card.moves; i++) {
        expectedX = piece.x + card.validMoves[i].x;
        expectedY = piece.y + card.validMoves[i].y;
        
        if (targetPos.x == expectedX && targetPos.y == expectedY) {
            moveFound = 1;
        }
    }
    
    return moveFound;
}

/*
 Checks if target position contains an opponent's regular pawn to be captured
 Precondition: targetPosition is valid coordinates, opponent is valid player pointer
 @param targetPosition the coordinates to check for opponent pawn
 @param opponent pointer to the opponent player structure
 @return index of the pawn to be deleted, -1 if no pawn found
*/

int checkDeletePawn(coordinates targetPosition, player *opponent) {
    int i, indexOfPawn;
    indexOfPawn = -1; // indicates that no pawn is there to be deleted when -1

    //check if target position has an opponent's regular pawn
    for (i = 0; i < opponent->nPawns; i++) {
        if (targetPosition.x == opponent->pawns[i].x && targetPosition.y == opponent->pawns[i].y) {
            indexOfPawn = i;
        }
    }

    return indexOfPawn;
}

/*
 Shifts array elements left to fill gap after pawn deletion and decrements count
 Precondition: Player is valid pointer, indexOfPawn is valid index within pawns array
 @param Player pointer to the player structure
 @param indexOfPawn the index of the pawn to be removed from array
 @return none (void function)
*/

//access array of pawns, moves pawns from the right of the pawn to be deleted
void moveElements(player *Player, int indexOfPawn)
{
    int i;
    for (i = indexOfPawn; i < Player->nPawns - 1; i++) {
        Player->pawns[i] = Player->pawns[i + 1];
    }
    Player->nPawns--; //decrement the count of pawns
}

/*
 Removes an opponent's pawn from the board and updates player structure
 Precondition: targetPosition is valid, opponent is valid pointer, board is valid 5x5 array
 @param targetPosition the coordinates where pawn should be deleted
 @param opponent pointer to the opponent player structure
 @param board the 5x5 game board array
 @return none (void function)
*/

//has to be used with a function that notifies the pawn has been deleted
void deletePawn(coordinates targetPosition, player *opponent, char board[][fiveXfive]) {
    int indexPawn;
    
    //check for regular pawn deletion
    indexPawn = checkDeletePawn(targetPosition, opponent);
    if (indexPawn != -1) {
        board[opponent->pawns[indexPawn].x][opponent->pawns[indexPawn].y] = '.';
        moveElements(opponent, indexPawn);
        return;
    }
    
    //check for master pawn deletion
    if (targetPosition.x == opponent->masterPawn.x && targetPosition.y == opponent->masterPawn.y) {
        board[opponent->masterPawn.x][opponent->masterPawn.y] = '.';
        opponent->nMasterPawn = 0; // Mark master pawn as captured
        //set master pawn to invalid position to indicate it's gone
        opponent->masterPawn.x = -1;
        opponent->masterPawn.y = -1;
    }
}

/*
 Alternates between player 0 and player 1 for turn-based gameplay
 Precondition: currentPlayer is either 0 or 1
 @param currentPlayer the current player number (0 or 1)
 @return the opposite player number (1-currentPlayer)
*/

int switchPlayer(int currentPlayer)
{
    // 0 for player 1, 1 for player 2
    return 1 - currentPlayer;
}

/*
 Finds the array index of a specific pawn in the player's pawns array
 Precondition: chosenPawn is valid coordinates pointer, Player is valid pointer
 @param chosenPawn pointer to the coordinates of the pawn to find
 @param Player pointer to the player structure
 @return the index of the pawn in the array, -999 if not found
*/

int pawnIndex(coordinates *chosenPawn, player *Player){

    int i, index;
    index = -999; //set to error

    for (i = 0; i < Player->nPawns; i++){
        if (chosenPawn->x == Player->pawns[i].x && chosenPawn->y == Player->pawns[i].y){
            index = i;
        }
    }

    return index;
}

/*
 Updates piece position on board and in player structure after a valid move
 Precondition: all parameters are valid, move has been validated
 @param targetPosition the destination coordinates
 @param chosenPawn pointer to the current pawn coordinates
 @param currentPlayer pointer to the current player structure
 @param board the 5x5 game board array
 @return none (void function)
*/

//assume that the move wont end the game when this function is called
void updateCoordinates(coordinates targetPosition, coordinates *chosenPawn, player *currentPlayer, char board[][fiveXfive]) {
    int indexOfPawn;
    char piece;
    
    //get the piece character from the board
    piece = board[chosenPawn->x][chosenPawn->y];

    //clear the original position
    board[chosenPawn->x][chosenPawn->y] = '.';

    //place piece at new position
    board[targetPosition.x][targetPosition.y] = piece;

    //Update coordinates in player struct
    if (piece == 'x') {
        //update regular pawn coordinates
        indexOfPawn = pawnIndex(chosenPawn, currentPlayer);
        if (indexOfPawn != -999) {  
            currentPlayer->pawns[indexOfPawn] = targetPosition;
        }
    } else if (piece == 'X') {
        //update master pawn coordinates
        currentPlayer->masterPawn = targetPosition;
    }
    
}

/*
 Verifies if the selected coordinates correspond to one of the player's pieces
 Precondition: chosenPawn is valid coordinates pointer, Player is valid pointer
 @param chosenPawn pointer to the coordinates to validate
 @param Player pointer to the player structure
 @return 1 if coordinates match a player's piece, 0 if invalid
*/

int validPiece(coordinates *chosenPawn, player *Player){
    //checks if the coordinates given by player is a piece that the player has
    //use player coordinate struct to compare
    
    //check regular pawns
    if (pawnIndex(chosenPawn, Player) != -999){
        return 1; //valid piece
    }
    
    //check master pawn 
    if (chosenPawn->x == Player->masterPawn.x && chosenPawn->y == Player->masterPawn.y) {
        return 1; //valid master pawn
    }
    
    return 0; //invalid piece
}

/*
 Prompts player to select which of their two cards to use for the move
 Precondition: currentPlayer is a valid player pointer with 2 cards
 @param currentPlayer pointer to the current player structure
 @return the player's card choice (1 or 2)
*/

int getCardChoice(player *currentPlayer) {
    int cardChoice;
    
    printf("\nWhich of the cards do you want to use? (1 or 2): ");
    scanf("%d", &cardChoice);
    
    //validate card choice
    while (cardChoice != 1 && cardChoice != 2) {
        printf("Invalid choice! Please enter 1 or 2: ");
        scanf("%d", &cardChoice);
    }
    
    return cardChoice;
}

/*
 Returns the moveCard structure corresponding to the player's card choice
 Precondition: currentPlayer is valid pointer, cardChoice is 1 or 2
 @param currentPlayer pointer to the current player structure
 @param cardChoice the card selection (1 or 2)
 @return the moveCard structure of the chosen card
*/

moveCard getChosenCard(player *currentPlayer, int cardChoice) {
    if (cardChoice == 1) {
        return currentPlayer->cards[0];
    } else {
        return currentPlayer->cards[1];
    }
}

/*
 Shows the coordinates of all current player's pieces on the board
 Precondition: currentPlayer is a valid player pointer
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void displayPlayerPieces(player *currentPlayer) {
    int i;
    
    printf("\nThe following are the coordinates of your pieces:\n");
    
    //show regular pawns
    printf("Regular pawns: ");
    for (i = 0; i < currentPlayer->nPawns; i++) {
        printf("(%d, %d) ", currentPlayer->pawns[i].x, currentPlayer->pawns[i].y);
    }
    
    //show master pawn 
    printf("\nMaster pawn: (%d, %d)\n", currentPlayer->masterPawn.x, currentPlayer->masterPawn.y);
    printf("\n");
}

/*
 Checks if a piece has any valid moves using the specified card
 Precondition: piece is valid coordinates, card is valid moveCard, currentPlayer is valid
 @param piece the coordinates of the piece to check
 @param card the move card to test with
 @param currentPlayer pointer to the current player structure
 @return 1 if valid moves exist, 0 if no valid moves
*/

int hasValidMovesWithCard(coordinates piece, moveCard card, player *currentPlayer) {
    int i;
    
    for (i = 0; i < card.moves; i++) {
        coordinates testMove;
        testMove.x = piece.x + card.validMoves[i].x;
        testMove.y = piece.y + card.validMoves[i].y;
        
        if (moveIsValid(testMove, piece, card, currentPlayer)) {
            return 1;
        }
    }
    return 0;
}

/*
 Prompts user for piece coordinates and validates the selection
 Precondition: currentPlayer is a valid player pointer
 @param currentPlayer pointer to the current player structure
 @return the validated coordinates of the selected piece
*/

coordinates getPieceFromUser(player *currentPlayer) {
    coordinates chosenPiece;
    
    do {
        printf("\nPlease indicate the coordinates of the pawn that you want to use");
        printf("\nX COORDINATE (0-4): ");
        while (scanf("%d", &chosenPiece.x) != 1 || chosenPiece.x < 0 || chosenPiece.x > 4) {
            printf("Invalid input! Please enter a value between 0 and 4: ");
            while (getchar() != '\n');
        }

        printf("Y COORDINATE (0-4): ");
        while (scanf("%d", &chosenPiece.y) != 1 || chosenPiece.y < 0 || chosenPiece.y > 4) {
            printf("Invalid input! Please enter a value between 0 and 4: ");
            while (getchar() != '\n');
        }
        
        if (validPiece(&chosenPiece, currentPlayer) != 1) {
            printf("Invalid piece! Please select one of your pawns.\n");
        }
    } while (validPiece(&chosenPiece, currentPlayer) != 1);
    
    return chosenPiece;
}

/*
 Prompts user for target coordinates and validates the move
 Precondition: chosenPiece is valid coordinates, chosenCard is valid, currentPlayer is valid
 @param chosenPiece the coordinates of the piece being moved
 @param chosenCard the move card being used
 @param currentPlayer pointer to the current player structure
 @return the validated target coordinates
*/

coordinates getTargetFromUser(coordinates chosenPiece, moveCard chosenCard, player *currentPlayer) {
    coordinates targetPosition;
    
    //get target position
    printf("\nWhere do you want to move your pawn?");
    printf("\nX COORDINATE (0-4): ");
    while (scanf("%d", &targetPosition.x) != 1 || targetPosition.x < 0 || targetPosition.x > 4) {
        printf("Invalid input! Please enter a value between 0 and 4: ");
        while (getchar() != '\n');
    }
    
    printf("Y COORDINATE (0-4): ");
    while (scanf("%d", &targetPosition.y) != 1 || targetPosition.y < 0 || targetPosition.y > 4) {
        printf("Invalid input! Please enter a value between 0 and 4: ");
        while (getchar() != '\n');
    }

    //validate the move
    while (!moveIsValid(targetPosition, chosenPiece, chosenCard, currentPlayer)) {
        printf("\nInvalid move! Please try again.\n");
        showPossibleMoves(chosenPiece, chosenCard, currentPlayer);
        
        printf("\nX COORDINATE (0-4): ");
        while (scanf("%d", &targetPosition.x) != 1 || targetPosition.x < 0 || targetPosition.x > 4) {
            printf("Invalid input! Please enter a value between 0 and 4: ");
            while (getchar() != '\n');
        }
        
        printf("Y COORDINATE (0-4): ");
        while (scanf("%d", &targetPosition.y) != 1 || targetPosition.y < 0 || targetPosition.y > 4) {
            printf("Invalid input! Please enter a value between 0 and 4: ");
            while (getchar() != '\n');
        }
    }
    
    return targetPosition;
}

/*
 Allows player to change card selection if current card has no valid moves
 Precondition: currentPlayer is valid, cardChoice and chosenCard are valid pointers
 @param currentPlayer pointer to the current player structure
 @param cardChoice pointer to the card selection variable
 @param chosenCard pointer to the chosen card structure
 @return 1 if card was changed, 0 if no change occurred
*/

int handleCardChange(player *currentPlayer, int *cardChoice, moveCard *chosenCard) {
    char choice;
    
    printf("\nPlease choose a different piece or press 'c' to change card: ");
    scanf(" %c", &choice);
    
    if (choice == 'c' || choice == 'C') {
        printf("\nWhich card do you want to use instead? (1 or 2): ");
        scanf("%d", cardChoice);
        
        while (*cardChoice != 1 && *cardChoice != 2) {
            printf("Invalid choice! Please enter 1 or 2: ");
            scanf("%d", cardChoice);
        }
        
        *chosenCard = getChosenCard(currentPlayer, *cardChoice);
        printf("You have chosen the card: %s\n", chosenCard->moveName);
        return 1; 
    }
    
    return 0; 
}

/*
 Ensures player selects a piece that has valid moves with the chosen card
 Precondition: currentPlayer is valid, chosenCard and cardChoice are valid pointers
 @param currentPlayer pointer to the current player structure
 @param chosenCard pointer to the chosen card structure
 @param cardChoice pointer to the card selection variable
 @return coordinates of a piece that has valid moves
*/

coordinates selectValidPieceAndCard(player *currentPlayer, moveCard *chosenCard, int *cardChoice) {
    coordinates chosenPiece;
    int hasValidMoves = 0;
    
    // Loop until a valid pawn with valid moves is chosen
    do {
        chosenPiece = getPieceFromUser(currentPlayer);
        
        printf("\nChecking available moves for this piece...");
        hasValidMoves = hasValidMovesWithCard(chosenPiece, *chosenCard, currentPlayer);
        
        if (hasValidMoves) {
            showPossibleMoves(chosenPiece, *chosenCard, currentPlayer);
        } else {
            printf("\nNo valid moves available for this piece with this card.");
            
            // Try to change card if no valid moves
            if (handleCardChange(currentPlayer, cardChoice, chosenCard)) {
                hasValidMoves = hasValidMovesWithCard(chosenPiece, *chosenCard, currentPlayer);
                if (hasValidMoves) {
                    showPossibleMoves(chosenPiece, *chosenCard, currentPlayer);
                }
            }
        }
        
    } while (!hasValidMoves);
    
    return chosenPiece;
}

/*
 Checks if target position captures opponent's arc temple and updates count
 Precondition: targetPosition is valid coordinates, opponent is valid player pointer
 @param targetPosition the destination coordinates of the move
 @param opponent pointer to the opponent player structure
 @return none (void function)
*/

void captureArcTemple(coordinates targetPosition, player *opponent)
{
    if (targetPosition.x == opponent->arcTemple.x && targetPosition.y == opponent->arcTemple.y){
        opponent->nArcTemple = 0;
    }


    
}

/*
 Stores a move's target position in the player's move history array
 Precondition: targetPosition is valid coordinates, currentPlayer is valid player pointer
 @param targetPosition the destination coordinates of the completed move
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void storeMove(coordinates targetPosition, player *currentPlayer)
{
    currentPlayer->movesMade[currentPlayer->nMovesMade] = targetPosition;
    currentPlayer->nMovesMade += 1;
}

/*
 Displays all moves made by the current player in chronological order
 Precondition: currentPlayer is valid player pointer with valid name and move history
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void showMovesMade(player *currentPlayer)
{
    int i;
    printf("\nMoves made by %s:\n", currentPlayer->name);
    for (i = 0; i < currentPlayer->nMovesMade; i++) {
        printf("Move %d: (%d, %d)\n", i + 1, currentPlayer->movesMade[i].x, currentPlayer->movesMade[i].y);
    }
}

/*
 Performs the complete move including captures, coordinate updates, and card rotation
 Precondition: all parameters are valid and move has been validated
 @param targetPosition the destination coordinates
 @param chosenPiece the piece being moved
 @param currentPlayer pointer to the current player structure
 @param opponent pointer to the opponent player structure
 @param board the 5x5 game board array
 @param sideCard pointer to the side card structure
 @param cardChoice the index of the card being used
 @return none (void function)
*/

void executeMove(coordinates targetPosition, coordinates chosenPiece, player *currentPlayer, 
                player *opponent, char board[][fiveXfive], moveCard *sideCard, int cardChoice) {
    

    //delete opponent piece if present at target position
    deletePawn(targetPosition, opponent, board);

    //sets arctemple to  if piece captures arcTemple
    captureArcTemple(targetPosition, opponent);
    
    //update coordinates and board
    updateCoordinates(targetPosition, &chosenPiece, currentPlayer, board);

    //store the move in player's history
    storeMove(targetPosition, currentPlayer); 
    
    //rotate the used card with the side card
    rotateCards(currentPlayer, cardChoice - 1, sideCard, board);
    
    printf("\nMove successful!\n");
}

/*
 Displays a colored message indicating whose turn it is
 Precondition: currentPlayer is a valid player pointer with color property
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void printColoredMessage(player *currentPlayer)
{
    if (strcmp(currentPlayer->color, "blue") == 0) {
        printf("\033[1;34m"); //blue
    } else if (strcmp(currentPlayer->color, "red") == 0) {
        printf("\033[1;31m"); //red
    }
    printf("\n%s's turn!\n", currentPlayer->name);
    printf("\033[0m"); //reset color
}

/*
 Validates that card choice is either 1 or 2, prompts for re-entry if invalid
 Precondition: cardChoice is an integer
 @param cardChoice the card selection to validate
 @return none (void function)
*/

void validateCard(int cardChoice){
    while (cardChoice != 1 && cardChoice != 2) {
        printf("Invalid choice! Please enter 1 or 2: ");
        scanf("%d", &cardChoice);
    }
}

/*
 Displays the coordinates of all regular pawns for the current player
 Precondition: currentPlayer is a valid player pointer
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void showRegPawn(player *currentPlayer)
{
    int i;
    printf("Regular pawns: ");
    for (i = 0; i < currentPlayer->nPawns; i++) {
        printf("(%d, %d) ", currentPlayer->pawns[i].x, currentPlayer->pawns[i].y);
    }
}

/*
 Displays the coordinates of the master pawn for the current player
 Precondition: currentPlayer is a valid player pointer
 @param currentPlayer pointer to the current player structure
 @return none (void function)
*/

void showMasterPawn(player *currentPlayer)
{
    printf("\nMaster pawn: (%d, %d)\n", currentPlayer->masterPawn.x, currentPlayer->masterPawn.y);
    printf("\n");
}

/*
 Manages a complete player turn including card selection, piece movement, and validation
 Precondition: all parameters are valid structures and arrays
 @param currentPlayer pointer to the current player structure
 @param opponent pointer to the opponent player structure
 @param board the 5x5 game board array
 @param sideCard pointer to the side card structure
 @return none (void function)
*/

void playerTurn(player *currentPlayer, player *opponent, char board[][fiveXfive], moveCard *sideCard) {
    int cardChoice;
    moveCard chosenCard;
    coordinates chosenPiece;
    coordinates targetPosition;

    //print colored turn message
    printColoredMessage(currentPlayer);

    //get card choice from player
    cardChoice = getCardChoice(currentPlayer);
    chosenCard = getChosenCard(currentPlayer, cardChoice);
    
    printf("\nYou have chosen the card: %s\n", chosenCard.moveName);
    
    //display player's pieces
    displayPlayerPieces(currentPlayer);

    //select a valid piece and potentially change card if needed
    chosenPiece = selectValidPieceAndCard(currentPlayer, &chosenCard, &cardChoice);

    //get target position from user
    targetPosition = getTargetFromUser(chosenPiece, chosenCard, currentPlayer);

    //execute the move
    executeMove(targetPosition, chosenPiece, currentPlayer, opponent, board, sideCard, cardChoice);
}

/*
 Determines if either player has won by losing master pawn or arc temple
 Precondition: Player1 and Player2 are valid player pointers
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @return 1 if Player1 wins, 2 if Player2 wins, 0 if no winner yet
*/

int checkWinner(player *Player1, player *Player2) {
    //if player 1 lost master pawn or arc temple, player 2 wins
    if (Player1->nMasterPawn == 0 || Player1->nArcTemple == 0) {
        return 2; // Player 2 wins
    }
    //if player 2 lost master pawn or arc temple, player 1 wins
    if (Player2->nMasterPawn == 0 || Player2->nArcTemple == 0) {
        return 1; //player 1 wins
    }
    //no winner yet
    return 0;
}

/*
 Controls the main game loop with alternating turns until a winner is determined
 Precondition: all parameters are valid and properly initialized
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @param inGameCards array of cards being used in the current game
 @param sideCard pointer to the side card structure
 @param board the 5x5 game board array
 @return none (void function)
*/

//pass into menu
void gameFunction(player *Player1, player *Player2, moveCard inGameCards[], moveCard *sideCard, char board[][fiveXfive]) {
    int winner = 0;
    int currentPlayer = 0; //0 for player1, 1 for player2

    
    //runs on a while loop conditions are while (nMasterPawn == 1 and arcTemple == 1) for both players
    while (Player1->nMasterPawn == 1 && Player1->nArcTemple == 1 &&
           Player2->nMasterPawn == 1 && Player2->nArcTemple == 1) {

        system("cls"); //clear the console
        showUI(board, Player1, Player2, sideCard); //show the initial game UI

        //player turning system function
        if (currentPlayer == 0) {
            playerTurn(Player1, Player2, board, sideCard);
        } else {
            playerTurn(Player2, Player1, board, sideCard);
        }

        //winning condition function
        winner = checkWinner(Player1, Player2);
        if (winner == 1) {
            printf("\n%s wins!\n", Player1->name);
        }
        else if (winner == 2) {
            printf("\n%s wins!\n", Player2->name);
        }

        currentPlayer = switchPlayer(currentPlayer);
    }
}

/*
 Displays a numbered list of all available move cards
 Precondition: cards is a valid array of moveCard structures
 @param cards array of all move cards to display
 @return none (void function)
*/

void printCards(moveCard cards[]){
    int i;
    printf("\nAvailable Cards:\n");
    for (i = 0; i < numCards; i++) {
        printf("%d: %s\n", i + 1, cards[i].moveName);
    }
}

/*
 Shows detailed information about a specific move card including its grid pattern
 Precondition: card is a valid moveCard structure
 @param card the move card to display details for
 @return none (void function)
*/

void printCardDetails(moveCard card) {
    int i, j;
    printf("\nCard Name: %s\n", card.moveName);
    
    for (i = 0; i < fiveXfive; i++) {
        for (j = 0; j < fiveXfive; j++) {
            printf("%c", card.moveBoard[i][j]);
        }
        printf("\n");
    }
    
}

/*
 Allows user to view details of specific cards by entering card numbers
 Precondition: cards is a valid array of moveCard structures
 @param cards array of all available move cards
 @return none (void function)
*/

void accessCard(moveCard cards[]){
    int userPick;

    do {
        printf("\nEnter the card number you want to access (1-16) (-1) to exit: ");
        scanf("%d", &userPick);

        printCardDetails(cards[userPick-1]);
    } while (userPick != -1);
}

/*
 Processes menu selections and calls appropriate functions for each option
 Precondition: all parameters are valid structures and arrays
 @param choice the user's menu selection
 @param cards array of all move cards
 @param inGameCards array for cards used in current game
 @param sideCard pointer to the side card structure
 @param Player1 pointer to player 1 structure
 @param Player2 pointer to player 2 structure
 @param board the 5x5 game board array
 @return none (void function)
*/

void handleMenu(int choice, moveCard cards[], moveCard inGameCards[], moveCard *sideCard, player *Player1, player *Player2, char board[][fiveXfive]){

    int start;
    start = 0;

    if (validateChoice(choice, 5) != 1){
            while (validateChoice(choice, 5) != 1){
                printf("\nInvalid Choice!\n\n");
                printf("CHOICE: ");
                scanf("%d", &choice);
            }
    }
        else {
            switch (choice) {
               case 1:
                    shuffleCards(cards); //shuffle cards
                    drawPlayerCard(cards, Player1, Player2);  //draw cards for players
                    drawSideCard(cards, sideCard); //draw side card
                    initializePlayers(Player1, Player2, board); //initialize player values
                    
                    calculatePlayerCardDisplacements(Player1, Player2, board); //calculate displacements for player cards
                    
                    //calculate displacement for side card
                    getValidDisplacement(sideCard, board, "red");
                    
                    printf("\nCARDS HAVE BEEN SHUFFLED:\n");
                    printCards(cards);

                    printf("\nPress 1 to start the game: ");

                    while(scanf("%d", &start) != 1){
                        printf("Invalid input! Please enter a 1 to proceed: ");
                        while (getchar() != '\n'); //clear input buffer
                    }

                    printf("What is Player 1's name? ");
                    scanf("%s", Player1->name);

                    printf("What is Player 2's name? ");
                    scanf("%s", Player2->name);

                    gameFunction(Player1, Player2, inGameCards, sideCard, board); //main game function

                    break;
                case 2:
                    printCards(cards);
                    accessCard(cards);
                    break;
                case 3:
                    printf("\n\033[1;31m==IN DEVELOPMENT!==\033[0m\n");
                    break;
                case 4:
                    printf("\n\n\033[1;33mDeveloped by: Melangelo Guanzon - S11, 2025\033[0m\n");
                    break;
                case 0:
                    printf("BYE! SEE YOU SOON!");
            }
        }
}

