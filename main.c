#include <stdio.h> 
#include <string.h> 

typedef struct {
    char cpf[16];      
    char nome[100];    
    char telefone[15];
    char email[100];
    float limite;    
} Cliente;

// Essa funcao percorre o arquivo inteiro procurando um CPF, retorna 1 se o CPF ja existe, retorna 0 se nao existe
int cpfExiste(char cpf[]) {

    FILE *arquivo = fopen("clientes.txt", "r"); // Cria o arquivo clientes.txt e abre em modo leitura
    Cliente c;

    if(arquivo == NULL) {
        return 0;
    }
    // Loop para ler o arquivo linha por linha ate o final do arquivo ou ate encontrar o CPF digitado  
    while(fscanf(arquivo, "%s\n", c.cpf) == 1) {
        fgets(c.nome, sizeof(c.nome), arquivo); // fgets permite ler texto com espaço em branco
        fscanf(arquivo, "%s\n%s\n%f\n", c.telefone, c.email, &c.limite);

        // strcmp compara o cpf digitado com o cpf lido, retorna 0 se forem iguais
        if(strcmp(c.cpf, cpf) == 0) {
            fclose(arquivo);
            return 1; // CPF encontrado
        }
    }

    fclose(arquivo);
    return 0; // CPF nao encontrado
}

void cadastrarCliente() {

    FILE *arquivo;
    Cliente c;

    printf("## CADASTRAR CLIENTE ##\n");

    printf("Digite o CPF do Cliente: ");
    scanf("%s", c.cpf);

    if(cpfExiste(c.cpf)) {
        printf("ERRO: CPF ja cadastrado!\n");
        return;
    }

    getchar(); // O getchar excloi o \n
    printf("Digite o nome do Cliente: ");
    fgets(c.nome, sizeof(c.nome), stdin);

    printf("Digite o telefone do Cliente: ");
    scanf("%s", c.telefone);

    printf("Digite o email do Cliente: ");
    scanf("%s", c.email);

    printf("Digite o limite de compras: ");
    scanf("%f", &c.limite);

    arquivo = fopen("clientes.txt", "a"); // Abre em modo adiçao

    if(arquivo == NULL) {
        printf("Nao foi possivel abrir o arquivo\n");
        return;
    }

    fprintf(arquivo, "%s\n%s\n%s\n%s\n%.2f\n", c.cpf, c.nome, c.telefone, c.email, c.limite);

    fclose(arquivo);

    printf("Cliente cadastrado com sucesso!\n");
}

void listarClientes() {

    FILE *arquivo = fopen("clientes.txt", "r"); // Abre em modo leitura
    Cliente c;

    printf("## LISTA DE CLIENTES ##\n");

    if(arquivo == NULL) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    // Le e imprime registro por registro ate chegar no fim do arquivo
    while(fscanf(arquivo, "%s\n", c.cpf) == 1) {
        fgets(c.nome, sizeof(c.nome), arquivo);
        fscanf(arquivo, "%s\n%s\n%f\n", c.telefone, c.email, &c.limite);

        printf("\nCPF: %s\n", c.cpf);
        printf("Nome: %s\n", c.nome);
        printf("Telefone: %s\n", c.telefone);
        printf("Email: %s\n", c.email);
        printf("Limite:  %.2f\n", c.limite); 
    }

    fclose(arquivo);
}

void buscarCliente() {

    char scpf[16]; // Guarda o CPF digitado na busca
    int encontrou = 0;

    printf("## BUSCAR CLIENTE ##\n");
    printf("Digite o CPF: ");
    scanf("%s", scpf);

    FILE *arquivo = fopen("clientes.txt", "r");
    Cliente c;

    if(arquivo == NULL) {
        printf("Nenhum cliente cadastrado\n");
        return;
    }

    // Le registro por registro ate chegar no fim do arquivo
    while(fscanf(arquivo, "%s\n", c.cpf) == 1) {
        fgets(c.nome, sizeof(c.nome), arquivo);
        fscanf(arquivo, "%s\n%s\n%f\n", c.telefone, c.email, &c.limite);

        // Compara o CPF lido com o CPF digitado pelo usuario e imprime o cliente se encontrar
        if(strcmp(c.cpf, scpf) == 0) {

            printf("\nCliente encontrado!\n");
            printf("CPF: %s\n", c.cpf);
            printf("Nome: %s\n", c.nome);
            printf("Telefone: %s\n", c.telefone);
            printf("Email: %s\n", c.email);
            printf("Limite: %.2f\n", c.limite);

            encontrou = 1;
            break; // para o loop pois ja achou o cliente
        }
    }

    // Se saiu do loop sem achar, avisa o usuario
    if(!encontrou) {
        printf("CPF nao encontrado.\n");
    }

    fclose(arquivo);
}

