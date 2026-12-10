// :3

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <vector>
#include <ctype.h>
#include<unistd.h>
#include<time.h>
#define N 300
#define VALOR 10
#define PASSWORD "admin123"

using namespace std;

class Normal {
public:
    int num;
    char es = 0;
};

class VIP {
public:
    int num;
    int nome;
    int tlm;
    bool es = 0;
    bool presença = 0;
};

std::vector<Normal> lista;
std::vector<VIP> listaVIP;
float preco;
float *ptr = &preco;
int vip = 0;
int codigo = 1;

int gravarEstatisticos() {
    FILE *fp;
    fp = fopen("estatisticas.txt", "w");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return EXIT_FAILURE;
    }
    fprintf(fp, "Número de bilhetes normais vendidos: %lu\n", lista.size());
    fprintf(fp, "Número de bilhetes VIP vendidos: %lu\n", listaVIP.size());
    fprintf(fp, "Total arrecadado: %.2f €\n", lista.size() * VALOR + listaVIP.size() * VALOR * 0.5);
    fprintf(fp, "Receita Bilhete Normal: %.2f €\n", lista.size() * VALOR);
    fprintf(fp, "Receita Bilhete VIP: %.2f €\n", listaVIP.size() * VALOR * 0.5);
    fprintf(fp, "Valor total descontos VIP: %.2f €\n", listaVIP.size() * VALOR * 0.5);
    fclose(fp);
    return EXIT_SUCCESS; 
}

int carregarVendas() {
    FILE *fp;
    fp = fopen("vendas.txt1", "r");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return EXIT_FAILURE;
    }
    char line[100];
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Bilhetes Normais:", 17) == 0) {
            while (fgets(line, sizeof(line), fp) && strncmp(line, "Bilhetes VIP:", 13) != 0) {
                Normal bilhete;
                sscanf(line, "Número: %d", &bilhete.num);
                lista.push_back(bilhete);
            }
        }
        if (strncmp(line, "Bilhetes VIP:", 13) == 0) {
            while (fgets(line, sizeof(line), fp)) {
                VIP bilhete;
                sscanf(line, "Número: %d, Nome: %d, TLM: %d", &bilhete.num, &bilhete.nome, &bilhete.tlm);
                listaVIP.push_back(bilhete);
            }
        }
    }
    fclose(fp);
    fp = fopen("vendas2.txt", "r");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return EXIT_FAILURE;
    }
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Bilhetes Normais:", 17) == 0) {
            while (fgets(line, sizeof(line), fp) && strncmp(line, "Bilhetes VIP:", 13) != 0) {
                Normal bilhete;
                sscanf(line, "Número: %d", &bilhete.num);
                lista.push_back(bilhete);
            }
        }
        if (strncmp(line, "Bilhetes VIP:", 13) == 0) {
            while (fgets(line, sizeof(line), fp)) {
                VIP bilhete;
                sscanf(line, "Número: %d, Nome: %d, TLM: %d", &bilhete.num, &bilhete.nome, &bilhete.tlm);
                listaVIP.push_back(bilhete);
            }
        }
    }
    fclose(fp);
    fp = fopen("vendas3.txt", "r");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return EXIT_FAILURE;
    }
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Bilhetes Normais:", 17) == 0) {
            while (fgets(line, sizeof(line), fp) && strncmp(line, "Bilhetes VIP:", 13) != 0) {
                Normal bilhete;
                sscanf(line, "Número: %d", &bilhete.num);
                lista.push_back(bilhete);
            }
        }
        if (strncmp(line, "Bilhetes VIP:", 13) == 0) {
            while (fgets(line, sizeof(line), fp)) {
                VIP bilhete;
                sscanf(line, "Número: %d, Nome: %d, TLM: %d", &bilhete.num, &bilhete.nome, &bilhete.tlm);
                listaVIP.push_back(bilhete);
            }
        }
    }
    fclose(fp);                              
    return EXIT_SUCCESS;
}

int gravarVendas(int codigo) {
    const char *nomeArquivo;

    if (codigo == 1) {
        nomeArquivo = "vendas1.txt";
    } else if (codigo == 2) {
        nomeArquivo = "vendas2.txt";
    } else if (codigo == 3) {
        nomeArquivo = "vendas3.txt";
    } else {
        printf("Código de evento inválido.\n");
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(nomeArquivo, "w");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return EXIT_FAILURE;
    }

    fprintf(fp, "Bilhetes Normais:\n");
    for (int i = 0; i < lista.size(); i++) {
        fprintf(fp, "Número: %d\n", lista[i].num);
    }
    fprintf(fp, "Bilhetes VIP:\n");
    for (int i = 0; i < listaVIP.size(); i++) {
        fprintf(fp, "Número: %d, Nome: %d, TLM: %d\n", listaVIP[i].num, listaVIP[i].nome, listaVIP[i].tlm);
    }

    fclose(fp);
    return EXIT_SUCCESS;
}
bool authentication(char password[20], bool auth) {
    if (auth == true) {
        if (strcmp(password, PASSWORD) == 0) {
            printf("Acesso de administrador concedido.\n");
            return EXIT_SUCCESS;
        } else {
            printf("Senha incorreta. Acesso de administrador não concedido.\n");
            return EXIT_FAILURE;
        }
    } else {
        printf("Acesso de administrador não concedido.\n");
        return EXIT_SUCCESS;
    }
}

