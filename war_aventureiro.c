#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da estrutura Territorio
// Armazena as informações de cada território do jogo War
typedef struct {
    char nome[30];  // Nome do território
    char cor[10];   // Cor do exército que controla
    int tropas;     // Quantidade de tropas no território
} Territorio;

// Função para cadastrar territórios com alocação dinâmica
// Parâmetros:
//   - territorios: ponteiro para o vetor de territórios
//   - quantidade: número de territórios a cadastrar
void cadastrarTerritorios(Territorio* territorios, int quantidade) {
    printf("\n===== CADASTRO DE TERRITORIOS =====\n");
    
    for (int i = 0; i < quantidade; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);
        
        printf("Digite o nome do territorio: ");
        scanf(" %[^\n]", territorios[i].nome);
        
        printf("Digite a cor do exercito: ");
        scanf(" %[^\n]", territorios[i].cor);
        
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);
    }
}

// Função para exibir todos os territórios cadastrados
// Parâmetros:
//   - territorios: ponteiro para o vetor de territórios
//   - quantidade: número de territórios a exibir
void exibirTerritorios(Territorio* territorios, int quantidade) {
    printf("\n\n===== MAPA DE TERRITORIOS =====\n");
    printf("%-5s %-20s %-15s %-10s\n", "ID", "TERRITORIO", "COR", "TROPAS");
    printf("--------------------------------------------------------\n");
    
    for (int i = 0; i < quantidade; i++) {
        printf("%-5d %-20s %-15s %-10d\n", 
               i + 1,
               territorios[i].nome, 
               territorios[i].cor, 
               territorios[i].tropas);
    }
    printf("========================================================\n\n");
}

// Função para simular um ataque entre dois territórios
// Usa ponteiros para modificar diretamente os territórios (passagem por referência)
// Parâmetros:
//   - atacante: ponteiro para o território atacante
//   - defensor: ponteiro para o território defensor
void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n===== INICIANDO BATALHA =====\n");
    printf("%s (%s) ataca %s (%s)\n", 
           atacante->nome, atacante->cor, 
           defensor->nome, defensor->cor);
    
    // Verifica se o atacante tem tropas suficientes
    if (atacante->tropas < 2) {
        printf("\nATAQUE FALHOU! %s precisa de pelo menos 2 tropas para atacar.\n", 
               atacante->nome);
        return;
    }
    
    // Simula rolagem de dados (1 a 6)
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;
    
    printf("\n Dados lancados:\n");
    printf("   Atacante: %d\n", dadoAtacante);
    printf("   Defensor: %d\n", dadoDefensor);
    
    // Determina o resultado da batalha
    if (dadoAtacante > dadoDefensor) {
        printf("\n VITORIA DO ATACANTE!\n");
        
        // Atacante conquista o território
        // Transfere metade das tropas do atacante para o território conquistado
        int tropasTranferidas = atacante->tropas / 2;
        
        printf("\n--- Resultado da Conquista ---\n");
        printf("%s foi conquistado por %s!\n", defensor->nome, atacante->cor);
        printf("Tropas transferidas: %d\n", tropasTranferidas);
        
        // Atualiza o defensor (território conquistado)
        strcpy(defensor->cor, atacante->cor);  // Muda a cor para o atacante
        defensor->tropas = tropasTranferidas;  // Define as tropas transferidas
        
        // Atualiza o atacante (mantém metade das tropas)
        atacante->tropas -= tropasTranferidas;
        
    } else {
        printf("\n VITORIA DO DEFENSOR!\n");
        printf("%s defendeu seu territorio com sucesso!\n", defensor->nome);
        
        // Atacante perde uma tropa
        atacante->tropas--;
        printf("O atacante perdeu 1 tropa. Tropas restantes: %d\n", 
               atacante->tropas);
    }
    
    printf("=============================\n");
}

// Função para liberar a memória alocada dinamicamente
// Parâmetros:
//   - territorios: ponteiro para o vetor de territórios
void liberarMemoria(Territorio* territorios) {
    free(territorios);
    printf("\n[Memoria liberada com sucesso]\n");
}

// Função para exibir o menu de opções
void exibirMenu() {
    printf("\n===== MENU WAR ESTRUTURADO =====\n");
    printf("1. Exibir mapa de territorios\n");
    printf("2. Atacar territorio\n");
    printf("3. Sair do jogo\n");
    printf("================================\n");
    printf("Escolha uma opcao: ");
}

int main() {
    // Inicializa o gerador de números aleatórios
    // time(NULL) usa o horário atual como semente
    srand(time(NULL));
    
    int quantidadeTerritorios;
    
    printf("========================================\n");
    printf("  JOGO WAR - SISTEMA DE ATAQUE V2.0    \n");
    printf("========================================\n");
    
    // Solicita a quantidade de territórios
    printf("\nQuantos territorios deseja cadastrar? ");
    scanf("%d", &quantidadeTerritorios);
    
    // Valida a entrada
    if (quantidadeTerritorios < 2) {
        printf("\nERRO: Eh necessario pelo menos 2 territorios para o jogo.\n");
        return 1;
    }
    
    // ALOCAÇÃO DINÂMICA DE MEMÓRIA usando calloc
    // calloc aloca memória e inicializa tudo com zero
    // Sintaxe: calloc(quantidade, tamanho_de_cada_elemento)
    Territorio* territorios = (Territorio*) calloc(quantidadeTerritorios, sizeof(Territorio));
    
    // Verifica se a alocação foi bem-sucedida
    if (territorios == NULL) {
        printf("\nERRO: Falha ao alocar memoria!\n");
        return 1;
    }
    
    printf("\n[Memoria alocada com sucesso para %d territorios]\n", 
           quantidadeTerritorios);
    
    // Cadastra os territórios
    cadastrarTerritorios(territorios, quantidadeTerritorios);
    
    // Loop principal do jogo
    int opcao;
    do {
        exibirMenu();
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                // Exibir mapa
                exibirTerritorios(territorios, quantidadeTerritorios);
                break;
                
            case 2: {
                // Atacar território
                int idAtacante, idDefensor;
                
                exibirTerritorios(territorios, quantidadeTerritorios);
                
                printf("\nDigite o ID do territorio ATACANTE: ");
                scanf("%d", &idAtacante);
                
                printf("Digite o ID do territorio DEFENSOR: ");
                scanf("%d", &idDefensor);
                
                // Valida os IDs
                if (idAtacante < 1 || idAtacante > quantidadeTerritorios ||
                    idDefensor < 1 || idDefensor > quantidadeTerritorios) {
                    printf("\nERRO: IDs invalidos!\n");
                    break;
                }
                
                if (idAtacante == idDefensor) {
                    printf("\nERRO: Um territorio nao pode atacar a si mesmo!\n");
                    break;
                }
                
                // Verifica se são da mesma cor (não pode atacar aliado)
                if (strcmp(territorios[idAtacante-1].cor, 
                          territorios[idDefensor-1].cor) == 0) {
                    printf("\nERRO: Nao pode atacar um territorio aliado (mesma cor)!\n");
                    break;
                }
                
                // Realiza o ataque usando ponteiros
                // &territorios[i] pega o endereço do território
                atacar(&territorios[idAtacante-1], &territorios[idDefensor-1]);
                
                break;
            }
                
            case 3:
                printf("\n=== FIM DO JOGO ===\n");
                printf("Obrigado por jogar War Estruturado!\n");
                break;
                
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
        
    } while (opcao != 3);
    
    // LIBERAÇÃO DE MEMÓRIA
    // Muito importante para evitar memory leaks (vazamento de memória)
    liberarMemoria(territorios);
    
    return 0;
}