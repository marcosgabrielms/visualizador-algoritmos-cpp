/*
 * VISUALIZADOR DE ALGORITMOS 
 *
 * Compilação (no terminal MSYS2 MINGW64):
 * g++ main.cpp -o main.exe -std=c++17 -pthread -lsfml-graphics -lsfml-window -lsfml-system
 *
 * Controles:
 * [S] - Inicia a ordenação (Bubble Sort)
 * [R] - Reseta e embaralha os dados
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // Swap e Shuffle
#include <random> // default_random_engine
#include <chrono> // system_clock e milliseconds
#include <thread> // this_thread

#include <SFML/Graphics.hpp> // Biblioteca gráfica SFML

using namespace std;
using namespace sf;

// === FUNÇÕES AUXILIARES ===

/**
 * Embaralha o vetor de dados
 */

 void resetarDados(vector<int>& dados) {
    for (int i = 0; i < dados.size(); i++) { // Preenche o vetor
        dados[i] = i + 1; 
    }
    //Embaralha o vetor
    unsigned semente = chrono::system_clock::now().time_since_epoch().count();
    shuffle(dados.begin(),dados.end(), default_random_engine(semente));
 }

/**
 * Desenha o estado do vetor atual
 * A função é chamada várias vezes por segundo
 */

 void desenharBarras(RenderWindow& janela, const vector<int>& dados, int indiceVermelho = - 1, int indiceVerde = -1) {

    janela.clear(Color::Black);
    float larguraBarra = (float)janela.getSize().x / dados.size();

    for (int i = 0; i < dados.size(); i++) {
        RectangleShape barra;
        float alturaBarra = (float)dados[i] / dados.size() * janela.getSize().y;

        barra.setSize({larguraBarra - 1, alturaBarra});
        barra.setPosition({i * larguraBarra, janela.getSize().y - alturaBarra});
        
        // Cores
        if (i == indiceVermelho) {
            barra.setFillColor(Color::Red); // Cor do item movido
        } else if (i == indiceVerde) {
            barra.setFillColor(Color::Green); // Cor do item comprado
        } else {
            barra.setFillColor(Color::White); // Cor padrão
        }
        janela.draw(barra);
    }
    janela.display();
}
/**
 * Processa os eventos (fechar, teclado)
 * Retorna 'false' se a janela deve fechar.
 */

bool processarEventos(RenderWindow& janela) {
    
    while (auto evento = janela.pollEvent()) {
        if (evento->is<Event::Closed>()){
            janela.close();
            return false; // Sair
        }
    }
    return true; // Continua rodando
}
// --- Algoritmo de Ordenação (Modificado) ---

/**
 * BUBBLE SORT 
 *
 * Modificado para:
 * 1. Receber a 'janela' para poder desenhar.
 * 2. Chamar 'desenharBarras' a cada troca.
 * 3. Chamar 'processarEventos' para não travar a janela.
 * 4. Adicionar uma pausa (sleep_for) para facilitar a visualização.
 */

void bubbleSort(RenderWindow& janela, vector<int>& v) {
    int n = v.size();
    bool trocou;
    for (int i = 0; i < n - 1; i++) {
        trocou = false;

        for (int j = 0; j < n - i - 1; ++j) {
            if (!processarEventos(janela)) return; // Processa eventos para a janela não "morrer"

            if (v[j] > v[j + 1]){
                swap(v[j], v[j + 1]);
                trocou = true;

                desenharBarras(janela, v, j + 1, j); // Desenha o estado atual, destacando os que trocaram

                this_thread::sleep_for(chrono::milliseconds(1)); //Pausa de 1ms para visualizar a troca
            }
        }
        if (!trocou) break; // Se não houve trocas nesta passada, já está ordenado
    }

    desenharBarras(janela, v); // Desenho final
}

// === FUNÇÃO MAIN ===

int main() {

    // 1 - CONFIGURAÇÃO
    RenderWindow janela(VideoMode(Vector2u{800, 600}), "Visualizador de Algoritmos");
    janela.setFramerateLimit(60);

    vector<int> dados(50); // 50 barras
    resetarDados(dados);

    cout<< "Controles:" << endl;
    cout<< " [S] - Iniciar Bubble Sort" << endl;
    cout<< " [R] - Resetar / Embaralhar" << endl;

    // 2 - LOOP PRINCIPAL
    while (janela.isOpen()) {

        // 3 - PROCESSAMENTO DE EVENTOS
        if (!processarEventos(janela)) break;

        // Verifica se o 'S' foi pressionado
        if (Keyboard::isKeyPressed(Keyboard::Key::S)) {
            cout << "Iniciando Bubble Sort" << endl;
            bubbleSort(janela, dados);
            cout << "Ordenacao Realizada." << endl;
        }

        // Verifica se o 'R' foi pressionado
        if (Keyboard::isKeyPressed(Keyboard::Key::R)) {
            cout << "Resetando Dados" << endl;
            resetarDados(dados);
        }

        //4 - DESENHO (ESTADO DE PARADO)
        desenharBarras(janela, dados);
    }
    return 0;
}