#ifndef CONTA_H
#define CONTA_H

#include <string>
#include <vector>

using namespace std;

class Conta {

protected:
    string numero;
    string titular;
    double saldo;

public:
    Conta(string numero, string titular, double saldo);

    virtual bool sacar(double valor) = 0;
    virtual void exibirDados() const = 0;
    double consultarSaldo();

    int depositar(vector<Conta*> contas, double *valor);

    string getNumero() const;

    virtual ~Conta();
};

int busca(vector<Conta*> contas);

#endif