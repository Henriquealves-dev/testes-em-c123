#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PALAVRAS 1000
#define MAX_LEN 100

char dic_palavras[MAX_PALAVRAS][MAX_LEN];
int dic_freq[MAX_PALAVRAS];
int total_dic = 0;
char stops[MAX_PALAVRAS][MAX_LEN];
int total_stops = 0;

void para_minusculo(char *palavra) {
    for (int i = 0; palavra[i] != '\0'; i++)
        palavra[i] = tolower((unsigned char)palavra[i]);
}

int e_stop_word(const char *palavra) {
    for (int i = 0; i < total_stops; i++)
        if (strcmp(stops[i], palavra) == 0)
            return 1;
    return 0;
}

int busca_binaria(const char *palavra, int inicio, int fim) {
    if (inicio > fim)
        return -1;

    int meio = (inicio + fim) / 2;
    int cmp = strcmp(palavra, dic_palavras[meio]);

    if (cmp == 0)
        return meio;

    if (cmp < 0)
        return busca_binaria(palavra, inicio, meio - 1);

    return busca_binaria(palavra, meio + 1, fim);
}

void inserir_ordenado(const char *palavra) {
    if (total_dic >= MAX_PALAVRAS) return;

    int i = total_dic - 1;

    while (i >= 0 && strcmp(dic_palavras[i], palavra) > 0) {
        strcpy(dic_palavras[i + 1], dic_palavras[i]);
        dic_freq[i + 1] = dic_freq[i];
        i--;
    }

    strcpy(dic_palavras[i + 1], palavra);
    dic_freq[i + 1] = 1;
    total_dic++;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Uso: %s stopwords.txt texto.txt\n", argv[0]);
        return 1;
    }

    FILE *arq_stop = fopen(argv[1], "r");
    char buf[MAX_LEN];
    while (fscanf(arq_stop, "%99s", buf) == 1) {
        para_minusculo(buf);
        strcpy(stops[total_stops++], buf);
    }
    fclose(arq_stop);

    FILE *arq_texto = fopen(argv[2], "r");
    char limpa[MAX_LEN];

    while (fscanf(arq_texto, "%99s", buf) == 1) {
        int j = 0;
        for (int i = 0; buf[i] != '\0'; i++)
            if (isalpha((unsigned char)buf[i]))
                limpa[j++] = tolower((unsigned char)buf[i]);
        limpa[j] = '\0';

        if (j == 0) continue;
        if (e_stop_word(limpa)) continue;

        int pos = busca_binaria(limpa, 0, total_dic - 1);

        if (pos >= 0)
            dic_freq[pos]++;
        else
            inserir_ordenado(limpa);
    }
    fclose(arq_texto);

    for (int i = 0; i < total_dic; i++)
        printf("%s, %d\n", dic_palavras[i], dic_freq[i]);

    return 0;
}