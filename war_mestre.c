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

// Definição da estrutura Jogador
// Armazena as informações de cada jogador do jogo
typedef struct {
    char cor[10];   // Cor do exército do jogador
    char* missao;   // Missão estratégica (alocada dinamicamente)
} Jogador;

// ==================== FUNÇÕES DE TERRITÓRIO ====================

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
// Usa passagem por valor (apenas leitura)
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

// ==================== FUNÇÕES DE MISSÃO ====================

// Função para atribuir uma missão aleatória ao jogador
// Usa alocação dinâmica com malloc e passagem por referência
// Parâmetros:
//   - destino: ponteiro para ponteiro onde a missão será armazenada
//   - missoes: array de strings com as missões disponíveis
//   - totalMissoes: quantidade de missões disponíveis
void atribuirMissao(char** destino, char* missoes[], int totalMissoes) {
    // Sorteia uma missão aleatória
    int indiceMissao = rand() % totalMissoes;
    
    // Aloca memória dinamicamente para armazenar a missão
    // strlen retorna o tamanho da string + 1 para o '\0'
    *destino = (char*)malloc(strlen(missoes[indiceMissao]) + 1);
    
    // Verifica se a alocação foi bem-sucedida
    if (*destino == NULL) {
        printf("\nERRO: Falha ao alocar memoria para a missao!\n");
        exit(1);
    }
    
    // Copia a missão sorteada para o espaço alocado
    strcpy(*destino, missoes[indiceMissao]);
}

// Função para exibir a missão de um jogador
// Usa passagem por valor (apenas leitura)
// Parâmetros:
//   - cor: cor do jogador
//   - missao: string com a missão do jogador
void exibirMissao(char* cor, char* missao) {
    printf("\n+------------------------------------------+\n");
    printf("| MISSAO DO JOGADOR %-22s |\n", cor);
    printf("+------------------------------------------+\n");
    printf("| %-40s |\n", missao);
    printf("+------------------------------------------+\n");
}

// Função para verificar se a missão de um jogador foi cumprida
// Implementa 5 tipos diferentes de missões
// Parâmetros:
//   - missao: string com a missão do jogador
//   - territorios: ponteiro para o vetor de territórios
//   - quantidade: número de territórios no mapa
//   - corJogador: cor do jogador que terá a missão verificada
// Retorno:
//   - 1 se a missão foi cumprida
//   - 0 se a missão ainda não foi cumprida
int verificarMissao(char* missao, Territorio* territorios, int quantidade, char* corJogador) {
    // MISSÃO 1: Conquistar 3 territórios seguidos
    if (strstr(missao, "3 territorios seguidos") != NULL) {
        int sequencia = 0;
        int maxSequencia = 0;
        
        for (int i = 0; i < quantidade; i++) {
            if (strcmp(territorios[i].cor, corJogador) == 0) {
                sequencia++;
                if (sequencia > maxSequencia) {
                    maxSequencia = sequencia;
                }
            } else {
                sequencia = 0;
            }
        }
        
        if (maxSequencia >= 3) {
            printf("\n*** MISSAO CUMPRIDA: 3 territorios seguidos conquistados! ***\n");
            return 1;
        }
    }
    
    // MISSÃO 2: Conquistar todos os territórios
    if (strstr(missao, "todos os territorios") != NULL) {
        int todosConquistados = 1;
        
        for (int i = 0; i < quantidade; i++) {
            if (strcmp(territorios[i].cor, corJogador) != 0) {
                todosConquistados = 0;
                break;
            }
        }
        
        if (todosConquistados) {
            printf("\n*** MISSAO CUMPRIDA: Todos os territorios conquistados! ***\n");
            return 1;
        }
    }
    
    // MISSÃO 3: Acumular 20 tropas no total
    if (strstr(missao, "20 tropas") != NULL) {
        int totalTropas = 0;
        
        for (int i = 0; i < quantidade; i++) {
            if (strcmp(territorios[i].cor, corJogador) == 0) {
                totalTropas += territorios[i].tropas;
            }
        }
        
        if (totalTropas >= 20) {
            printf("\n*** MISSAO CUMPRIDA: 20 tropas acumuladas! (Total: %d) ***\n", totalTropas);
            return 1;
        }
    }
    
    // MISSÃO 4: Eliminar todas as tropas vermelhas
    if (strstr(missao, "tropas vermelhas") != NULL) {
        int existeVermelho = 0;
        
        for (int i = 0; i < quantidade; i++) {
            if (strcmp(territorios[i].cor, "vermelho") == 0 || 
                strcmp(territorios[i].cor, "Vermelho") == 0) {
                existeVermelho = 1;
                break;
            }
        }
        
        if (!existeVermelho) {
            printf("\n*** MISSAO CUMPRIDA: Todas as tropas vermelhas eliminadas! ***\n");
            return 1;
        }
    }
    
    // MISSÃO 5: Controlar 5 territórios
    if (strstr(missao, "5 territorios") != NULL) {
        int contador = 0;
        
        for (int i = 0; i < quantidade; i++) {
            if (strcmp(territorios[i].cor, corJogador) == 0) {
                contador++;
            }
        }
        
        if (contador >= 5) {
            printf("\n*** MISSAO CUMPRIDA: 5 territorios controlados! ***\n");
            return 1;
        }
    }
    
    return 0;  // Missão não cumprida
}

