#ifndef CONTA_POUPANCA_H
#define CONTA_POUPANCA_H

#include "Conta.h"

class ContaPoupanca : public Conta {

private:
    double taxaJuros;

public:
    ContaPoupanca(double taxaJuros, string numero, string titular, double saldo);

    bool sacar(double valor) override;
    void exibirDados() const override;
    void aplicarJuros();
};

Conta* criar_conta_poupanca();

#endif