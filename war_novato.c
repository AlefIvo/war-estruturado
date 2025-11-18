#include <stdio.h>
#include <string.h>

// Definição da estrutura Territorio
// Esta struct armazena as informações básicas de cada território no jogo War
typedef struct {
    char nome[30];  // Nome do território (ex: "Brasil", "Argentina")
    char cor[10];   // Cor do exército que controla o território
    int tropas;     // Quantidade de tropas presentes no território
} Territorio;

// Função para cadastrar os territórios
// Recebe um vetor de territórios e preenche com dados fornecidos pelo usuário
void cadastrarTerritorios(Territorio territorios[], int quantidade) {
    printf("\n===== CADASTRO DE TERRITORIOS =====\n");
    
    for (int i = 0; i < quantidade; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);
        
        // Leitura do nome do território
        printf("Digite o nome do territorio: ");
        scanf(" %[^\n]", territorios[i].nome);  // Lê string com espaços
        
        // Leitura da cor do exército
        printf("Digite a cor do exercito: ");
        scanf(" %[^\n]", territorios[i].cor);
        
        // Leitura da quantidade de tropas
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);
    }
}

// Função para exibir os dados dos territórios cadastrados
// Percorre o vetor e imprime as informações de forma organizada
void exibirTerritorios(Territorio territorios[], int quantidade) {
    printf("\n\n===== TERRITORIOS CADASTRADOS =====\n");
    printf("%-20s %-15s %-10s\n", "TERRITORIO", "COR", "TROPAS");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < quantidade; i++) {
        printf("%-20s %-15s %-10d\n", 
               territorios[i].nome, 
               territorios[i].cor, 
               territorios[i].tropas);
    }
    printf("==================================================\n\n");
}

int main() {
    // Declaração do vetor de structs que armazenará 5 territórios
    Territorio territorios[5];
    int quantidadeTerritorios = 5;
    
    // Mensagem de boas-vindas
    printf("========================================\n");
    printf("    JOGO WAR - CADASTRO DE TERRITORIOS  \n");
    printf("========================================\n");
    printf("Bem-vindo ao sistema de cadastro do War!\n");
    printf("Voce ira cadastrar %d territorios.\n", quantidadeTerritorios);
    
    // Chamada da função para cadastrar os territórios
    cadastrarTerritorios(territorios, quantidadeTerritorios);
    
    // Chamada da função para exibir os territórios cadastrados
    exibirTerritorios(territorios, quantidadeTerritorios);
    
    printf("Cadastro concluido com sucesso!\n");
    
    return 0;
}

/*
 * COMENTÁRIOS EXPLICATIVOS:
 * 
 * 1. STRUCT TERRITORIO:
 *    - Agrupa três informações relacionadas em uma única estrutura
 *    - char nome[30]: armazena até 29 caracteres + '\0'
 *    - char cor[10]: armazena a cor do exército
 *    - int tropas: número inteiro para quantidade de tropas
 * 
 * 2. TYPEDEF:
 *    - Permite usar "Territorio" em vez de "struct Territorio"
 *    - Simplifica declarações de variáveis
 * 
 * 3. VETOR DE STRUCTS:
 *    - Territorio territorios[5] cria 5 posições na memória
 *    - Cada posição armazena uma struct completa
 * 
 * 4. ENTRADA DE DADOS:
 *    - scanf(" %[^\n]") lê strings com espaços
 *    - O espaço antes de % ignora caracteres em branco residuais
 * 
 * 5. LAÇO FOR:
 *    - Percorre o vetor para cadastrar e exibir dados
 *    - Usa índice i de 0 a quantidade-1
 * 
 * 6. MODULARIZAÇÃO:
 *    - Funções separadas para cadastro e exibição
 *    - Facilita manutenção e reutilização do código
 * 
 * EXEMPLOS DE ENTRADA:
 * - Nome: Brasil
 * - Cor: Azul
 * - Tropas: 10
 */