void alterarCliente() {

    char scpf[16];
    int encontrou = 0;

    printf("## ALTERAR CLIENTE ##\n");
    printf("Digite o CPF do cliente a alterar: ");
    scanf("%s", scpf);

    FILE *arquivo = fopen("clientes.txt", "r");
    Cliente c;

    if(arquivo == NULL) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    // Cria um arquivo temporario, copia tudo para ele
    // (com os dados novos no lugar do cliente alterado), e depois
    // apaga o original e renomea o temporario para o nome original
    FILE *temp = fopen("temp.txt", "w");

    if(temp == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(arquivo);
        return;
    }

    while(fscanf(arquivo, "%s\n", c.cpf) == 1) {
        fgets(c.nome, sizeof(c.nome), arquivo);
        fscanf(arquivo, "%s\n%s\n%f\n", c.telefone, c.email, &c.limite);

        if(strcmp(c.cpf, scpf) == 0) {
            encontrou = 1;

            // Achou o cliente, pede os dados novos
            printf("Cliente encontrado! Digite os novos dados:\n");

            getchar();
            printf("Novo nome: ");
            fgets(c.nome, sizeof(c.nome), stdin);
            c.nome[strcspn(c.nome, "\n")] = '\0';

            printf("Novo telefone: ");
            scanf("%s", c.telefone);

            printf("Novo email: ");
            scanf("%s", c.email);

            printf("Novo limite: ");
            scanf("%f", &c.limite);
        }

        // Grava o cliente no temp (com os dados novos se foi alterado, ou com os dados originais se nao era o cliente buscado)
        fprintf(temp, "%s\n%s\n%s\n%s\n%.2f\n", c.cpf, c.nome, c.telefone, c.email, c.limite);
    }

    fclose(arquivo);
    fclose(temp);

    if(!encontrou) {
        remove("temp.txt");
        printf("CPF nao encontrado.\n");
        return;
    }

    remove("clientes.txt"); // apaga o arquivo original
    rename("temp.txt", "clientes.txt"); // renomeia o temp para o nome original

    printf("Dados alterados com sucesso!\n");
}

void excluirCliente() {

    char scpf[16];
    int encontrou = 0;

    printf("## EXCLUIR CLIENTE ##\n");
    printf("Digite o CPF do cliente a excluir: ");
    scanf("%s", scpf);

    FILE *arquivo = fopen("clientes.txt", "r");
    Cliente c;

    if(arquivo == NULL) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }


    FILE *temp = fopen("temp.txt", "w");

    if(temp == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(arquivo);
        return;
    }
    // Percorre registro por registro
    while(fscanf(arquivo, "%s\n", c.cpf) == 1) {
        fgets(c.nome, sizeof(c.nome), arquivo);
        fscanf(arquivo, "%s\n%s\n%f\n", c.telefone, c.email, &c.limite);

        if(strcmp(c.cpf, scpf) == 0) {
            encontrou = 1;
            // Achou o cpf digitado
        } else {
            // Copia todos os outros clientes normalmente para o arquivo temporario
            fprintf(temp, "%s\n%s\n%s\n%s\n%.2f\n", c.cpf, c.nome, c.telefone, c.email, c.limite);
        }
    }

    fclose(arquivo);
    fclose(temp);

    if(!encontrou) { 
        remove("temp.txt");
        printf("CPF nao encontrado.\n");
        return;
    }

    remove("clientes.txt"); // Apaga os dados do cliente
    rename("temp.txt", "clientes.txt"); // Atualiza a lista de clientes

    printf("Cliente excluido com sucesso!\n");
}

int main() {
    int opc;

    do{
        printf("\n========== MENU ==========\n");
        printf("1 - Cadastrar cliente\n2 - Listar clientes\n3 - Buscar CPF\n4 - Alterar\n5 - Excluir cliente\n0 - Sair\n==========================\n");
        scanf("%d", &opc);
        getchar();

        switch(opc) {
            case 1:
                cadastrarCliente();
                break;
            case 2:
                listarClientes();
                break;
            case 3:
                buscarCliente();
                break;
            case 4:
                alterarCliente();
                break;
            case 5:
                excluirCliente();
                break;
            case 0:
                printf("Saindo...\n");
                break;
        }

    } while(opc!=0);
}
