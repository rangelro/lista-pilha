#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

struct No{
    char dado;
    No* prox;



    No(char valor){
        dado = valor;
        prox = nullptr;
    }
};

struct Pilha{
    No* topo;

    Pilha (){
        topo = nullptr;
    }

    ~Pilha(){
        while(topo != nullptr){
            No* temp = topo;
            topo = topo->prox;
            delete temp;
        }
    }

    void empilhar(char valor){
        No* novoNo =  new No(valor);
        novoNo->prox = topo; // aponta para o antigo topo
        topo = novoNo; // novoNo se torna o novo topo
    }

    char desempilhar(){
        if(topo ==  nullptr){
            throw runtime_error("Pilha vazia");
        }
        No* temporario = topo;
        char valor = topo->dado;
        topo = topo->prox;
        delete temporario;
        return valor;
    }

    void imprimir(){
        No* atual = topo;
        while(atual != nullptr){
            cout << atual->dado << " ";
            atual = atual->prox;
        }
        cout << endl;
    }

    char verTopo(){
        if(topo == nullptr){
            throw runtime_error("Pilha vazia");
        }
        return topo->dado;
    }

    bool estaVazia(){
        return topo == nullptr;
    }

    bool verificarBalanceamento(string expressao){
        Pilha pilhaAuxiliar;

        for(char caractere : expressao){

            if(caractere == '(' || caractere == '{' || caractere == '['){ //verifica se é um caractere de abertura
                pilhaAuxiliar.empilhar(caractere);
            
            }
            else if(caractere == ')' || caractere == '}' || caractere == ']'){ // verifica se é um caractere de fechamento
                if(pilhaAuxiliar.estaVazia()){ // verifica se a pilha está vazia antes de desempilhar
                    return false; // Fecha sem abrir
                }

                char topo = pilhaAuxiliar.verTopo(); // obtém o caractere do topo da pilha auxiliar

                if((caractere == ')' && topo != '(') || // verifica se os caracteres correspondem
                   (caractere == '}' && topo != '{') ||
                   (caractere == ']' && topo != '[')){
                    return false; // se não corresponderem, retorna falso
                }
                pilhaAuxiliar.desempilhar(); // desempilha o caractere correspondente
            }

        }
        return pilhaAuxiliar.estaVazia(); // se a pilha auxiliar estiver vazia, todos os caracteres foram balanceados
    }

};

int main(){


    string expressoes [] = {
        "(a + b)",
        "{[a * (b + c)]}",
        "a + {b - [c * d]}",
        "a + (b",
        "{[a * b]",
        "(a + b)}",
        "a + {b - [c * d}"
    };

    for( string expres : expressoes){
        cout<< expres <<" -> " 
        << (Pilha().verificarBalanceamento(expres) ? "Balanceada" : "Desbalanceada")
        << endl;
    }
    return 0;

}