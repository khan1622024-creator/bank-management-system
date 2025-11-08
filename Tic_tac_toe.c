#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define X 'X'
#define O 'O'
int difficulty;
typedef struct{
    int player;
    int computer;
    int draw;
}Score;
Score score = {.player = 0, .computer = 0, .draw = 0};
void input();
void print(char board[3][3]);
void clear_screen();
int check_players(char board[3][3], char player);
int check_draw(char board[3][3]);
void play_game();
void player_move(char board[3][3], char player);
void computer_move(char board[3][3], char player);
int is_valid_move(char board[3][3], int row, int col);
int main(){
    srand(time(NULL));
    int choice;
    input();
    do{
        play_game();
        printf("\nDo you want to play again(1/2): ");
        scanf("%d", &choice);
    } while(choice == 1);
    printf("\nThanks for playing.");
}
void play_game(){
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '},
    };
    char current_player = rand() % 2 == 0 ? 'X' : 'O';
    print(board);
    while(1){
        if(current_player == X){
            player_move(board, X);
            print(board);
            if(check_players(board, X)){
                score.player++;
                print(board);
                printf("\nyou have won. ");
                break;
            }
            current_player = O;
        }
        else{
            computer_move(board, O);
            print(board);
            if(check_players(board, O)){
                score.computer++;
                print(board);
                printf("\nI won.");
                break;
            }
            current_player = X;
        }
        if(check_draw(board)){
            score.draw++;
            print(board);
            printf("\nIt's a draw. ");
            break;
        }  
    }
}
int is_valid_move(char board[3][3], int row, int col){
    return !(row<0 || col<0||
            row>2 || col>2 ||
            board[row][col] != ' ');
    
}
void player_move(char board[3][3], char player){
    int count = 0, x, y;
    for(int i=0; i<3 ; i++){
        for(int j=0; j<3; j++){
            if(board[i][j] == ' '){
                count++;
                x = i;
                y = j;
            }    
        }
    }
    if(count == 1){
        board[x][y] = player;
        return;
    }
    int row, col;
    do{
        printf("\nPlayer %c's turn.", player);
        printf("\nEnter row and column (1-3) for %c: ", player);
        scanf("%d", &row);
        scanf("%d", &col);
        
    } while(!is_valid_move(board, row-1, col-1));
    row--; col--;
    board[row][col] = player;
}
void computer_move(char board[3][3], char player){
    for(int i=0; i<3 ;i++){
        for(int j=0; j<3; j++){
            if(board[i][j] == ' '){
                board[i][j] = O;
                if(check_players(board, O)){
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    for(int i=0; i<3 ;i++){
        for(int j=0; j<3; j++){
            if(board[i][j] == ' '){
                board[i][j] = X;
                if(check_players(board, X)){
                    board[i][j] = O;
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    if(difficulty == 2){
        if(board[1][1] == ' '){
            board[1][1] = O;
            return;
        }
        int corner[4][2]= {
            {0, 0},
            {0, 2},
            {2, 0},
            {2, 2}
        };
        for(int i=0; i<4; i++){
            if(board[corner[i][0]][corner[i][1]] == ' '){
                board[corner[i][0]][corner[i][1]] = O;
                return;
            }
        }
    }
    for(int i=0; i<3 ;i++){
        for(int j=0; j<3; j++){
            if(board[i][j] == ' '){
                board[i][j] = O;
                return;
            }
        }
    }

}

int check_players(char board[3][3], char player){
    // for(int i=0; i<3; i++){
    //     if(board[i][0] =='X' && board[i][1] =='X' && board[i][2]=='X'){
    //         printf("\nyou wins. ");
    //     }
    //     else if((board[i][0] == 'O' && board[i][1] == 'O' && board[i][2]) == 'O'){
    //         printf("\nI win.");
    //     }
    //     for(int j=0; j<3; j++){
    //         if(board[0][j] =='X' && board[1][j] == 'X' && board[2][j] == 'X'){
    //             printf("\nyou wins.");
    //         }
    //         else if((board[0][j] == 'O' && board[1][j] == 'O' && board[2][j]) == 'O'){
    //             printf("\nI win");
    //         }
    //         else if(board[i][j] == 'X'){
    //             printf("\nyou wins.");
    //         }
    //         else if(board[i][j] == 'O'){
    //             printf("\nI win");
    //         }
    //         else if((board[0][3] && board[1][2] && board[2][0]) == 'X'){
    //             printf("\nyou wins.");
    //         }
    //         else if((board[0][3] && board[1][2] && board[2][0]) == 'O'){
    //             printf("\nI win.");
    //         }
    //     }
    // }
    for(int i=0; i<3; i++){
        if(board[i][0] == player && board[i][1] == player && board[i][2] == player){
            return 1;
        }
        if(board[0][i] == player && board[1][i] == player && board[2][i] == player){
            return 1;
        }
        if((board[0][0] == player && board[1][1] == player && board[2][2] == player) || 
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)){
            return 1;
        
        }
        
    }
    return 0;
}
int check_draw(char board[3][3]){
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            if(board[i][j] == ' '){
                return 0;
            }
        }
    }
    return 1;
}
void print(char board[3][3]){
    clear_screen();
    printf("\nScore - player X: %d, computer: %d, draw: %d", score.player, score.computer, score.draw);
    printf("\nTic Tac Toe\n");
    for(int i=0; i<3; i++){
        printf("\n");
        for(int j=0; j<3; j++){
            printf(" %c ", board[i][j]);
            if(j<2){
                printf("|");
            }
        }
        if(i < 2){
        printf("\n---+---+---");
    }

    }
}
void clear_screen(){
    #ifdef _WIN32
    system("cls");
    #endif
}
void input(){
    while(1){
        printf("\nSelect difficulty level: ");
        printf("\n1. Human (standard)");
        printf("\n2. God (Impossible to win)");
        printf("\nEnter your choice(1/2): ");
        scanf("%d", &difficulty);
        if(difficulty != 1 && difficulty != 2){
            printf("\nIncorrect choice enter (1/2)");

        }
        else{
            break;
        }
    }
}