int evento(void) {

    int codigo;
    while(codigo!= 1 or codigo!=2 or codigo!=3) {
        printf("Digite o código do evento (1, 2 ou 3): ");
        scanf("%d", &codigo);
    }
    if (codigo == 1) {
        printf("Evento 1 selecionado.\n");
        return 1;
        
    } else if (codigo == 2) {
        printf("Evento 2 selecionado.\n");
        return 2;
        
    
    } else if (codigo == 3) {
        printf("Evento 3 selecionado.\n");
        return 3;
        

    }
    return EXIT_SUCCESS;
}

int inserirNormal(std::vector<Normal>& lista, float *ptr) { //resolver bug adiçao de bilhetes
    Normal bilhete;
    bilhete.num = rand() % RAND_MAX;
    lista.push_back(bilhete);
    *ptr += VALOR;
    return EXIT_SUCCESS;
}

int inserirVIP(std::vector<VIP>& listaVIP, float *ptr) {
    VIP bilhete;
    int *ptr1 = &bilhete.nome, *ptr2 = &bilhete.tlm, *ptr3 = &bilhete.num;
    bilhete.num = rand() % RAND_MAX;
    printf("Digite o nome do VIP: ");
    scanf(" %d", &bilhete.nome);
    fflush(stdin);
    printf("Digite o número de telefone do VIP: ");
    scanf(" %d", &bilhete.tlm);
    fflush(stdin);
    printf("%d %d %d", *ptr1, *ptr2, *ptr3);
    sleep(5);
    listaVIP.push_back(bilhete);
    *ptr += VALOR * 0.5;
    return EXIT_SUCCESS;
}

int listarBilhetes(std::vector<Normal>& lista, std::vector<VIP>& listaVIP) {
    printf("Bilhetes Normais:\n");
    for (int i = 0; i < lista.size(); i++) {
        printf("Número: %d\n", lista[i].num);
    }
    printf("Bilhetes VIP:\n");
    for (int i = 0; i < listaVIP.size(); i++) {
        printf("Número: %d, Nome: %d, TLM: %d\n", listaVIP[i].num, listaVIP[i].nome, listaVIP[i].tlm);
    }
    return EXIT_SUCCESS;
}

int pesquisarBilhete(std::vector<Normal>& lista, std::vector<VIP>& listaVIP, int numero, int vip) {
    int temp, flag= 0, i;
    printf("Digite o número do bilhete a pesquisar: ");
    scanf("%d", &temp);
    for(i = 0; i < listaVIP.size(); i++) {
            if (listaVIP[i].num == temp) {
                printf("Bilhete VIP encontrado: %d %d %d\n", listaVIP[i].num, listaVIP[i].nome, listaVIP[i].tlm);
                flag = 1;
                vip = 1;
            }
    }
    if (flag == 0) {
        for(i = 0; i < lista.size(); i++) {
            if (lista[i].num == temp) {
                printf("Bilhete Normal encontrado: %d\n", lista[i].num);
                flag = 1;
                vip = 0;
                break;
                            }
                        }    
                        
                    }      
    return i;
}
    
int sortearBilhete(std::vector<VIP>& listaVIP) {
    int numero_sorteado, flag = 0;
    int randmax = listaVIP.size();
    numero_sorteado = rand() % randmax;
    printf("Número sorteado: %d\n", numero_sorteado);
    while(flag == 0) {
        numero_sorteado = rand() % randmax;
        printf("Número sorteado: %d\n", numero_sorteado);
        for(int i = 0; i < listaVIP.size(); i++) {
            if (listaVIP[i].num == numero_sorteado && listaVIP[i].presença == 1) {
                printf("Bilhete VIP vencedor: %d, Nome: %d, TLM: %d\n", listaVIP[i].num, listaVIP[i].nome, listaVIP[i].tlm);
                flag = 1;
                break;
            }
        }
    }
    return EXIT_SUCCESS;
}


