#ifndef CONTA_CORRENTE_H
#define CONTA_CORRENTE_H

#include "Conta.h"

class ContaCorrente : public Conta {

private:
    double limiteChequeEspecial;

public:
    ContaCorrente(double limiteChequeEspecial, string numero, string titular, double saldo);

    bool sacar(double valor) override;
    void exibirDados() const override;
};

Conta* criar_conta_corrente();

#endif