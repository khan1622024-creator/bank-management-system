#include<stdio.h>
#include<stdlib.h>
#include<time.h>
int difficulty;
#define board_size 3
typedef struct{
    int player;
    int computer;
    int draw;
}Score;
Score score = {.player = 0, .computer = 0, .draw = 0};
void input_difficulty();
void print_board(char board[board_size][board_size]);
void clear_screen();
int check_win(char board[board_size][board_size], char player);
int check_draw(char board[board_size][board_size]);
void player_move(char board[board_size][board_size], char player);
void computer_move(char board[board_size][board_size], char player);
void play_game();
int main(){
    srand(time(NULL));
    int choice;
    do{
    input_difficulty();
    play_game();
    printf("\nDo you want to play again(1/2): ");
    scanf("%d", &choice);
    }while(choice == 1);
    printf("\nThanks for playing");
}
void play_game(){
    
    char board[board_size][board_size] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };
    char current_player = rand() % 2 == 0 ? 'X' : 'O';
    while(1){
        print_board(board);
        if(current_player == 'X'){
            player_move(board, 'X');
            print_board(board);
            if(check_win(board, 'X')){
                score.player++;
                print_board(board);
                printf("\nyou have won.");
                return;
            }
            current_player = 'O';
        }
        if(current_player == 'O'){
            computer_move(board, 'O');
            print_board(board);
            if(check_win(board, 'O')){
                score.computer++;
                print_board(board);
                printf("\nI win.");
                return;
            }
            current_player = 'X';
        }
        if(check_draw(board)){
            
            print_board(board);
            score.draw++;
            printf("\nIt's a draw. ");
            return; 
        }
    }
    print_board(board);
}
void player_move(char board[board_size][board_size], char player){
    int row, col;
    do{
        printf("\nPlayer %c's turn :", player);
        printf("\nEnter row and column(1-3) for %c's turn: ", player);
        scanf("%d", &row);
        scanf("%d", &col);
        row--; col--;
    }while((row<0 || col<0 || row>2 || col>2 || board[row][col] != ' '));
    
    board[row][col] = player;
}
void computer_move(char board[board_size][board_size], char player){
    for(int i=0; i<board_size; i++){
        for(int j=0; j<board_size; j++){
            if(board[i][j]  == ' '){
                board[i][j] = 'O';
                if(check_win(board, 'O')){
                    return ;
                }
                board[i][j] = ' ';
            }
        }
    }
    for(int i=0; i<board_size; i++){
        for(int j=0; j<board_size; j++){
            if(board[i][j] == ' '){
                board[i][j] = 'X';
                if(check_win(board, 'X')){
                    board[i][j] = 'O';
                    return ;
                }
                board[i][j] = ' ';
            }
        }

    }
    if(difficulty == 2){
        
        if(board[1][1] == ' '){
            board[1][1] = 'O';
            return ;
        }
        board[1][1] == ' ';
        int arr[4][2] = {
            {0,0},
            {0,2},
            {2,0},
            {2,2},
        };
        for(int i=0; i<board_size; i++){
            if(board[arr[i][0]][arr[i][1]] == ' '){
                board[arr[i][0]][arr[i][1]] = 'O';
                return;
            }
        }    
    }
    for(int i=0; i<board_size; i++){
        for(int j=0; j<board_size; j++){
            if(board[i][j] == ' '){
                board[i][j] = 'O';
                return;
            }
        }
    }
}
int check_draw(char board[board_size][board_size]){
    for(int i=0; i<board_size; i++){
        for(int j=0; j<board_size; j++){
            if(board[i][j] == ' '){
                return 0;
            }
        }
    }
    return 1;
}
int check_win(char board[board_size][board_size], char player){
    for(int i=0; i<board_size; i++){
        for(int j=0; j<board_size; j++){
            if(board[i][0] == player && board[i][1] == player && board[i][2] == player ){
                return 1;
            }
            if(board[0][j] == player && board[1][j] == player && board[2][j] == player ){
                return 1;
            }
            if(board[0][0] == player && board[1][1] == player && board[2][2] == player ){
                return 1;
            }
            if(board[0][2] == player && board[1][1] == player && board[2][0] == player ){
                return 1;
            }
        }    
        
    }
    return 0;
}
void input_difficulty(){
    while(1){
        printf("\nSelect difficulty level: ");
        printf("\n1.medium level");
        printf("\n2.High level");
        printf("\nEnter your choice(1/2): ");
        scanf("%d", &difficulty);
        if(difficulty != 1 && difficulty != 2){
            printf("\nIncorrect choice");
        }
        else{
            break;
        }
    }
}
void print_board(char board[board_size][board_size]){
    clear_screen();
    printf(" SCORE - player %d, computer %d, draw %d", score.player, score.computer,score.draw);
    printf("\nTic-Tac_Toe\n");
    for(int i=0; i<board_size; i++){
        printf("\n");
        for(int j=0; j<board_size; j++){
            printf(" %c ", board[i][j]);
            if( j <board_size - 1){
                printf("|");
            }
        }
        if(i <board_size -1){
            printf("\n---+---+---");
        }
    }
}
void clear_screen(){
    #ifdef _WIN32
    system("cls");
    #endif
}