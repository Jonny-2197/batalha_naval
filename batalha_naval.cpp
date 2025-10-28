#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int TAM = 10;
const char VAZIO = ' ';
const char NAVIO = 'N';
const char ACERTO = 'O';
const char ERRO = 'X';



void mostrarTabuleiro(char tabuleiro[TAM][TAM]) {
    cout << "    A  B  C  D  E  F  G  H  I  J" << endl;
    for (int i = 0; i < TAM; i++) {
        if (i < 9) cout << i + 1 << "  ";
        else cout << i + 1 << " ";
        for (int j = 0; j < TAM; j++) {
          if(tabuleiro[i][j] == NAVIO) {
         cout << "[ ]";
            } else {
            cout << "[" << tabuleiro[i][j] << "]";
            }
        }
 cout << endl;
    }
}

int podeColocar(char tabuleiro[TAM][TAM], int x , int y, int tamanho, int horizontal) {
    if (horizontal == 1) {
     if (y + tamanho > TAM) return 0;
        for (int j = 0; j< tamanho; j++) {
    if (tabuleiro[x][y + j] == NAVIO) return 0; // se for 1 ele mete se for 0 ele n mete por ter navios
        }
    } else {
     if (x + tamanho > TAM) return 0;
    for (int i = 0; i < tamanho; i++) {
   if (tabuleiro[x + i][y] == NAVIO) return 0;
        }
    }
    return 1;
}

void gerarTabuleiro(char tabuleiro[TAM][TAM]) {
    srand(time(0));
    
    int navios[] = {5, 4, 3, 3, 2};
    
    for (int n = 0; n < 5; n++) {
        int tamanho = navios[n];
     int colocado = 0;
        
        while (!colocado) {
    int x = rand() % TAM;
     int y = rand() % TAM;
     int horizontal = rand() % 2;

          if (podeColocar(tabuleiro, x, y, tamanho, horizontal)) {
      for (int i = 0; i < tamanho; i++) {
               if (horizontal == 1)
                tabuleiro[x][y + i] = NAVIO; // horizontal e adiciona mais 1 barco ao lado
                else
          tabuleiro[x + i][y] = NAVIO;
                }
             colocado = 1;
            }
        }
    }
}

int contarNaviosRestantes(char tabuleiro[TAM][TAM]) {
    int cont = 0;
    for (int i = 0; i < TAM; i++)
        for (int j = 0; j < TAM; j++)
    if (tabuleiro[i][j] == NAVIO)
            cont++;
    return cont;
}


bool lerCoordenada(int &linha, int &coluna) {
    string entrada;
    int numero;

    cout << "\nEscreve a letra (A-J / a-j): ";
    cin >> entrada; 
    

    if (entrada.length() != 1) {
     cout << "Escreve a letra(A-J / a-j)!\n";
     return false;
    }
    
    char letra = entrada[0];
    
// va ver se ta direite iss
    if (!(letra >= 'A' && letra <= 'J') && !(letra >= 'a' && letra <= 'j')) {
    cout << "mete entre A-J / a-j.\n";
    return false;
    }

//converte a letra pa numero
    if (letra >= 'A' && letra <= 'J') coluna = letra - 'A';
    else if (letra >= 'a' && letra <= 'j') coluna = letra - 'a';

    cout << "Escreve o número (1-10): ";
    
//se é numero
    if (!(cin >> numero)) {
        cout << "meteste alguma letra malandro?\n";
        return false;
    }


//se ta entre 1 e o 10
    if (numero < 1 || numero > 10) {
        cout << "tem de ser entre 1 e 10.\n";
        return false;
    }

    linha = numero - 1;
    return true;

}
//feito por João Medeiros e Tadeu Melo
int main() {
    char repetir;
    
    do {
        char tabOculto[TAM][TAM], tabVisivel[TAM][TAM];
        int naviosRestantes, tiros = 0, x, y;

        gerarTabuleiro(tabOculto);
        
        for (int i = 0; i < TAM; i++)
            for (int j = 0; j < TAM; j++)
                tabVisivel[i][j] = VAZIO;

        cout << "BATALHA NAVAL" << endl;
        naviosRestantes = contarNaviosRestantes(tabOculto);

        while (naviosRestantes > 0) {
            mostrarTabuleiro(tabVisivel);
            
            if (!lerCoordenada(x, y)) continue;

            if (tabVisivel[x][y] == ACERTO || tabVisivel[x][y] == ERRO) {
                cout << "Já atiraste ai amigo\n";
                continue;
            }

            tiros++;

            if (tabOculto[x][y] == NAVIO) {
                cout << "Falta-te " << naviosRestantes - 1<< endl;
                cout << "Acertaste com sorte!\n";
                tabVisivel[x][y] = ACERTO;
                tabOculto[x][y] = VAZIO;
                naviosRestantes--;
            } else {
                cout << "Era uma nica mais ao lado\n";
                tabVisivel[x][y] = ERRO;
            }
        }

        cout << "\n Parabéns destruiste os navios em " << tiros << " tiros!\n";
        

        cout << "\nQueres jogar mais uma vezinha? (s/n): ";
        cin >> repetir;
        
    } while (repetir == 's' || repetir == 'S');
    
    cout << "isso deu trabalho por isso devem ter gostado :)!\n";
    return 0;
}