// ==================== FUNÇÕES AUXILIARES ====================

// Função para liberar a memória alocada dinamicamente
// Parâmetros:
//   - territorios: ponteiro para o vetor de territórios
//   - jogadores: ponteiro para o vetor de jogadores
//   - numJogadores: quantidade de jogadores
void liberarMemoria(Territorio* territorios, Jogador* jogadores, int numJogadores) {
    // Libera a memória dos territórios
    if (territorios != NULL) {
        free(territorios);
    }
    
    // Libera a memória das missões de cada jogador
    for (int i = 0; i < numJogadores; i++) {
        if (jogadores[i].missao != NULL) {
            free(jogadores[i].missao);
        }
    }
    
    // Libera a memória do array de jogadores
    if (jogadores != NULL) {
        free(jogadores);
    }
    
    printf("\n[Memoria liberada com sucesso]\n");
}

// Função para exibir o menu de opções do jogo
void exibirMenu() {
    printf("\n===== MENU WAR ESTRUTURADO - NIVEL MESTRE =====\n");
    printf("1. Exibir mapa de territorios\n");
    printf("2. Exibir missoes dos jogadores\n");
    printf("3. Atacar territorio\n");
    printf("4. Sair do jogo\n");
    printf("===============================================\n");
    printf("Escolha uma opcao: ");
}

// ==================== FUNÇÃO PRINCIPAL ====================

