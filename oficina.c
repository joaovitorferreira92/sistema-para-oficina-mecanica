#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void limpaEnter(char *str){
    str[strcspn(str, "\n")] = 0;
}


int cadastraros(){
    char cliente[50];
    char telefone[20];
    char email[50];
    char veiculo[50];
    char placa[20];
    char servico[100];
    char data[20];
    float valor;
    int cadastraros;

    printf("digite o nome do cliente:");
    fgets(cliente,sizeof(cliente),stdin);
    printf("digite o telefone do cliente:");
    fgets(telefone,sizeof(telefone),stdin);
    printf("digite o email do cliente:");
    fgets(email,sizeof(email),stdin);
    printf("digite o veiculo do cliente:");
    fgets(veiculo,sizeof(veiculo),stdin);
    printf("digite a placa do veiculo:");
    fgets(placa,sizeof(placa),stdin);
    printf("digite o servico realizado:");
    fgets(servico,sizeof(servico),stdin);
    printf("digite a data do servico:");
    fgets(data,sizeof(data),stdin);
    data[strcspn(data, "\n")] = 0; // remove \n
    printf("digite o valor do servico R$:");
    scanf("%f", &valor);
    getchar(); // limpo buffer da teclado

    // remove \n
    cliente[strcspn(cliente, "\n")] = 0;
    telefone[strcspn(telefone, "\n")] = 0;
    email[strcspn(email, "\n")] = 0;
    veiculo[strcspn(veiculo, "\n")] = 0;
    placa[strcspn(placa, "\n")] = 0;
    servico[strcspn(servico, "\n")] = 0;

    printf("\n=== informacoes do cliente ===\n");

    printf("nome: %s\n", cliente);
    printf("telefone: %s\n", telefone);
    printf("email: %s\n", email);

    printf("\n======================================\n");
    printf("         ordem de servico              \n");
    printf("=======================================\n\n");
    
    printf("veiculo: %s\n", veiculo);
    printf("placa: %s\n", placa);
    printf("servico: %s\n", servico);
    printf("data: %s\n", data);
    printf("valor total: R$ %.2f\n", valor);

    printf("\n=======================================\n");
    FILE *arquivo = fopen("os.txt", "a");
    if(arquivo == NULL){
        fprintf(stderr, "erro ao abrir o arquivo!\n");
        return 1;
    }

    fprintf(arquivo, "=== informacoes do cliente ===\n");
    fprintf(arquivo, "nome: %s\n", cliente);
    fprintf(arquivo, "telefone: %s\n", telefone);
    fprintf(arquivo, "email: %s\n", email);
    fprintf(arquivo, "\n======================================\n");
    fprintf(arquivo, "         ordem de servico              \n");
    fprintf(arquivo, "=======================================\n\n");
    fprintf(arquivo, "veiculo: %s\n", veiculo);
    fprintf(arquivo, "placa: %s\n", placa);
    fprintf(arquivo, "servico: %s\n", servico);
    fprintf(arquivo, "data: %s\n", data);
    fprintf(arquivo, "valor total: R$ %.2f\n", valor);
    fprintf(arquivo, "\n=======================================\n");

    fclose(arquivo);
    printf("\n o.s cadastrada com sucesso!\n");
}
void listarOS(){
    FILE *arquivo = fopen("os.txt","r");
    char linha[200];

    printf("\n=== todas as O.S cadastradas ===\n\n");
    if(arquivo ==NULL){
        printf("nunhuma O.S cadastrada ainda!\n");
        return;
    }
    while(fgets(linha, sizeof(linha), arquivo)){
        printf("%s", linha);
    }
    fclose(arquivo);
}
void buscarPorPlaca(){
    FILE *arquivo = fopen("os.txt","r");
    char linha[200];
    char placaBusca[20];
    char placaArquivo[20];
    int encontrou = 0;

    if(arquivo == NULL){
        printf("nenhuma O.S cadastrado ainda!\n");
        return;

    }

    printf("\nDigite a placa do veiculo para buscar: ");
    fgets(placaBusca, sizeof(placaBusca), stdin);
    limpaEnter(placaBusca);

    printf("\n=== resultado da busca ===\n");

    while (fgets(linha, sizeof(linha), arquivo)!= NULL){
        if(strstr(linha, "placa:") != NULL){
            sscanf(linha, "placa: %s", placaArquivo);
            if(strcmp(placaBusca, placaArquivo) == 0){
                printf("%s", linha);
                encontrou = 1;
                while (fgets(linha, sizeof(linha), arquivo)!= NULL){
                    printf("%s", linha);
                    if(strstr(linha, "=================")!= NULL) break;
                }
                printf("\n");
            }
        }
    }
    if(!encontrou){
        printf("nenhuma O.S encontrada com a placa informada!\n");
    }

 fclose(arquivo);
}
int main(){
    int opcao;
    do{
        printf("\n======================================\n");
        printf("    sistema de oficina mecanica v1.0 \n");
        printf("======================================\n");

        printf("1 - cadastrar O.S\n");
            printf("2 - listar todas  O.S\n");
            printf("3 - buscar O.S por placa: \n");
            printf("0 - sair\n");

            printf("=======================================\n");
            printf("Escolha uma opcao: ");
            
            scanf("%d", &opcao);
            getchar(); // limpar enter

            switch (opcao){
                case 1:
                    cadastraros();
                    break;
                case 2:
                    listarOS();
                    break;
                case 3:
                    buscarPorPlaca();
                    break;
                case 0:
                    printf("\nsaindo... dados salvos em os.text\n");
                    break;
                default:
                }
                    printf("\n opcao invalida!\n");
                
                if(opcao != 0){
                    printf("\npressione enter para continuar...");
                    getchar();
                }

            }  while (opcao != 0);

               

    return 0;
    
}