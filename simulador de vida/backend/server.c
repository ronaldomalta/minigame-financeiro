#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#endif

#define PORT 8080
#define BUFFER_SIZE 2048

// --- VARIÁVEIS GLOBAIS ---
int meses_vividos = 0, idade_anos = 18, dinheiro = 5000;
int salario = 1200, despesas = 900, felicidade = 100;
int formacao = 0; // 0: Nenhum, 1: TI, 2: ADM, 3: Medicina
int casa_tipo = 0; // 0: Nenhum, 1: Apartamento
int carro_tipo = 0; // 0: Nenhum, 1: Popular, 2: SUV, 3: Esportivo
char mensagem_evento[256] = "Bem-vindo à vida adulta!";

// --- LÓGICA DE NEGÓCIOS ---

void avancar_mes() {
    meses_vividos++;
    if (meses_vividos % 12 == 0) idade_anos++;

    int custo_vida = despesas;
    
    // Gastos extras por ter carro (Manutenção/Combustível)
    if (carro_tipo == 1) custo_vida += 200;
    else if (carro_tipo == 2) custo_vida += 500;
    else if (carro_tipo == 3) custo_vida += 1200;

    dinheiro += (salario - custo_vida);
    strcpy(mensagem_evento, "O tempo passou... Saldo atualizado!");
}

void comprar_faculdade(int tipo) {
    int custo = 0;
    char curso[20];
    if (tipo == 1) { custo = 2000; strcpy(curso, "TI"); }
    else if (tipo == 2) { custo = 5000; strcpy(curso, "ADM"); }
    else if (tipo == 3) { custo = 15000; strcpy(curso, "Medicina"); }

    if (dinheiro >= custo && formacao == 0) {
        dinheiro -= custo;
        formacao = tipo;
        sprintf(mensagem_evento, "Parabéns! Você se formou em %s! 🎓", curso);
    } else {
        strcpy(mensagem_evento, "Sem dinheiro ou você já tem um diploma.");
    }
}

void procurar_emprego() {
    if (formacao == 1) { salario = 5000; despesas = 1500; strcpy(mensagem_evento, "Virou Dev! Salário subiu para 5k. 💻"); }
    else if (formacao == 2) { salario = 4500; despesas = 1300; strcpy(mensagem_evento, "Virou Gerente! Salário de 4.5k. 📊"); }
    else if (formacao == 3) { salario = 15000; despesas = 5000; strcpy(mensagem_evento, "Doutor! Salário de 15k, mas custo de vida alto. 🩺"); }
    else { strcpy(mensagem_evento, "Sem faculdade, você continua no subemprego."); }
}

void comprar_carro(int tipo) {
    int custo = 0;
    if (tipo == 1) custo = 15000;
    else if (tipo == 2) custo = 40000;
    else if (tipo == 3) custo = 12000;

    if (dinheiro >= custo) {
        dinheiro -= custo;
        carro_tipo = tipo;
        strcpy(mensagem_evento, "Carro novo na garagem! 🚗");
        felicidade += 20;
    } else {
        strcpy(mensagem_evento, "Saldo insuficiente para este carro.");
    }
}

void comprar_imovel() {
    if (dinheiro >= 50000 && casa_tipo == 0) {
        dinheiro -= 50000;
        casa_tipo = 1;
        strcpy(mensagem_evento, "Dono do próprio AP! 🏢");
    } else {
        strcpy(mensagem_evento, "Dinheiro insuficiente (50k) ou já tem casa.");
    }
}

// --- COMUNICAÇÃO ---

void enviar_json(SOCKET client_socket) {
    char json[BUFFER_SIZE], response[BUFFER_SIZE * 2];
    sprintf(json, "{\"idade\": %d, \"dinheiro\": %d, \"salario\": %d, \"despesas\": %d, \"felicidade\": %d, \"tem_casa\": %d, \"mensagem\": \"%s\"}",
            idade_anos, dinheiro, salario, despesas, felicidade, casa_tipo, mensagem_evento);

    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: application/json; charset=UTF-8\r\nAccess-Control-Allow-Origin: *\r\nConnection: close\r\n\r\n%s", json);
    send(client_socket, response, (int)strlen(response), 0);
}

int main() {
    #ifdef _WIN32
        WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    #endif

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in address = { .sin_family = AF_INET, .sin_addr.s_addr = INADDR_ANY, .sin_port = htons(PORT) };
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 5);

    printf("Servidor pronto! Rodando em http://localhost:8080\n");

    while (1) {
        SOCKET new_socket = accept(server_fd, NULL, NULL);
        if (new_socket != INVALID_SOCKET) {
            char buffer[BUFFER_SIZE] = {0};
            recv(new_socket, buffer, BUFFER_SIZE, 0);
            
            // Roteamento de todas as ações do HTML
            if (strstr(buffer, "/api/avancar")) avancar_mes();
            else if (strstr(buffer, "/api/faculdade_ti")) comprar_faculdade(1);
            else if (strstr(buffer, "/api/faculdade_adm")) comprar_faculdade(2);
            else if (strstr(buffer, "/api/faculdade_med")) comprar_faculdade(3);
            else if (strstr(buffer, "/api/emprego")) procurar_emprego();
            else if (strstr(buffer, "/api/comprar_carro&tipo=1")) comprar_carro(1);
            else if (strstr(buffer, "/api/comprar_carro&tipo=2")) comprar_carro(2);
            else if (strstr(buffer, "/api/comprar_carro&tipo=3")) comprar_carro(3);
            else if (strstr(buffer, "/api/imovel&acao=1")) comprar_imovel();

            enviar_json(new_socket);
            closesocket(new_socket);
        }
    }
    return 0;
}