int ocupacao() {
    char entrada_saida;
    int numero_bilhete, index;
    printf("Entrou ou Saiu? (E/S): ");
    scanf(" %c", &entrada_saida);
    if (toupper(entrada_saida) == 'E') {
        printf("Numero do bilhete?");
        scanf("%d", &numero_bilhete);
        index = pesquisarBilhete(lista, listaVIP, numero_bilhete, vip);
        lista[index].es = 'E';
        if (vip == 1) {
            listaVIP[index].es = 'E';
            listaVIP[index].presença = 1;
        } else if (vip == 0) {
            lista[index].es = 'E';
        }
        printf("Bilhete %d registrado como entrada.\n", numero_bilhete);
        } else if (toupper(entrada_saida) == 'S') {
            printf("Numero do bilhete?");
            scanf("%d", &numero_bilhete);
            index = pesquisarBilhete(lista, listaVIP, numero_bilhete, vip);
            if (vip == 0) {
                lista[index].es = 'S';
            } else if (vip == 1) {
                listaVIP[index].es = 'S';
            }
            printf("Bilhete %d registrado como saída.\n", numero_bilhete);
        }
    return EXIT_SUCCESS;
} 


int consultar_ocupacao() {
    int counter = 0;
    for(int i = 0; i < lista.size(); i++) {
        if (lista[i].es == 1) {
            printf("Bilhete Normal %d está dentro do evento.\n", lista[i].num);
            counter++;
        } else if (lista[i].es == 0) {
            printf("Bilhete Normal %d saiu do evento.\n", lista[i].num);
        }
    }
    for(int i = 0; i < listaVIP.size(); i++) {
        if (listaVIP[i].es == 1) {
            printf("Bilhete VIP %d está dentro do evento.\n", listaVIP[i].num);
            counter++;
        } else if (listaVIP[i].es == 0) {
            printf("Bilhete VIP %d saiu do evento.\n", listaVIP[i].num);
        }
    }
    printf("Lugares disponíveis: %d\n", N - counter);
    printf("Percentagem de ocupação: %.2f%%\n", (float)counter / N * 100);
    sleep(5);
    return EXIT_SUCCESS;
}

int menu(int codigo, bool auth){
    if(auth == true) {
        printf("Bem-vindo, administrador!\n");
        sleep(5);
        while(true) {
        system("clear");
        printf("1 - Inserir bilhete\n");
        printf("2 - Listar bilhetes\n");
        printf("3 - Pesquisar bilhete\n");
        printf("4 - Sortear bilhete\n");
        printf("5 - Sair\n");
        printf("6 - Registrar Entrada/Saída\n");
        int opt;
        printf("Escolha uma opção: ");
        scanf("%d", &opt);
        switch(opt) {
            case 1:
            if (lista.size() + listaVIP.size() >= N) {
                printf("Limite de bilhetes atingido.\n");
                sleep(5);
                break;
            }
            char temp;
            printf("VIP? Y/N");
            scanf(" %c", &temp);
            if (toupper(temp) == 'Y') {
                inserirVIP(listaVIP, ptr);
                break;

            } else {
                inserirNormal(lista, ptr);
                break;
                }
                
        
            case 2: {
                listarBilhetes(lista, listaVIP);
                sleep(5);
                break;
                }
            
            case 3: {
                    pesquisarBilhete(lista, listaVIP, 0, vip);
                    sleep(5);
                    break;
                }
            case 4:{
                    sortearBilhete(listaVIP);
                    sleep(5);
                    break;
                       }
            case 5:
                       printf("Saindo...\n");
                       printf("Gravando vendas...\n");
                       gravarVendas(codigo);
                       gravarEstatisticos();
                       return EXIT_SUCCESS;

            case 6: {
                ocupacao();
                break;
                    }
            default:
                printf("Opção inválida.\n");
                sleep(5);
                break;
            }    
           
                    }
    } else {
        printf("Bem-vindo, usuário!\n");
        sleep(5);
        while(true) {
        system("clear");
        printf("1 - Inserir bilhete\n");
        printf("2 - Registrar Entrada/Saída\n");
        printf("3 - Consultar ocupação\n");
        printf("4 - Sair\n");
        int opt;
        printf("Escolha uma opção: ");
        scanf("%d", &opt);
        switch(opt) {
            case 1: {
            if (lista.size() + listaVIP.size() >= N) {
                printf("Limite de bilhetes atingido.\n");
                sleep(5);
                break;
            }
            else {
                inserirNormal(lista, ptr);
                break;
                }
            }
            case 2: {
            ocupacao();
            break;
            }
            case 3: {
            consultar_ocupacao();
            break;
            }  
            case 4:
                printf("Saindo...\n");
                return EXIT_SUCCESS;
            default:
                printf("Opção inválida.\n");
                sleep(5);
                break;           
        }
        }
    }
}

int main(void){
    carregarVendas();
    short int codigo = evento();
    printf("Deseja entrar como administrador? (Y/N): ");
    char temp;
    scanf(" %c", &temp);
    if (toupper(temp) == 'Y') {
        char password[20];
        printf("Digite a senha: ");
        scanf("%s", password);
        menu(codigo, authentication(password, true));
    } else {
        printf("Acesso de administrador não concedido.\n");
        menu(codigo, authentication(0, false));
    }
    exit(EXIT_SUCCESS);
}