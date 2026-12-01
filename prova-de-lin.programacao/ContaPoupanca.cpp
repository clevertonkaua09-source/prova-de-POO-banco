#include "ContaPoupanca.h"
#include <iostream>
#include <limits>

using namespace std;

ContaPoupanca::ContaPoupanca(double taxaJuros, string numero, string titular, double saldo)
    : Conta(numero, titular, saldo) {

    this->taxaJuros = taxaJuros;
}

bool ContaPoupanca::sacar(double valor) {

    if(valor > saldo || valor <= 0) {
        
        return false;
        
    } else {
        
        saldo = saldo - valor;
        
        return true;
    }
}

void ContaPoupanca::exibirDados() const {

    cout << "Dados da conta:\nNúmero: " << numero << endl;
    cout << "Titular: " << titular << "\nSaldo: " << saldo << endl;
    cout << "Taxa de Juros: " << taxaJuros << endl;
}

void ContaPoupanca::aplicarJuros() {
    
    double novataxa;
    do{
        
        cout << "\nDigite o valor dos juros: ";
        if(!(cin >> novataxa)){
            
            cout<<"\nDigite uma opção válida";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }else{
            
            break;
        }
    }while(1);
    
    taxaJuros = novataxa;
    if(taxaJuros <= 0) {

        cout << "\nDigite uma opção válida.";

    } else {

        saldo = saldo * (taxaJuros/100 + 1);
    }
}

Conta* criar_conta_poupanca() {

    double taxaJuros, saldo;
    string numero, titular;
    Conta* c2;

    cout << "\nDigite o número da conta: ";
    getline(cin >> ws, numero);

    cout << "\nDigite o nome do titular: ";
    getline(cin, titular);

    do {

        cout << "\nDigite a taxa de juros inicial da conta: ";
        
        if(!(cin >> taxaJuros) || taxaJuros <= 0) {
            
            cout << "\nDigite uma opção válida." << endl;
            
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
        } else {
            
            break;
        }
        
    } while(1);

    saldo = 0.0;

    c2 = new ContaPoupanca(taxaJuros, numero, titular, saldo);

    return c2;
}