#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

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



void drawOnBoard(board b, int figType){
    int row, column;
    
    
    switch(figType){
        case 1:
            row = rand() % 18 + 1, column = rand() % 78 + 1;
            if(b[row][column] == ' '){
                b[row][column] = asterisk;
                
            }
            break;
        case 2:
            row = rand() % 16 + 1, column = rand() % 76 + 1;
            if(b[row][column] == ' ' && b[row][column-1] == ' ' && b[row][column+1] == ' ' && b[row+1][column] == ' ' && b[row-1][column] == ' ' ){
                
                for(int i = 0;i < 3;i++){
                    for(int j = 0;j < 3;j++){
                        if(plus[i][j] != ' ')b[i+row-1][j+column-1] = plus[i][j];
                    }
                }
                
            }
            break;

        case 3:
            row = rand() % 16 + 1, column = rand() % 76 + 1;
            if(b[row][column] == ' ' && b[row-1][column-1] == ' ' && b[row+1][column+1] == ' ' && b[row+1][column-1] == ' ' && b[row-1][column+1] == ' ' ){
                for(int i = 0;i < 3;i++){
                    for(int j = 0;j < 3;j++){
                        if(x[i][j] != ' ')b[i+row-1][j+column-1] = x[i][j];
                    }
                }
                
            }
            break;
        case 4:
            int randomFigure = (rand() % 3) + 1;
            //printf("%d\n",randomFigure);
            drawOnBoard(b,randomFigure);
            
            break;
        default:
            printf("Not a valid option");
            break;
    
    }

}
   
void freeBoard(board b){

    if(b == NULL) return;
    for(int i = 0;i < ROWS - 1;i++){
        free(b[i]);
    }
    free(b);
}

void menu(){
    board b = createBoard();
    int option,qty, again,count = 0;
    //has to be here the time
    srand(time(NULL));
    printf("=====PROGRAMA GERADOR DE OBRA DE ARTE=====\n");
    printf("Escolha o tipo de figura que deseja desenhar!\n");
    printf("1 - asterisco simples.\n");
    printf("2 - simbolo de soma com asteriscos.\n");
    printf("3 - letra X com asteriscos.\n");
    printf("4 - figuras aleatorias.\n");
    printf("5 - L com asteriscos\n");
    printf("Opção de desenho desejada: ");
    scanf("%d",&option);
    printf("Digite o numero de figuras desejadas: ");
    scanf("%d",&qty);
    if(qty > 100)printf("Maximo de imagens: 100, exibindo 100 imagens\n");qty = 100;
    for(int i = 0;i < qty;i++){
        drawOnBoard(b,option);
    }
    printBoard(b);

    
    do{
        b = createBoard();
        printf("Deseja um novo quadro? \n");
        scanf("%d",&again);
        for(int i = 0;i < qty;i++){
            drawOnBoard(b,option);
        }
        printBoard(b);

    } while (again == 1);
    
    
    freeBoard(b);


}





int main(){

    menu();
    
    return 0;
}