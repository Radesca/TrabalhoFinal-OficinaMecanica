#include <iostream>
#include <string.h>
using namespace std;

// cada struct representa uma entidade do sistema
// os campos foram definidos com base no que a oficina precisa guardar

struct cidades
{
    int codigo;
    char nome[30];
    char uf[3]; // dois caracteres + o \0 do fim da string
};

struct clientes
{
    int codigo;
    char nome[40];
    char endereco[50];
    char telefone[15];
    int codigo_cidade; // referencia a cidade onde o cliente mora
};

struct veiculos
{
    char placa[8]; // a placa e usada como identificador do veiculo
    char modelo[30];
    char marca[30];
    int ano;
    int codigo_cliente; // indica de quem e o carro
};

struct servicos
{
    int codigo;
    char descricao[50];
    float valor_mao_de_obra; // float pra aceitar valores com centavos
};

struct pecas
{
    int codigo;
    char descricao[50];
    int quant_estoque;
    int estoque_minimo; // abaixo disso precisa repor
    int estoque_maximo; // limite de quanto o estoque comporta
    float preco_unitario;
};

struct mecanicos
{
    int codigo;
    char nome[40];
    char especialidade[40];
    char telefone[15];
};

struct ordens_servico
{
    int codigo;
    char placa_veiculo[8];
    int codigo_mecanico;
    char data[11]; // formato dd/mm/aaaa, por isso 10 chars + o \0
    int codigo_servico;
    int codigo_peca;
    int quantidade_peca;
};

// -------------------------------------------------------
// busca binaria pra localizar registros pelos codigos
// so funciona porque os vetores sao mantidos ordenados
// retorna a posicao do elemento ou -1 se nao achar
// -------------------------------------------------------

int busca_cidade(struct cidades arq[], int cont, int cod)
{
    int i = 0, f = cont - 1;
    int m = (i + f) / 2;
    for (; f >= i && cod != arq[m].codigo; m = (i + f) / 2)
    {
        if (cod > arq[m].codigo)
            i = m + 1; // descarta a metade esquerda
        else
            f = m - 1; // descarta a metade direita
    }
    if (cont > 0 && cod == arq[m].codigo)
        return m;
    return -1;
}

int busca_cliente(struct clientes arq[], int cont, int cod)
{
    int i = 0, f = cont - 1;
    int m = (i + f) / 2;
    for (; f >= i && cod != arq[m].codigo; m = (i + f) / 2)
    {
        if (cod > arq[m].codigo)
            i = m + 1;
        else
            f = m - 1;
    }
    if (cont > 0 && cod == arq[m].codigo)
        return m;
    return -1;
}

// veiculo e busca linear porque a chave e a placa (string)
// nao da pra usar > ou < direto em char[], entao compara com strcmp
int busca_veiculo(struct veiculos arq[], int cont, char placa[])
{
    for (int i = 0; i < cont; i++)
    {
        if (strcmp(arq[i].placa, placa) == 0)
            return i;
    }
    return -1;
}

int busca_servico(struct servicos arq[], int cont, int cod)
{
    int i = 0, f = cont - 1;
    int m = (i + f) / 2;
    for (; f >= i && cod != arq[m].codigo; m = (i + f) / 2)
    {
        if (cod > arq[m].codigo)
            i = m + 1;
        else
            f = m - 1;
    }
    if (cont > 0 && cod == arq[m].codigo)
        return m;
    return -1;
}

int busca_peca(struct pecas arq[], int cont, int cod)
{
    int i = 0, f = cont - 1;
    int m = (i + f) / 2;
    for (; f >= i && cod != arq[m].codigo; m = (i + f) / 2)
    {
        if (cod > arq[m].codigo)
            i = m + 1;
        else
            f = m - 1;
    }
    if (cont > 0 && cod == arq[m].codigo)
        return m;
    return -1;
}

int busca_mecanico(struct mecanicos arq[], int cont, int cod)
{
    int i = 0, f = cont - 1;
    int m = (i + f) / 2;
    for (; f >= i && cod != arq[m].codigo; m = (i + f) / 2)
    {
        if (cod > arq[m].codigo)
            i = m + 1;
        else
            f = m - 1;
    }
    if (cont > 0 && cod == arq[m].codigo)
        return m;
    return -1;
}

// -------------------------------------------------------
// funcoes de cadastro em lote (cidades, servicos, pecas)
// o usuario digita varios registros seguidos ate colocar 0
// cont e passado por referencia pra atualizar fora da funcao
// -------------------------------------------------------

