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

void printa_fnd(char **mintermos, int n_mintermos, char proposicoes[][4], int quantidade){
    //printa "("
    //para cada mintermo printa "(p & q & r)" (exemplo)
    //entre mintermos printa " | "
    //printa ")"
    if (n_mintermos == 0){
        printf("0");
        return;
    }
    if (n_mintermos>1)
        printf("(");
    for (int i = 0;i<n_mintermos;i++){
        printf("(");
        for (int j = 0; j<quantidade;j++){
            if (j!=0)
                printf(" & ");
            if(mintermos[i][j]=='0')
                printf("~");
            printf("%s", proposicoes[j]);
        }
        printf(")");
        if(i!=n_mintermos-1){
            printf(" | ");
        }
    }
    if (n_mintermos>1)
        printf(")");
}


typedef struct implicante {
    char bits[11];
    bool usado;
} Implicante;

bool combina_implicantes(char a[], char b[], char resultado[]) {
    int diferencas = 0;

    for (int i = 0; a[i] != '\0'; i++) {
        if (a[i] != b[i]) {
            if (a[i] == '-' || b[i] == '-')
                return false;

            diferencas++;
            resultado[i] = '-';
        } else {
            resultado[i] = a[i];
        }
    }

    resultado[strlen(a)] = '\0';

    return diferencas == 1;
}

bool mintermo_existe(Implicante array[], int quantidade, char bits[]) {
    for (int i = 0; i < quantidade; i++) {
        if (strcmp(array[i].bits, bits) == 0)
            return true;
    }

    return false;
}

bool cobre_mintermo(char implicante[], char mintermo[]) {
    for (int i = 0; implicante[i] != '\0'; i++) {
        if (implicante[i] != '-' &&
            implicante[i] != mintermo[i])
            return false;
    }

    return true;
}

void simplifica_formula(
    char **mintermos,
    int n_mintermos,
    char proposicoes[][4],
    int quantidade
) {
    if (n_mintermos == 0) {
        printf("0");
        return;
    }

    Implicante atual[1024];
    Implicante proximos[1024];
    Implicante primos[1024];

    int n_atual = n_mintermos;
    int n_primos = 0;

    for (int i = 0; i < n_atual; i++) {
        strcpy(atual[i].bits, mintermos[i]);
        atual[i].usado = false;
    }

    while (1) {
        int n_proximos = 0;

        for (int i = 0; i < n_atual; i++) {
            atual[i].usado = false;
        }

        for (int i = 0; i < n_atual; i++) {
            for (int j = i + 1; j < n_atual; j++) {
                char resultado[11];

                if (combina_implicantes(
                    atual[i].bits,
                    atual[j].bits,
                    resultado
                )) {
                    atual[i].usado = true;
                    atual[j].usado = true;

                    if (!mintermo_existe(proximos, n_proximos, resultado)) {
                        strcpy(proximos[n_proximos].bits, resultado);
                        proximos[n_proximos].usado = false;
                        n_proximos++;
                    }
                }
            }
        }

        // Implicantes que não puderam ser agrupados são primos.
        for (int i = 0; i < n_atual; i++) {
            if (!atual[i].usado &&
                !mintermo_existe(primos, n_primos, atual[i].bits)) {

                strcpy(primos[n_primos].bits, atual[i].bits);
                primos[n_primos].usado = false;
                n_primos++;
            }
        }

        if (n_proximos == 0)
            break;

        n_atual = n_proximos;

        for (int i = 0; i < n_atual; i++) {
            strcpy(atual[i].bits, proximos[i].bits);
        }
    }

    bool cobertos[1024] = {false};
    int selecionados = 0;

    bool houve_mudanca;

    do {
        houve_mudanca = false;

        for (int i = 0; i < n_mintermos; i++) {
            if (cobertos[i])
                continue;

            int candidato = -1;
            int contador = 0;

            for (int j = 0; j < n_primos; j++) {
                if (!primos[j].usado &&
                    cobre_mintermo(primos[j].bits, mintermos[i])) {
                    candidato = j;
                    contador++;
                }
            }

            if (contador == 1) {
                primos[candidato].usado = true;
                selecionados++;
                houve_mudanca = true;

                for (int k = 0; k < n_mintermos; k++) {
                    if (cobre_mintermo(primos[candidato].bits, mintermos[k]))
                        cobertos[k] = true;
                }
            }
        }
    } while (houve_mudanca);

    while (1) {
        int melhor = -1;
        int maior_cobertura = 0;

        for (int i = 0; i < n_primos; i++) {
            if (primos[i].usado)
                continue;

            int cobertura = 0;

            for (int j = 0; j < n_mintermos; j++) {
                if (!cobertos[j] &&
                    cobre_mintermo(primos[i].bits, mintermos[j])) {
                    cobertura++;
                }
            }

            if (cobertura > maior_cobertura) {
                maior_cobertura = cobertura;
                melhor = i;
            }
        }

        if (melhor == -1)
            break;

        primos[melhor].usado = true;
        selecionados++;

        for (int i = 0; i < n_mintermos; i++) {
            if (cobre_mintermo(primos[melhor].bits, mintermos[i]))
                cobertos[i] = true;
        }
    }

    // Imprime a FND simplificada.
    if (selecionados > 1)
        printf("(");

    int impressos = 0;

    for (int i = 0; i < n_primos; i++) {
        if (!primos[i].usado)
            continue;

        if (impressos > 0)
            printf(" | ");

        printf("(");

        int literais = 0;

        for (int j = 0; j < quantidade; j++) {
            if (primos[i].bits[j] == '-')
                continue;

            if (literais > 0)
                printf(" & ");

            if (primos[i].bits[j] == '0')
                printf("~");

            printf("%s", proposicoes[j]);

            literais++;
        }

        if (literais == 0)
            printf("1");

        printf(")");

        impressos++;
    }

    if (selecionados > 1)
        printf(")");
}


int main(int argc, char* argv[]) {
    if (argc != 2){
        fprintf(stderr, "Uso: %s <arquivo>\n", argv[0]);
        return 1;
    }

    FILE* arquivo = fopen(argv[1], "r");
    if (arquivo == NULL){
        perror(argv[1]);
        return 1;
    }

    char formula[1024];
    if (fgets(formula, sizeof(formula), arquivo) == NULL){
        fprintf(stderr, "Erro: arquivo vazio ou sem fórmula.\n");
        fclose(arquivo);
        return 1;
    }
    fclose(arquivo);
    formula[strcspn(formula, "\r\n")] = '\0';
    if (formula[0] == '\0'){
        fprintf(stderr, "Erro: arquivo vazio ou sem fórmula.\n");
        return 1;
    }

    No* raiz = criarNo(formula);

    //imprimirArvore(raiz, 0);

    int quantidade = 0;//qtde de proposições

    char proposicoes[10][4];//máximo de 10 proposições de no máximo 3 caracteres
    get_proposicoes(raiz, proposicoes, &quantidade);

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

    int k = 0;

    for (int i = 0; i < (1 << quantidade); i++) {
        if (resultados[i]) {
            mintermos[k] = indice_para_valoracao(i, quantidade);
            k++;
        }
    }

    simplifica_formula(mintermos, n_mintermos, proposicoes, quantidade);
    

    for (int i = 0; i < n_mintermos; i++) {
        free(mintermos[i]);
    }

    free(mintermos);
    free(resultados);
    liberarArvore(raiz);
    return 0;
}
