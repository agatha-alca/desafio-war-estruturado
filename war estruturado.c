#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

void mostrarMapa(Territorio *territorios);
void atacar(Territorio *atacante, Territorio *defensor);

int main() {
    //para números aleatórios:
    srand(time(NULL));

    Territorio *territorios = (Territorio*)malloc(5*sizeof(Territorio));

    //Registro dos territórios
    printf("Vamos cadastrar os 5 territorios iniciais do nosso mundo.\n");
    for (int i=0; i<5; i++){
        printf("\n--- Cadastrando Territorio %d ---\n", i+1);

        printf("Nome do Territorio: ");
        scanf("%s", territorios[i].nome);

        printf("Cor do Exercito (ex: Azul, Verde): ");
        scanf("%s", territorios[i].cor);

        printf("Numero de Tropas: ");
        scanf("%d", &territorios[i].tropas);
    }
    printf("\nCadastro inicial concluido com sucesso!\n");

    //Loop de ataque inicia
    int atacante, defensor;
    while (1){
        mostrarMapa(territorios);

        printf("\n--- FASE DE ATAQUE ---\n");
        printf("Escolha o territorio atacante (1 a 5, ou 0 para sair): ");
        scanf("%d", &atacante);

        if (atacante == 0){
            free(territorios);
            printf("\nJogo encerrado e memoria liberada. Ate a proxima!");
            return 0;
        } 

        printf("Escolha o territorio defensor (1 a 5): ");
        scanf("%d", &defensor);

        atacar(&territorios[atacante-1], &territorios[defensor-1]);
    }
}

//Exibe todos os territórios, exércitos e número de tropas
void mostrarMapa(Territorio *territorios){
    printf("\n=================================\n  MAPA DO MUNDO - ESTADO ATUAL  \n=================================\n");
    for (int i=0; i<5; i++){
        printf("%d. %s (%s, Tropas: %d)\n", i+1, territorios[i].nome, territorios[i].cor, territorios[i].tropas);
    }
}

//Realiza a rolagem de dados, atualiza tropas perdidas e conquistas de territorio
void atacar(Territorio *atacante, Territorio *defensor){
    int roll_atacante, roll_defensor;
    
    //Dados são rolados e armazenados em suas respectivas variáveis
    roll_atacante = (rand() % 6)+1;
    roll_defensor = (rand() % 6)+1;

    //Resultados são exibidos
    printf("\n--- RESULTADO DA BATALHA ---\n");
    printf("O atacante %s rolou um dado e tirou: %d\n", atacante->nome, roll_atacante);
    printf("O defensor %s rolou um dado e tirou: %d\n", defensor->nome, roll_defensor);
    //Perdedor perde tropas
    if (roll_atacante > roll_defensor){
        printf("VITORIA DO ATAQUE! O defensor perdeu 1 tropa.\n");
        defensor->tropas--;
    } else if (roll_atacante < roll_defensor){
        printf("VITORIA DA DEFESA! O atacante perdeu 1 tropa.\n");
        atacante->tropas--;
    } else {
        printf("EMPATE! Ambos perderam 1 tropa.\n");
        atacante->tropas--;
        defensor->tropas--;
    }

    //Condicional: território atacante/defensor é conquistado
    if (atacante->tropas <= 0){
        printf("CONQUISTA! O territorio %s foi dominado pelo Exercito %s!\n", atacante->nome, defensor->cor);
        strcpy(atacante->cor, defensor->cor);
        atacante->tropas = defensor->tropas/2;
        defensor->tropas /= 2;
    }

    if (defensor->tropas <= 0){
        printf("CONQUISTA! O territorio %s foi dominado pelo Exercito %s!\n", defensor->nome, atacante->cor);
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas/2;
        atacante->tropas /= 2;
    }
}
