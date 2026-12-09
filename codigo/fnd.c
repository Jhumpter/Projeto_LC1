#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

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

char* indice_para_valoracao(int numero, int quantidade) {
    char* val = malloc((quantidade + 1) * sizeof(char));
    if (val == NULL)
        return NULL;
    for (int i = quantidade - 1; i >= 0; i--) {
        val[i] = (numero & 1) ? '1' : '0';
        numero >>= 1;
    }
    val[quantidade] = '\0';

    return val;
}

bool calcula_resultado(No* raiz, char valoracao[], char proposicoes[][4], int quantidade) {
    if (raiz == NULL)
        return false;

    // Propsição
    if (raiz->esq == NULL && raiz->dir == NULL) {
        for (int i = 0; i < quantidade; i++) {
            if (strcmp(raiz->conteudo, proposicoes[i]) == 0)
                return valoracao[i] == '1';
        }
        return false;
    }

    // Negação
    if (strcmp(raiz->conteudo, "~") == 0) {
        return !calcula_resultado(raiz->dir, valoracao, proposicoes, quantidade);
    }

    // Avaliação dos operandos
    bool esq = calcula_resultado(raiz->esq, valoracao, proposicoes, quantidade);

    bool dir = calcula_resultado(raiz->dir, valoracao, proposicoes, quantidade);

    // Aplicação dos operadores
    if (strcmp(raiz->conteudo, "&") == 0)
        return esq && dir;

    if (strcmp(raiz->conteudo, "|") == 0)
        return esq || dir;

    if (strcmp(raiz->conteudo, "->") == 0)
        return !esq || dir;

    if (strcmp(raiz->conteudo, "<->") == 0)
        return esq == dir;

    return false;
}

void volta_proposicoes(char **mintermos, int n_mintermos ,char proposicoes[][4], int quantidade, char **mintermos_prop){
    for (int i = 0; i < n_mintermos; i++){
        for(int j = 0; j<quantidade; j++){
            if (mintermos[i][j] == '0'){
                strcat(mintermos_prop[i], "~");
                strcat(mintermos_prop[i], proposicoes[j]);
            } else if (mintermos[i][j] == '1'){
                strcat(mintermos_prop[i], proposicoes[j]);
            }
        }
    }
}

void printa_fnd(char **mintermos, int n_mintermos, int quantidade, int n_mintermos_final){
    //printa "("
    //para cada mintermo printa "(p & q & r)" (exemplo)
    //entre mintermos printa " | "
    //printa ")"
    if (n_mintermos_final>1)
        printf("(");
    for (int i = 0;i<n_mintermos;i++){
        if(mintermos[i][0] != '0'){
            for (int j = 0; j<quantidade;j++){
                if (j==0){
                    printf("(");
                }
                if(j!=quantidade-1){
                    printf("%c & ", mintermos[i][j]);
                }else{
                    printf("%c)", mintermos[i][j]);
                }
                
            }
        }
    }
    if (n_mintermos_final>1)
        printf(")");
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

    No* raiz = criarNo(f4);

    //imprimirArvore(raiz, 0);

    int quantidade = 0;//qtde de proposições

    char proposicoes[10][4];//máximo de 10 proposições de no máximo 3 caracteres
    get_proposicoes(raiz, proposicoes, &quantidade);

    //printa proposições
    for (int i =0;i<quantidade;i++){
        printf("%s\n",proposicoes[i]);
    }

    //As valorações de cada proposição está no índice do array 001 == a=F, b=F, c=V
    bool *resultados = malloc((1 << quantidade) * sizeof(bool));

    //Preenchendo resultados
    int n_mintermos = 0;
    for (int i = 0; i < (1 << quantidade); i++) {
        char* valoracao = indice_para_valoracao(i, quantidade);
        if(calcula_resultado(raiz, valoracao, proposicoes, quantidade)){
            resultados[i] = true;
            n_mintermos++;
        }else{
            resultados[i] = false;
        }
           
    }

    char **mintermos = malloc(n_mintermos * sizeof(char*));
    for (int i = 0; i < n_mintermos; i++) {
        mintermos[i] = malloc((quantidade + 1) * sizeof(char));
    }

    int k = 0;

    for (int i = 0; i < (1 << quantidade); i++) {
        if (resultados[i]) {
            mintermos[k] = indice_para_valoracao(i, quantidade);
            printf("%s ", mintermos[k]);
            k++;
        }
    }

    printf("\n");

    char **mintermos_prop = malloc(n_mintermos * sizeof(char *));
    for (int i = 0; i < n_mintermos; i++) {
        mintermos_prop[i] = malloc(((quantidade * 2) + 1) * sizeof(char));
        mintermos_prop[i][0] = '\0';
    }
    
    volta_proposicoes(mintermos, n_mintermos, proposicoes, quantidade, mintermos_prop);

    for (int i = 0; i < n_mintermos; i++) {
        printf("%s ", mintermos_prop[i]);
    }

    int mintermos_simplificados;

    for (int i = 0; i < n_mintermos; i++) {
    free(mintermos[i]);
    free(mintermos_prop[i]);
    }

    free(mintermos_prop);
    free(mintermos);
    free(resultados);
    liberarArvore(raiz);
    return 0;
}
