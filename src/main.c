#include "raylib.h"
#include <stdlib.h> 
#include <time.h> // For random number generation
#include <stdio.h> //For file I/O operations


#define GRID_SIZE 4     //defines a 4x4 grid
#define NUM_CARDS 16    //Total number of cards(8 pairs) 

typedef struct {   //Structure to represent a memory card
    int id;  //Unique ID for the card pair
    bool matched; //Flag to indicate if the card has been matched
    bool revealed; //Flag to indicate if the card is currently revealed
    Color color; //Color of the card
} Card;

//Enumertaion for different game screens
typedef enum GameScreen {LOGO =0, TITLE,TUTORIAL, GAMEPLAY, ENDING , CONFIRM_RESTART} GameScreen; 

// Function to shuffle the cards randomly using a basic shuffling algorithm (fisher-yates)
void ShuffleCards(Card* cards, int size){
    for (int i=0; size && i < size - 1; i++){
        int j= i + rand() / (RAND_MAX / (size - i) + 1); //Generate a random index
        Card temp = cards[i]; //Swap the current card with a random one
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

//Function to reset the game state by initializing the cards, setting all pairs to unmatched,unrevealed and shuffling them
void ResetGame(Card* cards,int* matchedPairs, int*firstCard, int* secondCard, bool* waiting , float*timer){
     Color colors [NUM_CARDS /2 ]= {GREEN, PINK ,RED,LIME,ORANGE,PURPLE,YELLOW,BROWN}; //Colors of the pairs of cards
     for (int i=0; i< NUM_CARDS/2; i++){
        //Initialize pairs of cards
         cards[i*2].id =i;
         cards[i*2].matched = false;
         cards[i*2].revealed = false;
         cards [i*2].color = colors[i];

         cards [i*2 +1 ].id = i;
         cards [i*2 +1 ].matched = false;
         cards [i*2 +1 ].revealed = false;
         cards [i*2 +1 ].color = colors[i]; //Assign pairs of colors 
    }

    //Reset game state variables
    *matchedPairs = 0;
    *firstCard = -1;
    *secondCard = -1;
    *waiting =false;
    *timer = 0.0f;

    ShuffleCards(cards,NUM_CARDS); //Shuffle the cards

}

//Function to load the high score (fastest time) from a file
float LoadHighScore(){
    FILE *file = fopen("highscore.txt","r"); //Open the high score file for reading
    float highscore = 9999.0f; //Initialize with a large value
    if (file){
        fscanf(file, "%f", &highscore); //Read the high score from the file
        fclose(file);
    }
    return highscore;    
}

//Function to save the high score to a file
void SaveHighScore(float highscore){
    FILE *file = fopen("highscore.txt", "w"); //Open the high score file for writing
    if (file){
        fprintf(file, "%.2f", highscore); //Write the high score to the file
        fclose(file);
    }
}


int main(void) {
    const int screenWidth = 800; //Screen width of the game window
    const int screenHeight = 600; //Screen Height of the game window
    InitWindow(screenWidth, screenHeight, "Memory Card Game"); //Initialize the game window

    GameScreen currentScreen = LOGO; //Sets the inital screen to LOGO
    int framesCounter = 0; //Frame counter for the LOGO screen

    Card cards [NUM_CARDS]; //Initailze cards with pairs
    int firstCard = -1; //Index of the first revealed card
    int secondCard = -1;  //Index of the second revealed card
    int matchedPairs = 0; //Counter for matched pairs
    bool waiting = false; //Flag to indicate if the game is waiting to flip back unmatched cards 
    float waitTime = 0.0f; //Timer for waiting period
    float timer = 0.0f; //Game timer
     
    ResetGame(cards, &matchedPairs,&firstCard,&secondCard, &waiting , &timer ); //Reset the game state
    
    float highscore= LoadHighScore(); //Load high score from file
    srand(time(NULL));  //Seed random number generator

    SetTargetFPS(60);  //Set frame rate

    while (!WindowShouldClose()){  //Main game loop
        switch (currentScreen){
            case LOGO: //Displays a loading screen for 2 seconds
                 framesCounter++;
                 if (framesCounter>120){//When the frames counter exceeds 120 frames(2s),move to the Main Menu
                    currentScreen = TITLE;
                 }
                 break;

            case TITLE: //Displays the Main Menu of the game with options to start the game or view the tutorial
                if (IsKeyPressed(KEY_ENTER)){ //Press Enter to start
                    currentScreen = GAMEPLAY;
                }else if(IsKeyPressed(KEY_T)){ //Press T for the tutorial
                   currentScreen = TUTORIAL;
                }   
                break; 

            case TUTORIAL: //Displays the tutorial 
                if (IsKeyPressed(KEY_ENTER)){  //Press Enter to return to the Main Menu
                    currentScreen = TITLE;
                }
                break;

            case GAMEPLAY: //Handles the main gameplay, card matching logic and the restarting option
                timer += GetFrameTime(); //Update the game timer

                if(waiting){
                   waitTime += GetFrameTime();
                   if (waitTime > 1.0f){ //Unmatched cards will flip back after 1 second
                       if (cards[firstCard].id == cards[secondCard].id){ //Checks for matched pairs
                           cards[firstCard].matched = true;
                           cards[secondCard].matched = true;
                           matchedPairs++;
                       } else{
                           cards[firstCard].revealed = false;
                           cards[secondCard].revealed = false;
                       }

                       //Reset the card selection
                       firstCard = -1; 
                       secondCard = -1;
                       waiting = false;
                       waitTime = 0.0f;

                    }
                }

                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !waiting){ //Flips the cards if clicked
                    Vector2 mousePosition = GetMousePosition(); //Get the mouse position
                    int row = mousePosition.y / (screenHeight/ GRID_SIZE); //Calculate the row based on the mouse position
                    int col = mousePosition.x / (screenWidth/ GRID_SIZE); //Calculate the column based on the mouse position
                    int index = row * GRID_SIZE + col;  //Calculate the index of the card

                    if (!cards[index].revealed){ //If the card is not revealed, reveal the card
                        cards[index].revealed = true; 
                        if (firstCard == -1){ //1st card being revealed in a pair should be set as the 1st card
                            firstCard = index;
                        } else if(secondCard == -1){ //2nd card being revealed in a pair should be set as the 2nd card
                            secondCard = index;
                            waiting = true; //Set the waiting flag to true to start the matching check
                        }
                    }
                }
                if (matchedPairs == NUM_CARDS/2){ //Check if all pairs are matched
                    if (timer < highscore){ //If all pairs are matched less than the current fastest time,update the fastest time
                        highscore = timer;
                        SaveHighScore(highscore);
                    }
                    currentScreen = ENDING; //Move to the end screen
                }

                //Press R to restart the game
                if (IsKeyPressed(KEY_R)){
                    currentScreen = CONFIRM_RESTART;
                }    
                break;

            case ENDING: //Displays the end screen with options to play again and the timings
                if (IsKeyPressed(KEY_ENTER)){ //Press Enter to return to the Main Menu with the cards reset and reshuffled
                    ResetGame(cards,&matchedPairs,&firstCard,&secondCard,&waiting,&timer);
                    currentScreen= TITLE;
                }
                break; 

            case CONFIRM_RESTART: //Displays when the player wants to restart the game asking for confirmation to restart,with options to confirm or cancel
                DrawRectangle(0,0, screenHeight, screenWidth, Fade(RAYWHITE,0.8f));
                DrawText ("Are you sure you want to restart?", screenWidth/2 -200, screenHeight/2-60,20,BLUE);
                DrawText ("All progress will be lost.", screenWidth/2 -150, screenHeight/2-20,20,BLUE);
                DrawText ("Press Y to confirm, N to cancel", screenWidth/2 -180, screenHeight/2 + 20, 20,BLUE);   
                if (IsKeyPressed(KEY_Y)){ //Press Y to restart the game
                    ResetGame(cards,&matchedPairs,&firstCard,&secondCard,&waiting ,&timer);
                    currentScreen= GAMEPLAY;
                } 
                if (IsKeyPressed(KEY_N)){ //Press N to continue with the game
                    currentScreen = GAMEPLAY;
                }
                break;  

            default:
                break;
        }
      
    
    //Draws the appropriate screen based on the current game state
    BeginDrawing(); //Begin drawing on the screen
    ClearBackground(RAYWHITE);

        switch (currentScreen){
            case LOGO: //Screen for logo
                DrawText("Game Loading", 20,20,40,BLUE);
                DrawText("Wait for 2 seconds..", 290,220,20,BLUE);
                break;

            case TITLE: //Screen for the Main Page
                DrawRectangle(0,0, screenWidth, screenHeight,WHITE);
                DrawText("Memory Card Game",20,20,40,BLUE);
                DrawText("Press ENTER to start",120,220,20,DARKBLUE);
                DrawText("Press T for tutorial",120,260,20,DARKBLUE);
                DrawText(TextFormat("Fastest Time: %.2f",highscore),20,70,30, DARKBLUE);
                break;

            case TUTORIAL: //Screen for the tutorial
                DrawRectangle(0,0, screenWidth, screenHeight,WHITE);
                DrawText("Tutorial",20,20,40,BLUE);
                DrawText("Match all pairs of cards by clicking on them in the shortest time possible.",20,80,20,SKYBLUE);
                DrawText("Press R to restart the game.",20,120,20,SKYBLUE);
                DrawText("Press Enter to return to the Main Page",20,220,20,BLUE);
                break;  

            case GAMEPLAY:  //Screen for the card game  
                for (int i= 0; i < GRID_SIZE; i++) {
                    for (int j = 0; j< GRID_SIZE; j++){
                        int index = i* GRID_SIZE + j; //Calculate the index of the card based on its row and column
                        Rectangle cardRect = {
                            j * (screenWidth / GRID_SIZE),
                            i * (screenHeight / GRID_SIZE),
                            screenHeight /GRID_SIZE - 10, //Set the height of the card
                            screenWidth /GRID_SIZE - 10  //Set the width of the card

                        };
                        if (cards[index].revealed || cards[index].matched){
                            DrawRectangleRec(cardRect, cards[index].color); //Draw the card with its assigned color if it is matched or revealed
                            DrawText(TextFormat("%d", cards[index].id), cardRect.x +20,cardRect.y + 20,40,DARKBROWN); //Display the card ID on the card
                        } else{
                            DrawRectangleRec(cardRect,BLUE); //Draw the card with a default blue color if it is unmatched or unrevealed
                        }

                        //Highlight the cards when the mouse is over the cards
                        Vector2 mousePosition = GetMousePosition();
                        if (CheckCollisionPointRec(mousePosition, cardRect)){
                            DrawRectangleLinesEx(cardRect, 5, DARKBLUE); //Highlight with blue border
                        }
                    }

                }
                DrawText(TextFormat("Fastest Time:%.2f",highscore),20,60,30,DARKBLUE); //Display fastest time
                DrawText(TextFormat("Time : %.2f", timer), 20,100,30,BLACK); //Display current time
                break;

            case ENDING: //Screen for the end of the game
                DrawRectangle(0,0,screenWidth, screenHeight,BLUE);
                DrawText("Game Over!", screenWidth/2 - 60, screenHeight/2 -20,40, BLACK);
                DrawText(TextFormat("Fastest Time:%.2f",highscore),20,60,30,GREEN);
                DrawText(TextFormat("Time : %.2f", timer), 20,100,30,SKYBLUE);
                DrawText("Press Enter to Play Again", 20, screenHeight - 60,30, DARKBLUE);
                break;
            
            case CONFIRM_RESTART: //Screen for when the user wants to restart the game
                DrawRectangle(0,0, screenHeight, screenWidth, Fade(RAYWHITE,0.8f));
                DrawText ("Are you sure you want to restart?", screenWidth/2 -200, screenHeight/2-60,20,BLUE);
                DrawText ("All progress will be lost.", screenWidth/2 -150, screenHeight/2-20,20,BLUE);
                DrawText ("Press Y to confirm, N to cancel", screenWidth/2 -180, screenHeight/2 +20,20,BLUE); 
                break;

            default:
                break;

        }

        EndDrawing();// End drawing on the screen
    }   
    
    CloseWindow(); //Close the game window
    return 0; //Exit the program
}