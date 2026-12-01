#include "Historico.h"
#include <iostream>

using namespace std;

void Historico::registrar(string operacao) {

    Descricao nova;

    nova.operacao = operacao;

    descricoes.push_back(nova);
}

void Historico::exibirHistorico() const {

    int tam = descricoes.size(), i;

    cout << "Histórico de operações: " << endl;

    for(i = 0; i < tam; i++) {

        cout << descricoes[i].operacao << endl;
    }
}