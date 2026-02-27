#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "func.h"

char palavrasecreta[20];
char chutes[26];
int chutesdados = 0;

void adicionarpalavra(){
	char quer;
	printf("Você quer adicionar uma nova palavra no jogo?(S/N) ");
	scanf("%c", &quer);
	
	if(quer == 'S'){
		char novapalavra[20];
		printf("Qual a nova palavra? ");
		scanf("%s", novapalavra);

		FILE* f;

		f = fopen("palavras.txt", "r+");
		if(f == 0){
			printf("Desculpe, banco de daods não encontrado.");
			exit(1);
		}
		int qtd;
		fscanf(f, "%d", &qtd);
		qtd++;

		fseek(f, 0, SEEK_SET);
		fprintf(f, "%d", qtd);

		fseek(f, 0, SEEK_END);
		fprintf(f, "\n%s", novapalavra);
		
		fclose(f);
	}
}
int chuteserrados(){
	int erros = 0;

        for(int i = 0; i < chutesdados; i++) {

                int existe = 0;

                for(int j = 0; j < strlen(palavrasecreta); j++) {
                        if(chutes[i] == palavrasecreta[j]) {
                                existe = 1;
                                break;
                        }
                }

                if(!existe) erros++;
        }
	return erros;
}
int enforcou(){
	return chuteserrados() > 5;
}

int ganhou() {
	for(int i = 0; i < strlen(palavrasecreta); i++) {
		if(!jachutou(palavrasecreta[i])) {
			return 0;
		}
	}

	return 1;
}


void abertura() {
	printf("/****************/\n");
	printf("/ Jogo de Forca */\n");
	printf("/****************/\n\n");
}

void chuta() {
	char chute;
	printf("Qual letra? ");
	scanf(" %c", &chute);

	chutes[chutesdados] = chute;
	chutesdados++;
}

int jachutou(char letra) {
	int achou = 0;
	for(int j = 0; j < chutesdados; j++) {
		if(chutes[j] == letra) {
			achou = 1;
			break;
		}
	}

	return achou;
}

void desenhaforca() {

	int erros;
	printf("Você já deu %d chutes\n", chutesdados);
	
   	printf("  _______      \n");
   	printf(" |/      |     \n");
   	printf(" |      %c%c%c \n", (erros>=1 ? '(':' '), (erros>=1 ? '_':' '),(erros>=1 ? ')':' '));
   	printf(" |      %c%c%c \n", (erros>=2 ? '\\':' '),(erros>=2 ? '|':' '),(erros>=2 ?  '/':' '));
   	printf(" |       %c    \n", (erros>=3 ? '|':' '));
   	printf(" |      %c %c  \n", (erros>=4 ? '/':' '),(erros>=4 ? '\\':' '));
   	printf(" |             \n");
   	printf("_|___          \n");
   	printf("\n\n");

	for(int i = 0; i < strlen(palavrasecreta); i++) {

		if(jachutou(palavrasecreta[i])) {
			printf("%c ", palavrasecreta[i]);
		} else {
			printf("_ ");
		}

	}
	printf("\n");

}

void escolhepalavra() {
	FILE* f;

	f = fopen("palavras.txt", "r");
	if(f == 0) {
		printf("Banco de dados de palavras não disponível\n\n");
		exit(1);
	}

	int qtddepalavras;
	fscanf(f, "%d", &qtddepalavras);

	srand(time(0));
	int randomico = rand() % qtddepalavras;

	for(int i = 0; i <= randomico; i++) {
		fscanf(f, "%s", palavrasecreta);
	}

	fclose(f);
}

int main() {

	abertura();
	escolhepalavra();

	do {

		desenhaforca();
		chuta();

	} while (!ganhou() && !enforcou());
	if(ganhou()){
		printf("Parabéns, você ganhou!\n");
	}
	else{
		printf("Que pena, você perdeu\n");
	}
	printf("A palavra era *%s*\n",palavrasecreta);
	adicionarpalavra();
}
