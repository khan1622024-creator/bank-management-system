#include<stdio.h>


int puzzle[9][9] = {

    {3 , 0 , 0 , 0 , 2 , 0 , 0 , 7 , 0},
    {9 , 0 , 0 , 5 , 0 , 0 , 0 , 1 , 4},
    {0 , 1 , 6 , 3 , 7 , 0 , 0 , 0 , 8},
    {2 , 0 , 0 , 8 , 0 , 0 , 0 , 0 , 1},
    {5 , 0 , 0 , 0 , 4 , 1 , 8 , 0 , 0},
    {0 , 8 , 9 , 0 , 0 , 0 , 0 , 5 , 0},
    {0 , 0 , 5 , 0 , 1 , 0 , 2 , 8 , 0},
    {0 , 4 , 0 , 0 , 0 , 6 , 0 , 9 , 3},
    {7 , 3 , 1 , 0 , 8 , 2 , 0 , 0 , 0},
};
void print(int puzzle[9][9]);
int valid_puzzle(int puzzle[9][9], int row, int col, int val);
int solver(int puzzle[9][9], int row, int col);

int main(){
    print(puzzle);
    if(solver( puzzle, 0, 0)){
        printf("\nThe puzzle is solved. ");
        print(puzzle);
        return 1;

    }
    else{
        printf("\nThe puzzle cannot solve.");
    }
    return 0;
}

int solver(int puzzle[9][9], int row, int col){

    if(col==9){
        if(row == 8){
            return 1;
        }
        row++;
        col = 0;
    }
    if(puzzle[row][col]>0){
        return solver( puzzle,  row, col+1);
    }
    for(int i=1; i<=9; i++){
        if(valid_puzzle(puzzle, row, col, i)){
            puzzle[row][col] = i;
            if(solver(puzzle, row, col + 1)){
                return 1;
            }
            puzzle[row][col] = 0;
            
        }
    }
    return 0;
}

int valid_puzzle(int puzzle[9][9], int row, int col, int val){
    for(int i=0; i<9; i++){
        if(puzzle[row][i] == val){
            return 0;
        }
    }    
    for(int i=0; i<9; i++){
        if(puzzle[i][col] == val){
            return 0;
        }
    }
    int r = row - row % 3;
    int c = col - col % 3;
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            if(puzzle[r+i][c+j] == val){
                return 0;
            }
        }
        
    }
    return 1;
}


void print(int puzzle[9][9]){
    printf("\n****Sudoku solver****");
    printf("\n+-------+-------+-------+");
    for(int row=0; row<9; row++){
        if(row % 3 == 0 && row != 0){
            printf("\n|-------+-------+-------|");
        }
        printf("\n");
        for(int col=0; col<9; col++){
            if(col % 3 == 0){
                printf("| ");
            }
            if(puzzle[row][col] == 0){
                printf("  ");
            }
            else{
            printf("%d " , puzzle[row][col] );
            }
            
            
        }
        printf("|");
    }

    
    printf("\n+-------+-------+-------+");
}