void leitura_cidades(struct cidades arq[], int &cont)
{
    while (cont < 20)
    {
        int cod;
        cout << "\n\nCodigo da Cidade " << (cont + 1) << " (0 para encerrar): ";
        cin >> cod;
        cin.ignore(); // limpa o \n que fica no buffer apos o cin >>
        if (cod <= 0)
            break;

        // verifica se ja existe uma cidade com esse codigo antes de cadastrar
        if (busca_cidade(arq, cont, cod) != -1)
        {
            cout << "Cidade com este codigo ja existe! Tente outro.";
            continue;
        }

        arq[cont].codigo = cod;
        cout << "Nome: ";
        gets(arq[cont].nome); // gets pra aceitar nomes com espaco
        cout << "UF: ";
        gets(arq[cont].uf);
        cont++;
        cout << "Cidade incluida com sucesso!";
    }
}

void leitura_servicos(struct servicos arq[], int &cont)
{
    while (cont < 20)
    {
        int cod;
        cout << "\n\nCodigo do Servico " << (cont + 1) << " (0 para encerrar): ";
        cin >> cod;
        cin.ignore();
        if (cod <= 0)
            break;

        if (busca_servico(arq, cont, cod) != -1)
        {
            cout << "Servico com este codigo ja existe! Tente outro.";
            continue;
        }

        arq[cont].codigo = cod;
        cout << "Descricao: ";
        gets(arq[cont].descricao);
        cout << "Valor da Mao de Obra: ";
        cin >> arq[cont].valor_mao_de_obra;
        cin.ignore();
        cont++;
        cout << "Servico incluido com sucesso!";
    }
}

void leitura_pecas(struct pecas arq[], int &cont)
{
    while (cont < 50)
    {
        int cod;
        cout << "\n\nCodigo da Peca " << (cont + 1) << " (0 para encerrar): ";
        cin >> cod;
        cin.ignore();
        if (cod <= 0)
            break;

        if (busca_peca(arq, cont, cod) != -1)
        {
            cout << "Peca com este codigo ja existe! Tente outro.";
            continue;
        }

        arq[cont].codigo = cod;
        cout << "Descricao: ";
        gets(arq[cont].descricao);
        cout << "Quantidade em Estoque: ";
        cin >> arq[cont].quant_estoque;
        cin.ignore();
        cout << "Estoque Minimo: ";
        cin >> arq[cont].estoque_minimo;
        cin.ignore();
        cout << "Estoque Maximo: ";
        cin >> arq[cont].estoque_maximo;
        cin.ignore();
        cout << "Preco Unitario: ";
        cin >> arq[cont].preco_unitario;
        cin.ignore();
        cont++;
        cout << "Peca incluida com sucesso!";
    }
}

// -------------------------------------------------------
// inclusao de cliente
// valida se o codigo ja existe e se a cidade informada
// esta cadastrada antes de aceitar o registro
// insere ordenado por codigo usando deslocamento do vetor
// -------------------------------------------------------

void inclusao_cliente(struct clientes arqCli[], int &contCli,
                      struct cidades arqCid[], int contCid)
{
    struct clientes novo; // variavel temporaria pra montar o registro antes de inserir
    int pos;
    cout << "\n\n--- Inclusao de Cliente ---";
    cout << "\nCodigo do Cliente: ";
    cin >> novo.codigo;
    cin.ignore();
    if (novo.codigo <= 0)
    {
        cout << "\nCodigo invalido.";
        return;
    }
    pos = busca_cliente(arqCli, contCli, novo.codigo);
    if (pos != -1)
    {
        cout << "\nCliente com este codigo ja existe!";
        return;
    }
    cout << "Nome: ";
    gets(novo.nome);
    cout << "Endereco: ";
    gets(novo.endereco);
    cout << "Telefone: ";
    gets(novo.telefone);
    cout << "Codigo da Cidade: ";
    cin >> novo.codigo_cidade;
    cin.ignore();

    // nao faz sentido cadastrar cliente em cidade que nao existe no sistema
    pos = busca_cidade(arqCid, contCid, novo.codigo_cidade);
    if (pos == -1)
    {
        cout << "\nCidade nao encontrada!";
        return;
    }
    cout << "Cidade: " << arqCid[pos].nome << " - " << arqCid[pos].uf;

