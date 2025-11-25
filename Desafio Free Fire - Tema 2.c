/*
 * PROJETO: Desafio Free Fire - Tema 2
 * NÍVEL: Novato (Sistema de Inventário)
 * DESCRIÇÃO: Sistema de gerenciamento de Loot (Mochila) com Structs.
 * FUNCIONALIDADES: Coletar (Inserir), Descartar (Remover), Mochila (Listar) e Buscar.
 * AUTOR: [Seu Nome Aqui]
 * DATA: 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Capacidade máxima da mochila no Free Fire (Nível 1)
#define MAX_LOOT 10

// Definição da Struct Item (Loot)
struct Item {
    char nome[30];     // Ex: SCAR, Kit Médico, Gel
    char tipo[20];     // Ex: Arma, Cura, Munição
    int quantidade;
};

// Variáveis Globais
struct Item mochila[MAX_LOOT];
int totalItens = 0; // Contador de espaço ocupado

// --- Protótipos das Funções ---
void coletarItem();
void descartarItem();
void abrirMochila();
void buscarLoot();
void limparBuffer();

int main() {
    int opcao;

    do {
        // Menu estilo Battle Royale
        printf("\n=== FREE FIRE: GERENCIADOR DE LOOT (%d/%d) ===\n", totalItens, MAX_LOOT);
        printf("1. Coletar Item (Lootear)\n");
        printf("2. Descartar Item (Soltar)\n");
        printf("3. Abrir Mochila (Listar)\n");
        printf("4. Procurar Equipamento (Buscar)\n");
        printf("0. Sair da Partida\n");
        printf("Escolha uma ação: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                coletarItem();
                break;
            case 2:
                descartarItem();
                break;
            case 3:
                abrirMochila();
                break;
            case 4:
                buscarLoot();
                break;
            case 0:
                printf("Saindo da partida...\n");
                break;
            default:
                printf("Comando inválido! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}

// --- Implementação das Funções ---

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void coletarItem() {
    if (totalItens >= MAX_LOOT) {
        printf("\n[ALERTA] Mochila Cheia! Descarte algo para pegar novos itens.\n");
        return;
    }

    printf("\n--- Novo Loot ---\n");
    printf("Nome do item: ");
    scanf(" %[^\n]", mochila[totalItens].nome);
    
    printf("Tipo (Arma/Munição/Cura): ");
    scanf(" %[^\n]", mochila[totalItens].tipo);
    
    printf("Quantidade: ");
    scanf("%d", &mochila[totalItens].quantidade);
    limparBuffer();

    totalItens++;
    printf("[SUCESSO] %s adicionado à mochila.\n", mochila[totalItens-1].nome);
    abrirMochila(); // Mostra a mochila atualizada
}

void descartarItem() {
    char nomeBusca[30];
    int i, j, encontrou = 0;

    if (totalItens == 0) {
        printf("\n[ERRO] A mochila está vazia.\n");
        return;
    }

    printf("\n--- Descartar Item ---\n");
    printf("Digite o nome do item para soltar: ");
    scanf(" %[^\n]", nomeBusca);

    for (i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            encontrou = 1;
            
            // Reorganiza a mochila (move os itens de trás para frente)
            for (j = i; j < totalItens - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            
            totalItens--;
            printf("[SUCESSO] Item '%s' descartado.\n", nomeBusca);
            abrirMochila();
            break;
        }
    }

    if (!encontrou) {
        printf("[ERRO] Item não encontrado na mochila.\n");
    }
}

void abrirMochila() {
    printf("\n------------------------------------------------\n");
    printf("               CONTEÚDO DA MOCHILA              \n");
    printf("------------------------------------------------\n");
    
    if (totalItens == 0) {
        printf(" (Mochila Vazia) \n");
    } else {
        for (int i = 0; i < totalItens; i++) {
            printf("Slot %d: %-15s | Tipo: %-10s | Qtd: %d\n", 
                   i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
        }
    }
    printf("------------------------------------------------\n");
}

void buscarLoot() {
    char nomeBusca[30];
    int encontrou = 0;

    printf("\n--- Buscar na Mochila ---\n");
    printf("Digite o nome do item: ");
    scanf(" %[^\n]", nomeBusca);

    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("\n[ENCONTRADO] O item está no Slot %d:\n", i + 1);
            printf("Nome: %s\n", mochila[i].nome);
            printf("Tipo: %s\n", mochila[i].tipo);
            printf("Quantidade: %d\n", mochila[i].quantidade);
            encontrou = 1;
            break;
        }
    }

    if (!encontrou) {
        printf("[INFO] Item não localizado.\n");
    }
}