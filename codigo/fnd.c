#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
typedef struct operador{
    char tipo;
    int posicao;
    int tamanho;
}Operador;

typedef struct no{
    char conteudo[4];
    struct no* esq;
    struct no* dir;
}No;

int indice = 0;

Operador operador_principal(char formula[]){
    int profundidade_atual = 0;
    Operador operador;
    char tipo = '0';
    int posicao = 0;
    int tamanho = 0;
    for (int i = 0; i<strlen(formula); i++){
        if (formula[i] == '(')
            profundidade_atual++;
        else if (formula[i] == ')')
            profundidade_atual--;
        if (profundidade_atual == 1){
            if (formula[i] == '&'){
                tipo = 'c';
                posicao = i;
                tamanho = 1;
            }
            else if (formula[i] == '|'){
                tipo = 'd';
                posicao = i;
                tamanho = 1;
            }
            else if (formula[i] == '<' && formula[i+1] == '-' && formula[i+2] == '>'){
                tipo = 'b';
                posicao = i;
                tamanho = 3;
            }
            else if (formula[i] == '-' && formula[i+1] == '>' && formula[i-1] != '<'){
                tipo = 'i';
                posicao = i;
                tamanho = 2;
            }
                
        }
    }
    if (formula[0] == '~'){
    posicao = 0;
    tipo = 'n';
    tamanho = 1;
    }else if (formula[0] == '(' && formula[1] == '~' && tipo == '0'){
        posicao = 1;
        tipo = 'n';
        tamanho = 1;
    }
    
    operador.posicao = posicao;
    operador.tamanho = tamanho;
    operador.tipo = tipo;
    return operador;
}

void divide_substring(char formula[], char subesq[], char subdir[], Operador operador){
    int j = 0;
    int k = 0;
    int inicio = 0;
    if (formula[0] == '(')
        inicio = 1;
    int fim = strlen(formula);
    if (formula[0] == '(')
        fim--;
    for(int i=inicio; i<fim;i++){
        if (i<operador.posicao){
            if(formula[i]!=' ')
                subesq[j++] = formula[i];
        }else if (i < operador.posicao+operador.tamanho){
            continue;
        }else{
            if(formula[i]!=' ')
                subdir[k++] = formula[i];
        }
    }
    subesq[j] = '\0';
    subdir[k] = '\0';
}

No* criarNo(char formula[]) {
    Operador operador = operador_principal(formula);
    No* novo = malloc(sizeof(No));
    char subesq[50] = "";
    char subdir[50] = "";
    novo->esq = NULL;
    novo->dir = NULL;
    if (operador.tipo == '0') {
        strcpy(novo->conteudo, formula);
        return novo;
    }
    divide_substring(formula, subesq, subdir, operador);
    switch (operador.tipo) {
        case 'n':
            strcpy(novo->conteudo, "~");
            novo->dir = criarNo(subdir);
            break;

        case 'c':
            strcpy(novo->conteudo, "&");
            novo->esq = criarNo(subesq);
            novo->dir = criarNo(subdir);
            break;

        case 'd':
            strcpy(novo->conteudo, "|");
            novo->esq = criarNo(subesq);
            novo->dir = criarNo(subdir);
            break;

        case 'i':
            strcpy(novo->conteudo, "->");
            novo->esq = criarNo(subesq);
            novo->dir = criarNo(subdir);
            break;

        case 'b':
            strcpy(novo->conteudo, "<->");
            novo->esq = criarNo(subesq);
            novo->dir = criarNo(subdir);
            break;
    }

    return novo;
}

void liberarArvore(No* raiz) {
    if (raiz == NULL)
        return;

    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);

    free(raiz);
}

void imprimirArvore(No* raiz, int nivel) {
    if (raiz == NULL)
        return;

    for (int i = 0; i < nivel; i++)
        printf("    ");

    printf("%s\n", raiz->conteudo);

    imprimirArvore(raiz->esq, nivel + 1);
    imprimirArvore(raiz->dir, nivel + 1);
}

bool proposicao_repetida(char proposicao[], char proposicoes[][4], int quantidade){
    for (int i = 0;i<quantidade;i++){
        if (!strcmp(proposicao, proposicoes[i]))
            return true;
    }
    return false;
}

void get_proposicoes(No*raiz, char proposicoes[][4], int *quantidade){
    if (raiz == NULL)
        return;
    if (raiz->esq == NULL && raiz->dir == NULL){
        if (!proposicao_repetida(raiz->conteudo, proposicoes, *quantidade)){
            strcpy(proposicoes[*quantidade], raiz->conteudo);
            (*quantidade)++;
        }
            
        
    }
    get_proposicoes(raiz->esq, proposicoes, quantidade);
    get_proposicoes(raiz->dir, proposicoes, quantidade);
}

int main() {
    char f1[] = "(p & q)";
    char f2[] = "(~p)";
    char f3[] = "(~(p & q))";
    char f4[] = "((p | q) & (r | s))";
    char f5[] = "((~p | q) -> (r & ~s))";
    char f6[] = "(((p -> q) & (q -> r)) -> (p -> r))";
    char f7[] = "((p <-> q) | (~r & s))";
    char formula[] = "(((q2 -> p1) & r1) | ~(q2 -> r1))";

    No* raiz = criarNo(f6);

    //imprimirArvore(raiz, 0);

    int quantidade = 0;

    char proposicoes[10][4];
    get_proposicoes(raiz, proposicoes, &quantidade);
    for (int i =0;i<quantidade;i++){
        printf("%s\n",proposicoes[i]);
    }

    liberarArvore(raiz);
    return 0;
}

//Identificar as proposições
//Gerar todas as combinações de valorações
//Armazenar os resultados em uma array com 1 nos índices correspondentes