    // desloca os elementos maiores pra abrir espaco e manter o vetor ordenado
    int k = contCli - 1;
    while (k >= 0 && arqCli[k].codigo > novo.codigo)
    {
        arqCli[k + 1] = arqCli[k];
        k--;
    }
    arqCli[k + 1] = novo;
    contCli++;
    cout << "\nCliente incluido com sucesso!";
}

// -------------------------------------------------------
// inclusao de veiculo
// a placa e a chave aqui, entao a verificacao de duplicata
// usa busca linear (busca_veiculo) e nao binaria
// -------------------------------------------------------

void inclusao_veiculo(struct veiculos arqVei[], int &contVei,
                      struct clientes arqCli[], int contCli)
{
    struct veiculos novo;
    int pos;
    cout << "\n\n--- Inclusao de Veiculo ---";
    cout << "\nPlaca: ";
    cin >> novo.placa;
    cin.ignore();
    pos = busca_veiculo(arqVei, contVei, novo.placa);
    if (pos != -1)
    {
        cout << "\nVeiculo com esta placa ja existe!";
        return;
    }
    cout << "Modelo: ";
    gets(novo.modelo);
    cout << "Marca: ";
    gets(novo.marca);
    cout << "Ano: ";
    cin >> novo.ano;
    cin.ignore();
    cout << "Codigo do Cliente: ";
    cin >> novo.codigo_cliente;
    cin.ignore();

    // confirma que o dono do veiculo esta cadastrado
    pos = busca_cliente(arqCli, contCli, novo.codigo_cliente);
    if (pos == -1)
    {
        cout << "\nCliente nao encontrado!";
        return;
    }
    cout << "Cliente: " << arqCli[pos].nome;

    // veiculo entra no final do vetor, sem ordenacao por placa
    arqVei[contVei] = novo;
    contVei++;
    cout << "\nVeiculo incluido com sucesso!";
}

// -------------------------------------------------------
// inclusao de mecanico
// mesma logica do cliente: valida codigo e insere ordenado
// -------------------------------------------------------

void inclusao_mecanico(struct mecanicos arqMec[], int &contMec)
{
    struct mecanicos novo;
    int pos;
    cout << "\n\n--- Inclusao de Mecanico ---";
    cout << "\nCodigo: ";
    cin >> novo.codigo;
    cin.ignore();
    if (novo.codigo <= 0)
    {
        cout << "\nCodigo invalido.";
        return;
    }
    pos = busca_mecanico(arqMec, contMec, novo.codigo);
    if (pos != -1)
    {
        cout << "\nMecanico com este codigo ja existe!";
        return;
    }
    cout << "Nome: ";
    gets(novo.nome);
    cout << "Especialidade: ";
    gets(novo.especialidade);
    cout << "Telefone: ";
    gets(novo.telefone);

    // insercao ordenada pelo codigo
    int k = contMec - 1;
    while (k >= 0 && arqMec[k].codigo > novo.codigo)
    {
        arqMec[k + 1] = arqMec[k];
        k--;
    }
    arqMec[k + 1] = novo;
    contMec++;
    cout << "\nMecanico incluido com sucesso!";
}

// -------------------------------------------------------
// abertura de ordem de servico
// e a funcao mais completa: valida veiculo, mecanico,
// servico e peca em sequencia antes de registrar a OS
// tambem desconta a quantidade usada do estoque
// -------------------------------------------------------

void abertura_os(struct ordens_servico arqOS[], int &contOS,
                 struct veiculos arqVei[], int contVei,
                 struct clientes arqCli[], int contCli,
                 struct mecanicos arqMec[], int contMec,
                 struct servicos arqSer[], int contSer,
                 struct pecas arqPec[], int contPec)
{
    struct ordens_servico nova; // OS sendo montada antes de salvar
    int pos, pos2;
    cout << "\n\n--- Abertura de Ordem de Servico ---";
    cout << "\nCodigo da OS: ";
    cin >> nova.codigo;
    cin.ignore();
    cout << "Placa do Veiculo: ";
    gets(nova.placa_veiculo);

    pos = busca_veiculo(arqVei, contVei, nova.placa_veiculo);
    if (pos == -1)
    {
        cout << "\nVeiculo nao encontrado!";
        return;
    }
    cout << "Modelo: " << arqVei[pos].modelo;

    // mostra o nome do cliente dono do veiculo como confirmacao
    pos2 = busca_cliente(arqCli, contCli, arqVei[pos].codigo_cliente);
    if (pos2 != -1)
        cout << "\tCliente: " << arqCli[pos2].nome;