int main() {
    // Inicializa o gerador de números aleatórios
    // time(NULL) usa o horário atual como semente
    srand(time(NULL));
    
    int quantidadeTerritorios;
    int numJogadores;
    
    printf("========================================\n");
    printf("  JOGO WAR - MISSOES ESTRATEGICAS V3.0 \n");
    printf("========================================\n");
    
    // ===== CONFIGURAÇÃO DOS TERRITÓRIOS =====
    
    printf("\nQuantos territorios deseja cadastrar? ");
    scanf("%d", &quantidadeTerritorios);
    
    // Valida a entrada
    if (quantidadeTerritorios < 2) {
        printf("\nERRO: Eh necessario pelo menos 2 territorios para o jogo.\n");
        return 1;
    }
    
    // ALOCAÇÃO DINÂMICA DE MEMÓRIA usando calloc
    // calloc aloca memória e inicializa tudo com zero
    Territorio* territorios = (Territorio*) calloc(quantidadeTerritorios, sizeof(Territorio));
    
    // Verifica se a alocação foi bem-sucedida
    if (territorios == NULL) {
        printf("\nERRO: Falha ao alocar memoria para territorios!\n");
        return 1;
    }
    
    printf("\n[Memoria alocada com sucesso para %d territorios]\n", 
           quantidadeTerritorios);
    
    // Cadastra os territórios
    cadastrarTerritorios(territorios, quantidadeTerritorios);
    
    // ===== CONFIGURAÇÃO DOS JOGADORES E MISSÕES =====
    
    printf("\n\nQuantos jogadores participarao do jogo? ");
    scanf("%d", &numJogadores);
    
    // Valida a entrada
    if (numJogadores < 2) {
        printf("\nERRO: Eh necessario pelo menos 2 jogadores para o jogo.\n");
        liberarMemoria(territorios, NULL, 0);
        return 1;
    }
    
    // ALOCAÇÃO DINÂMICA para os jogadores usando malloc
    Jogador* jogadores = (Jogador*) malloc(numJogadores * sizeof(Jogador));
    
    if (jogadores == NULL) {
        printf("\nERRO: Falha ao alocar memoria para jogadores!\n");
        liberarMemoria(territorios, NULL, 0);
        return 1;
    }
    
    printf("\n[Memoria alocada com sucesso para %d jogadores]\n", numJogadores);
    
    // Define as missões estratégicas disponíveis
    // Array de strings com 5 missões diferentes
    char* missoes[] = {
        "Conquistar 3 territorios seguidos",
        "Conquistar todos os territorios do mapa",
        "Acumular 20 tropas no total",
        "Eliminar todas as tropas vermelhas",
        "Controlar 5 territorios simultaneamente"
    };
    int totalMissoes = 5;
    
    // Cadastra os jogadores e atribui missões
    printf("\n===== CADASTRO DE JOGADORES =====\n");
    for (int i = 0; i < numJogadores; i++) {
        printf("\n--- Jogador %d ---\n", i + 1);
        printf("Digite a cor do exercito: ");
        scanf(" %[^\n]", jogadores[i].cor);
        
        // Atribui uma missão aleatória usando alocação dinâmica
        // Passa o endereço do ponteiro para a função modificá-lo
        atribuirMissao(&jogadores[i].missao, missoes, totalMissoes);
        
        // Exibe a missão atribuída
        exibirMissao(jogadores[i].cor, jogadores[i].missao);
    }
    
    // Exibe o mapa inicial
    exibirTerritorios(territorios, quantidadeTerritorios);
    
    // ===== LOOP PRINCIPAL DO JOGO =====
    
    int opcao;
    int jogoAtivo = 1;
    int rodada = 1;
    
    while (jogoAtivo) {
        printf("\n\n========== RODADA %d ==========\n", rodada);
        
        exibirMenu();
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                // Exibir mapa de territórios
                exibirTerritorios(territorios, quantidadeTerritorios);
                break;
                
            case 2:
                // Exibir missões dos jogadores
                printf("\n===== MISSOES DOS JOGADORES =====\n");
                for (int i = 0; i < numJogadores; i++) {
                    exibirMissao(jogadores[i].cor, jogadores[i].missao);
                }
                break;
                
            case 3: {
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
                
                // Realiza o ataque usando ponteiros (passagem por referência)
                // &territorios[i] pega o endereço do território
                atacar(&territorios[idAtacante-1], &territorios[idDefensor-1]);
                
                // VERIFICAÇÃO DE MISSÕES após cada ataque
                printf("\n===== VERIFICANDO MISSOES =====\n");
                for (int i = 0; i < numJogadores; i++) {
                    if (verificarMissao(jogadores[i].missao, territorios, 
                                       quantidadeTerritorios, jogadores[i].cor)) {
                        // Jogador completou a missão!
                        printf("\n");
                        printf("************************************************\n");
                        printf("*                                              *\n");
                        printf("*            !!!  VITORIA  !!!                 *\n");
                        printf("*                                              *\n");
                        printf("************************************************\n");
                        printf("\nO jogador %s completou sua missao:\n", jogadores[i].cor);
                        printf("\"%s\"\n", jogadores[i].missao);
                        printf("\n=== FIM DO JOGO ===\n");
                        
                        jogoAtivo = 0;  // Encerra o loop
                        break;
                    }
                }
                
                if (jogoAtivo) {
                    printf("\nNenhum jogador completou sua missao ainda.\n");
                }
                
                rodada++;
                break;
            }
                
            case 4:
                printf("\n=== FIM DO JOGO ===\n");
                printf("Obrigado por jogar War Estruturado - Nivel Mestre!\n");
                jogoAtivo = 0;
                break;
                
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    }
    
    // ===== FINALIZAÇÃO =====
    
    // LIBERAÇÃO DE MEMÓRIA
    // Muito importante para evitar memory leaks (vazamento de memória)
    liberarMemoria(territorios, jogadores, numJogadores);
    
    printf("\n========================================\n");
    printf("  Desenvolvimento: Alef Santos          \n");
    printf("  War Estruturado - Nivel Mestre        \n");
    printf("========================================\n");
    
    return 0;
}