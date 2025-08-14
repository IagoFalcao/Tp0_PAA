#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ROWS 20
#define COLUMNS 80
#define MAX_FIGURES 100
typedef char **board;

char empty[3][3] = {{' ',' ',' '},{' ',' ',' '},{' ',' ',' '}};
char x[3][3] = {{'*',' ','*'},{' ','*',' '},{'*',' ','*'}};
char plus[3][3] = {{' ','*',' '},{'*','*','*'},{' ','*',' '}};
char asterisk = '*';
board createBoard(){
    
    //this malloc would simulate a two dimensional array, by a one dimensional allocated one
    // board b = (int *) malloc (COLUMNS * ROWS * sizeof(int));
    

    //this aproach is more robust, but is what i need to represent a truly two dimensional array
    //to represent the image
    board b = (char **) malloc (ROWS * sizeof (char *));
    if(b == NULL) return NULL;
    for( int i = 0;i < ROWS;i ++){
        b[i] = malloc(COLUMNS * sizeof(char));
    
        // handle the allocation fault for columns here
        if(b[i] == NULL) {
            for(int j = 0; j < i; j++)
                free(b[j]); 
            free(b);
            return NULL;
        }
    }
    //fill it with empty strings
    for(int i = 0; i < ROWS;i++){
        for(int j = 0;j < COLUMNS; j++){
            b[i][j] =' ';
        }
    }

    //sec to fill the board
    /* Try to improve this logic later*/
    for(int i = 0;i < ROWS; i ++){
        b[i][0] = '|';
        b[i][COLUMNS - 1] = '|';
    }
    for(int j = 0;j < COLUMNS; j++){
        b[0][j] = '-';
        b[ROWS - 1][j] = '-';
    }

    return b;
}
/*
%s to print(given a int error):
This will cause a segmentation fault because printf will try to read past the memory address of the single character.
*/
void printBoard(board b){
    for(int i = 0;i < ROWS;i++){
        for(int j = 0;j < COLUMNS;j++){
            printf("%c",b[i][j]);
        }
        printf("\n");
    }
}

void drawOnBoard(board b, int figType,int qty){
    bool drew = false;

    if(qty > 0){
        while(qty > 0){

             int i = rand() % ROWS - 1, j = rand() % COLUMNS - 1;
    
            switch(figType){
                case 1:
                    if(b[i][j] == ' '){
                        b[i][j] = asterisk;
                        drew = true;
                    }else drawOnBoard(b,1,qty);
                case 2:
                    if(b[i][j] == ' ' && b[i-1][j-1] == ' ' && b[i+1][j+1] == ' ' && b[i+1][j-1] == ' ' && b[i-1][j+1] == ' ' ){
                        //gemini idea: use one for and do memcpy for each row, using just one for
                        //do the for go trought the starting row 3 times
                        //it just copies the whole line to paste it, dont iterate throught the colums
                        for(int p = 0;p < 3;p++){
                            memcpy(&b[i + p][j],&plus[p][0],3 * sizeof(char));
                        }
                        drew = true;
                }else drew = false;

                case 3:
                    if(b[i][j] == ' ' && b[i-1][j-1] == ' ' && b[i+1][j+1] == ' ' && b[i+1][j-1] == ' ' && b[i-1][j+1] == ' ' ){
                        for(int q = 0;q < 3;q++){
                            memcpy(&b[i + q][j],&x[q][0], 3 * sizeof(char));
                        }
                    drew = true;

            }else drew = false;
            if(drew) qty--;
            }
        }
    }else if(qty <= 0){

    }
   
}

void menu(){
    int option,qty;
    printf("=====PROGRAMA GERADOR DE OBRA DE ARTE=====\n");
    printf("Escolha o tipo de figura que deseja desenhar!\n");
    printf("1 - asterisco simples.\n");
    printf("2 - simbolo de soma com asteriscos.\n");
    printf("3 - letra X com asteriscos.\n");
    printf("4 - figuras aleatorias.\n");
    printf("5 - L com asteriscos\n");
    printf("Opção de desenho desejada");
    scanf("%d",&option);
    printf("Digite o numero de figuras desejadas\n");
    scanf("%d",&qty);





}

void freeBoard(board b){

    if(b == NULL) return;
    for(int i = 0;i < ROWS - 1;i++){
        free(b[i]);
    }
    free(b);
}




int main(){

    board b = createBoard();
    
    drawOnBoard(b,1,5);
    printBoard(b);
    freeBoard(b);
    return 0;
}