    cout << "\nCodigo do Mecanico: ";
    cin >> nova.codigo_mecanico;
    cin.ignore();
    pos = busca_mecanico(arqMec, contMec, nova.codigo_mecanico);
    if (pos == -1)
    {
        cout << "\nMecanico nao encontrado!";
        return;
    }
    cout << "Nome: " << arqMec[pos].nome << "\tEspecialidade: " << arqMec[pos].especialidade;

    cout << "\nData (dd/mm/aaaa): ";
    gets(nova.data);

    cout << "Codigo do Servico: ";
    cin >> nova.codigo_servico;
    cin.ignore();
    pos = busca_servico(arqSer, contSer, nova.codigo_servico);
    if (pos == -1)
    {
        cout << "\nServico nao encontrado!";
        return;
    }
    cout << "Descricao: " << arqSer[pos].descricao << "\tMao de Obra: R$ " << arqSer[pos].valor_mao_de_obra;

    cout << "\nCodigo da Peca: ";
    cin >> nova.codigo_peca;
    cin.ignore();
    pos = busca_peca(arqPec, contPec, nova.codigo_peca);
    if (pos == -1)
    {
        cout << "\nPeca nao encontrada!";
        return;
    }
    cout << "Descricao: " << arqPec[pos].descricao;
    cout << "\tEstoque disponivel: " << arqPec[pos].quant_estoque;

    // fica pedindo a quantidade ate o usuario informar um valor valido
    int qtd;
    do
    {
        cout << "\nQuantidade de Pecas: ";
        cin >> qtd;
        cin.ignore();
        if (qtd > arqPec[pos].quant_estoque)
            cout << "Quantidade indisponivel! Estoque: " << arqPec[pos].quant_estoque;
    } while (qtd > arqPec[pos].quant_estoque);

    nova.quantidade_peca = qtd;
    arqPec[pos].quant_estoque -= qtd; // desconta do estoque na hora
    arqOS[contOS] = nova;
    contOS++;
    cout << "\nOrdem de Servico aberta com sucesso!";
}

// -------------------------------------------------------
// consulta de peca por codigo
// mostra todos os dados e calcula o valor total em estoque
// -------------------------------------------------------

void consulta_peca(struct pecas arqPec[], int contPec)
{
    int cod, pos;
    cout << "\n\n--- Consulta de Peca ---";
    cout << "\nCodigo da Peca: ";
    cin >> cod;
    cin.ignore();
    pos = busca_peca(arqPec, contPec, cod);
    if (pos == -1)
    {
        cout << "\nPeca nao encontrada!";
        return;
    }
    cout << "\nCodigo: " << arqPec[pos].codigo;
    cout << "\tDescricao: " << arqPec[pos].descricao;
    cout << "\tEstoque: " << arqPec[pos].quant_estoque;
    cout << "\tEstoque Minimo: " << arqPec[pos].estoque_minimo;
    cout << "\tEstoque Maximo: " << arqPec[pos].estoque_maximo;
    cout << "\tPreco Unitario: R$ " << arqPec[pos].preco_unitario;

    // valor total calculado na hora, nao precisa guardar isso na struct
    float total = arqPec[pos].quant_estoque * arqPec[pos].preco_unitario;
    cout << "\tValor Total em Estoque: R$ " << total;
}

// -------------------------------------------------------
// lista as pecas que estao abaixo do estoque minimo
// calcula quanto precisa comprar pra atingir o maximo
// e soma o custo total de reposicao no final
// -------------------------------------------------------

void pecas_abaixo_minimo(struct pecas arqPec[], int contPec)
{
    float total_geral = 0;
    int encontrou = 0; // flag pra saber se achou alguma peca critica
    cout << "\n\n--- Pecas Abaixo do Estoque Minimo ---";
    for (int i = 0; i < contPec; i++)
    {
        if (arqPec[i].quant_estoque < arqPec[i].estoque_minimo)
        {
            encontrou = 1;
            int qtd_comprar = arqPec[i].estoque_maximo - arqPec[i].quant_estoque;
            float valor_compra = qtd_comprar * arqPec[i].preco_unitario;
            total_geral += valor_compra;
            cout << "\n\nCodigo: " << arqPec[i].codigo;
            cout << "\tDescricao: " << arqPec[i].descricao;
            cout << "\tEstoque: " << arqPec[i].quant_estoque;
            cout << "\tEstoque Maximo: " << arqPec[i].estoque_maximo;
            cout << "\tQtd a Comprar: " << qtd_comprar;
            cout << "\tValor da Compra: R$ " << valor_compra;
        }
    }
    if (!encontrou)
        cout << "\nNenhuma peca abaixo do estoque minimo.";
    else
        cout << "\n\nValor Total a ser Gasto na Compra: R$ " << total_geral;
}

