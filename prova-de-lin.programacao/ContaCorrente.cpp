#include "ContaCorrente.h"
#include <iostream>
#include <limits>

using namespace std;

ContaCorrente::ContaCorrente(double limiteChequeEspecial, string numero, string titular, double saldo)
    : Conta(numero, titular, saldo) {

    this->limiteChequeEspecial = limiteChequeEspecial;
}

bool ContaCorrente::sacar(double valor) {

    if((limiteChequeEspecial + saldo) < valor || valor <= 0) {
        
        return false;
        
    } else {
       
        if(valor > saldo) {
            
            valor = valor - saldo;
            saldo = 0;
            limiteChequeEspecial = limiteChequeEspecial - valor;
            
        } else {
            
            saldo = saldo - valor;
        }
        
        return true;
    }
}

void ContaCorrente::exibirDados() const {

    cout << "Dados da conta:\nNúmero: " << numero << endl;
    cout << "Titular: " << titular << "\nSaldo: " << saldo << endl;
    cout << "Limite de Cheque especial: " << limiteChequeEspecial << endl;
}

Conta* criar_conta_corrente() {

    double limiteChequeEspecial, saldo;
    string numero, titular;
    Conta* c1;

    cout << "\nDigite o número da conta: ";
    getline(cin >> ws, numero);

    cout << "\nDigite o nome do titular: ";
    getline(cin, titular);

    do {
        
        cout << "\nDigite o limite do cheque especial: ";
        
        if(!(cin >> limiteChequeEspecial) || limiteChequeEspecial <= 0) {
            
            cout << "\nDigite uma opção válida." << endl;
            
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
        } else {
            
            break;
        }
        
    } while(1);

    saldo = 0.0;

    c1 = new ContaCorrente(limiteChequeEspecial, numero, titular, saldo);

    return c1;
}