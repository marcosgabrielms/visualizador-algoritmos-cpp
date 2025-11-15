# 🖥️ Visualizador de Algoritmos em C++ e SFML

Este é um projeto de portfólio que demonstra a implementação de algoritmos de ordenação clássicos (do console) em uma aplicação gráfica interativa usando C++17 e a biblioteca multimídia **SFML**.

O projeto transforma os conceitos teóricos de algoritmos (como os do repositório [estudo-stl-cpp](https://github.com/marcosgabrielms/estudo-stl-cpp)) em uma visualização em tempo real. A implementação inicial foca em trazer o **Bubble Sort** para a vida.

A cada `swap` (troca) de elementos, o algoritmo redesenha todo o vetor na tela, destacando as barras que estão sendo comparadas e trocadas.

### Controles

* **[ S ]** - Inicia a ordenação (Sort)
* **[ R ]** - Reseta e embaralha os dados (Reset)

---

## 🚀 Como Compilar e Rodar (Guia Completo)

Este projeto depende de um ambiente de compilação C++ específico para Windows (MinGW-w64) e da biblioteca SFML. O guia abaixo mostra a forma mais robusta de configurar este ambiente usando **MSYS2**.

### 1. O Ambiente de Compilação (MSYS2)

**Por que usar o MSYS2?**

Para compilar este projeto (que usa `std::thread` e SFML), precisamos de um compilador `g++` que suporte threads **posix** (e não `win32`, como o MinGW antigo). O MSYS2 é um gerenciador de pacotes que instala a versão correta do `g++` (MinGW-w64) e também instala o SFML de uma forma que o compilador o encontre automaticamente.

**Passos da Instalação:**

1.  **Instale o MSYS2:** Baixe e instale de [https://www.msys2.org/](https://www.msys2.org/).
2.  **Abra o Terminal Correto:** No Menu Iniciar, procure e abra o **"MSYS2 MINGW64"**. (No Windows 11, o ícone dele é **azul**, mas o que importa é o nome **MINGW64**).
3.  **Instale o Compilador `g++`:**
    ```bash
    pacman -S mingw-w64-x86_64-toolchain
    ```
4.  **Instale o SFML:**
    ```bash
    pacman -S mingw-w64-x86_64-sfml
    ```

### 2. Clonar o Repositório

No mesmo terminal **MSYS2 MINGW64** (azul), clone este projeto:

```bash
# Navegue até onde você guarda seus projetos
cd /c/Users/seu_usuario/Documents/

git clone [https://github.com/marcosgabrielms/visualizador-algoritmos-cpp.git](https://github.com/marcosgabrielms/visualizador-algoritmos-cpp.git)
cd visualizador-algoritmos-cpp