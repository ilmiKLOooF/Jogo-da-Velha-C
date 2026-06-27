#include <stdio.h>

char game();
int verify(char player, char table[3][3]);
void printGame(char table[3][3]);

int main() {
    
    printf("Bem vindo ao Jogo da Velha em C!\n\n");
    int run = 1;
    int input;

    while (run == 1) {
        printf("Escolha uma opção: \n");
        printf("1. Jogar\n2. Sair\n::");
        scanf("%d", &input);
        switch (input) {
            case 1:
                game();
                break;
            case 2:
                run = 0;
                break;
        }
    }

    return 0;
}

char game() {
    char table[3][3] = {{'-', '-', '-'}, {'-', '-', '-'}, {'-', '-', '-'}};
    int run = 1;
    int coluna = -1;
    int linha = -1;
    char turn = 'X';
    
    while (run == 1) {
        printf("Turno de %c\n\n", turn);
        printGame(table);
        // Pegar linhas e colunas
        do {
            printf("Escolha uma linha(1-3): ");
            scanf("%d", &linha);
        } while (!(linha >= 1 && linha <= 3));
        linha -= 1;
        do {
            printf("Escolha uma coluna(1-3): ");
            scanf("%d", &coluna);
        } while (!(coluna >= 1 && coluna <= 3));
        coluna -=1;
        // Verificacao e aprovacao do movimento
        if (table[linha][coluna] == '-') {
            table[linha][coluna] = turn;
        }

        if (verify(turn, table) == 1) {
            printf("%c ganhou\n", turn);
            printGame(table);
            run = 0;
            break;
        }

        // Trocar turno
        if (turn == 'X') {
            turn = 'O';
        } else {
            turn = 'X';
        }

        
    }
}

int verify(char player, char table[3][3]) {
    int counter = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (table[i][j] == player) {
                counter++;
            } else {
                counter = 0;
                break;
            }
        }
        if (counter == 3) {
            return 1;
        }
    }

    for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (table[j][i] == player) {
                    counter++;
                } else {
                    counter = 0;
                    break;
                }
            }
            if (counter == 3) {
                return 1;
            }
        }

        for (int i = 0; i < 3; i++) {
            if (table[i][i] == player) {
                counter++;
            } else {
                counter = 0;
                break;
            }
            
            if (counter == 3) {
                return 1;
            }
        }

        if (table[0][2] == player && table[1][1] == player && table[2][0] == player) {
            return 1;
        }

    return 0;

}

void printGame(char table[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }
}