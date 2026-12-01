#ifndef HISTORICO_H
#define HISTORICO_H

#include <string>
#include <vector>

using namespace std;

typedef struct Descricao {

    string operacao;

} Descricao;

class Historico {

private:
    vector<Descricao> descricoes;

public:
    void registrar(string operacao);
    void exibirHistorico() const;
};

#endif