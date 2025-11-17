// tic_tac_toe_interactive_tree.cpp
#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include <cstring> // memcpy
#include <ctime>

struct Node {
    char board[3][3];
    char player;
    std::vector<Node*> children;
    int value;
    Node() : player(' '), value(0) {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                board[i][j] = ' ';
    }
};

// ---------- Estados terminais ----------
enum TerminalState { NAO_TERMINAL, X_VENCE, O_VENCE, EMPATE };

TerminalState isTerminal(const char board[3][3]) {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return (board[i][0] == 'X') ? X_VENCE : O_VENCE;
    }
    for (int j = 0; j < 3; ++j) {
        if (board[0][j] != ' ' &&
            board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return (board[0][j] == 'X') ? X_VENCE : O_VENCE;
    }
    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return (board[0][0] == 'X') ? X_VENCE : O_VENCE;

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return (board[0][2] == 'X') ? X_VENCE : O_VENCE;

    // verifica casas vazias
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                return NAO_TERMINAL;

    return EMPATE;
}

int utility(const char board[3][3]) {
    TerminalState t = isTerminal(board);
    if (t == X_VENCE) return +1;
    if (t == O_VENCE) return -1;
    return 0;
}

// ---------- Geração de filhos ----------
void generateChildren(Node* node) {
    TerminalState t = isTerminal(node->board);
    if (t != NAO_TERMINAL) {
        node->children.clear();
        return;
    }

    char mover = node->player;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (node->board[i][j] == ' ') {
                Node* child = new Node();
                std::memcpy(child->board, node->board, sizeof(child->board));
                child->board[i][j] = mover;
                child->player = (mover == 'X') ? 'O' : 'X';
                node->children.push_back(child);
            }
        }
    }
}

// ---------- Minimax ----------
int minimax(Node* node, char aiPlayer) {
    TerminalState t = isTerminal(node->board);
    if (t != NAO_TERMINAL) {
        node->value = utility(node->board);
        return node->value;
    }

    generateChildren(node);

    if (node->player == aiPlayer) {
        int best = std::numeric_limits<int>::min();
        for (Node* c : node->children) {
            int v = minimax(c, aiPlayer);
            if (v > best) best = v;
        }
        node->value = best;
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (Node* c : node->children) {
            int v = minimax(c, aiPlayer);
            if (v < best) best = v;
        }
        node->value = best;
        return best;
    }
}

// ---------- Melhor jogada ----------
Node* bestMove(Node* root, char aiPlayer) {
    minimax(root, aiPlayer);

    if (root->children.empty())
        return nullptr;

    Node* best = nullptr;

    if (root->player == aiPlayer) {
        int bestVal = std::numeric_limits<int>::min();
        for (Node* c : root->children) {
            if (c->value > bestVal) {
                bestVal = c->value;
                best = c;
            }
        }
    }
    else {
        int bestVal = std::numeric_limits<int>::max();
        for (Node* c : root->children) {
            if (c->value < bestVal) {
                bestVal = c->value;
                best = c;
            }
        }
    }

    return best;
}

// ---------- Liberação da árvore ----------
void freeTree(Node* node) {
    if (!node) return;
    for (Node* c : node->children)
        freeTree(c);
    delete node;
}

// ---------- Utilitários ----------
void printBoard(const char board[3][3]) {
    std::cout << "-------------\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "| ";
        for (int j = 0; j < 3; ++j)
            std::cout << (board[i][j] == ' ' ? '.' : board[i][j]) << " | ";
        std::cout << "\n-------------\n";
    }
}

bool applyMove(char board[3][3], int r, int c, char player) {
    if (r < 0 || r >= 3 || c < 0 || c >= 3) return false;
    if (board[r][c] != ' ') return false;
    board[r][c] = player;
    return true;
}

// ---------- Cria raiz ----------
Node* makeRoot(const char board[3][3], char playerToMove) {
    Node* r = new Node();
    std::memcpy(r->board, board, sizeof(r->board));
    r->player = playerToMove;
    return r;
}

// ---------- MAIN INTERATIVO ----------
int main() {
    std::srand(time(nullptr));
  // inicializa aleatoriedade

    char board[3][3] = {
        { ' ', ' ', ' ' },
        { ' ', ' ', ' ' },
        { ' ', ' ', ' ' }
    };

    // ---------- SORTEIO ----------
    bool aiStarts = (std::rand() % 2 == 0);      // 50% chance
    bool aiIsX = (std::rand() % 2 == 0);      // IA pode ser X ou O

    char aiPlayer, humanPlayer;

    if (aiIsX) aiPlayer = 'X';
    else       aiPlayer = 'O';

    humanPlayer = (aiPlayer == 'X' ? 'O' : 'X');

    // Quem começa?
    char current;
    if (aiStarts) current = aiPlayer;
    else          current = humanPlayer;

    std::cout << "Sorteio realizado:\n";
    std::cout << "IA joga com '" << aiPlayer << "'.\n";
    std::cout << "Humano joga com '" << humanPlayer << "'.\n";
    std::cout << (current == aiPlayer ? "IA comeca.\n" : "Humano comeca.\n");

    // ---------- LOOP PRINCIPAL ----------
    while (true) {
        printBoard(board);
        TerminalState t = isTerminal(board);

        if (t == X_VENCE) { std::cout << "X venceu.\n"; break; }
        if (t == O_VENCE) { std::cout << "O venceu.\n"; break; }
        if (t == EMPATE) { std::cout << "Empate.\n"; break; }

        if (current == humanPlayer) {
            int r, c;
            std::cout << "Sua jogada (linha coluna): ";
            std::cin >> r >> c;
            if (!applyMove(board, r, c, humanPlayer))
                std::cout << "Jogada invalida.\n";
            else
                current = aiPlayer;
        }
        else {
            std::cout << "IA está calculando...\n";

            Node* root = makeRoot(board, aiPlayer);
            Node* best = bestMove(root, aiPlayer);

            if (best != nullptr)
                std::memcpy(board, best->board, sizeof(board));

            freeTree(root);
            current = humanPlayer;
        }
    }

    return 0;
}
