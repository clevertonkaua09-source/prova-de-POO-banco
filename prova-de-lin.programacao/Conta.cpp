#include "Conta.h"
#include <iostream>
#include <limits>

using namespace std;

Conta::Conta(string numero, string titular, double saldo) {

    this->numero = numero;
    this->titular = titular;
    this->saldo = saldo;
}

double Conta::consultarSaldo(){

    return saldo;
}

int Conta::depositar(vector<Conta*> contas, double *valor){

    string busca;
    int tam = contas.size(), ind = 0, i;

    cout << "\nDigite o número correspondente a conta: " << endl;
    getline(cin >> ws, busca);

    for(i = 0; i < tam; i++) {

        if(contas[i]->numero == busca) {

            ind = 1;
            break;
        }
    }

    if(ind == 1) {

        do {

            cout << "\nDigite a quantidade que deseja depositar: " << endl;

            if(!(cin >> *valor) || *valor <= 0) {

                cout << "\nDigite uma opção válida.";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

            } else {

                contas[i]->saldo = contas[i]->saldo + *valor;
                break;
            }

        } while(1);

        return i;

    } else {

        cout << "Conta não cadastrada." << endl;
        return -1;
    }
}

string Conta::getNumero() const{

    return numero;
}

Conta::~Conta() = default;


int busca(vector<Conta*> contas){

    int i, tam = contas.size(), ind = 0;
    string busca;

    cout << "\nDigite o número da conta: ";
    getline(cin >> ws, busca);

    if(!contas.empty()) {

        for(i = 0; i < tam; i++) {

            if(contas[i]->getNumero() == busca) {

                ind = 1;
                break;
            }
        }

        if(ind != 1) {

            cout << "\nA conta não está cadastrada.";

            return -1;

        } else {

            cout << "\nConta cadastrada" << endl;
            contas[i]->exibirDados();

            return i;
        }

    } else {

        cout << "\nNenhuma conta foi cadastrada." << endl;
        return -1;
    }
}