// -------------------------------------------------------
// calcula o total arrecadado somando todas as ordens
// o valor de cada OS e: mao de obra + (qtd de peca * preco)
// -------------------------------------------------------

void total_arrecadado(struct ordens_servico arqOS[], int contOS,
                      struct servicos arqSer[], int contSer,
                      struct pecas arqPec[], int contPec)
{
    float total = 0;
    cout << "\n\n--- Total Arrecadado com Ordens de Servico ---";
    for (int i = 0; i < contOS; i++)
    {
        float valor_os = 0; // acumula o valor individual de cada OS

        int pos_ser = busca_servico(arqSer, contSer, arqOS[i].codigo_servico);
        if (pos_ser != -1)
            valor_os += arqSer[pos_ser].valor_mao_de_obra;

        int pos_pec = busca_peca(arqPec, contPec, arqOS[i].codigo_peca);
        if (pos_pec != -1)
            valor_os += arqOS[i].quantidade_peca * arqPec[pos_pec].preco_unitario;

        cout << "\n\nOS " << arqOS[i].codigo;
        cout << "\tPlaca: " << arqOS[i].placa_veiculo;
        cout << "\tValor: R$ " << valor_os;
        total += valor_os;
    }
    cout << "\n\nValor Total Arrecadado: R$ " << total;
}

// -------------------------------------------------------
// main: declara os vetores e os contadores,
// exibe o menu e chama as funcoes conforme a opcao
// -------------------------------------------------------

int main()
{
    // vetores de cada entidade com seus limites definidos
    struct cidades arqCid[20];
    struct clientes arqCli[100];
    struct veiculos arqVei[100];
    struct servicos arqSer[20];
    struct pecas arqPec[50];
    struct mecanicos arqMec[50];
    struct ordens_servico arqOS[200];

    // contadores iniciam em zero, vao crescendo conforme o usuario cadastra
    int contCid = 0, contCli = 0, contVei = 0;
    int contSer = 0, contPec = 0, contMec = 0, contOS = 0;

    int opcao;

    do
    {
        cout << "\n\n========== OFICINA MECANICA ==========";
        cout << "\n 1 - Cadastrar Cidades";
        cout << "\n 2 - Cadastrar Servicos";
        cout << "\n 3 - Cadastrar Pecas";
        cout << "\n 4 - Incluir Cliente";
        cout << "\n 5 - Incluir Veiculo";
        cout << "\n 6 - Incluir Mecanico";
        cout << "\n 7 - Abrir Ordem de Servico";
        cout << "\n 8 - Consultar Peca";
        cout << "\n 9 - Pecas Abaixo do Estoque Minimo";
        cout << "\n10 - Total Arrecadado com Ordens de Servico";
        cout << "\n 0 - Sair";
        cout << "\n\nOpcao: ";
        cin >> opcao;

        // se o usuario digitar letra em vez de numero o cin entra em falha,
        // entao limpa o erro e descarta o que ficou no buffer
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nOpcao invalida!";
            continue;
        }

        cin.ignore();

        switch (opcao)
        {
        case 1:
            leitura_cidades(arqCid, contCid);
            break;
        case 2:
            leitura_servicos(arqSer, contSer);
            break;
        case 3:
            leitura_pecas(arqPec, contPec);
            break;
        case 4:
            inclusao_cliente(arqCli, contCli, arqCid, contCid);
            break;
        case 5:
            inclusao_veiculo(arqVei, contVei, arqCli, contCli);
            break;
        case 6:
            inclusao_mecanico(arqMec, contMec);
            break;
        case 7:
            abertura_os(arqOS, contOS, arqVei, contVei, arqCli, contCli,
                        arqMec, contMec, arqSer, contSer, arqPec, contPec);
            break;
        case 8:
            consulta_peca(arqPec, contPec);
            break;
        case 9:
            pecas_abaixo_minimo(arqPec, contPec);
            break;
        case 10:
            total_arrecadado(arqOS, contOS, arqSer, contSer, arqPec, contPec);
            break;
        case 0:
            cout << "\nEncerrando...";
            break;
        default:
            cout << "\nOpcao invalida!";
        }
    } while (opcao != 0);

    return 0;
}