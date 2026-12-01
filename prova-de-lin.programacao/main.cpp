#include <bits/stdc++.h>
#include "Conta.h"
#include "ContaCorrente.h"
#include "ContaPoupanca.h"
#include "Historico.h"
#include <sstream>
#include <iomanip>
using namespace std;

int menu() {

    int op;

    cout << "\n===================================\n\t\tMENU\n===================================" << endl;
    cout << "\n1-Cadastrar contas.\n2-Realizar depósito.\n3-Sacar.\n4-Consultar saldos.\n5-Aplicar juros à poupança.\n6-Exibe histórico.\n0-Encerrar operações." << endl;
    cout << "\n===================================" << endl;
    cout << "\nDigite um número correspondênte a opção desejada: ";

    if(!(cin >> op)) {
        
        return -1;
        
    } else {
        
        return op;
    }
}

int main() {

    int op, tipo, tam, id = 0;

    Conta *c1, *c2;

    vector<Conta*> contas;

    double valor = 0;

    ContaPoupanca* poupanca;

    Historico historico;

    string operacao;
    
    ostringstream ss;
    
    do {
        
        op = menu();
        
        switch(op) {
            
            case 0:
                
                for(Conta* conta : contas) {
                    
                    delete conta;
                }
                
                cout << "\nEncerrando programa." << endl;
                
                break;
                
             case 1:
                
                cout << "\nDigite o tipo de conta que será cadastrada(1-Conta corrente, 2-Conta poupança): ";
                
                if(!(cin >> tipo)) {
                    
                    cout << "\nDigite uma opção válida!" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    
                } else if(tipo > 2 || tipo < 1) {
                    
                    cout << "\nDigite uma opção válida!" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    
                } else {
                    
                    if(tipo == 1) {
                        
                        c1 = criar_conta_corrente();
                        
                        contas.push_back(c1);
                        
                        operacao = "\nConta corrente: " + c1->getNumero() + " - Registrada";
                        
                        historico.registrar(operacao);
                        
                        c1->exibirDados();
                        
                    }else{
                        
                        c2 = criar_conta_poupanca();
                        
                        contas.push_back(c2);
                        
                        operacao = "\nConta poupança: " + c2->getNumero() + " - Registrada";
                        
                        historico.registrar(operacao);
                        
                        c2->exibirDados();
                    }
                }
                
                break;
                
            case 2:
                
                tam = contas.size();
                
                if(tam != 0) {
                    
                    id = contas[0]->depositar(contas, &valor);
                    
                    if(id != -1) {
                        ss.str("");
                        ss.clear();
                        ss << fixed << setprecision(2) << valor;
                        
                        operacao = "\nConta: " + contas[id]->getNumero() +" recebeu um deposito de R$: " + ss.str();
                        
                        historico.registrar(operacao);
                    } else {
                        
                        cout << "\nNenhuma conta foi cadastrada." << endl;
                    }
                }else{
                    
                    cout<<"\nNão tem contas registradas."<<endl;
                    
                }      
                break;
                
                case 3:
                
                id = busca(contas);
                
                if(id != -1) {
                    
                    do {
                       
                        cout << "Digite o valor que desejar sacar: " << endl;
                        if(!(cin >> valor) || valor <= 0) {
                            
                            cout << "\nDigite uma opção válida.";
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            
                        }else{
                            
                            break;
                        }
                        
                    } while(1);
                        
                    if(contas[id]->sacar(valor)) {
                        
                        cout << "\nSaque realizado com sucesso." << endl << "Estado atual da conta:" << endl;
                        
                        contas[id]->exibirDados();
                        ss.str("");
                        ss.clear();
                        ss << fixed << setprecision(2) << valor;
    
                        operacao = "\nConta: " + contas[id]->getNumero() +" teve R$: " + ss.str()+" retirado.";
                      
                        historico.registrar(operacao);
                        
                    } else {
                        
                        cout << "\nO saque falhou tente novamente." << endl;
                    }
                }
                
                break;
                
                case 4:
                
                do {
                    
                    cout << "\nEscolha uma opção:" << endl << "1-Verifica saldo específico" << endl << "2-Consulta todos os saldos." << endl;
                    cout << "\nDigite sua escolha: ";
                    
                    if(!(cin >> tipo)) {
                        
                        cout << "\nDigite uma opção válida";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        
                    } else {
                        
                        if(tipo == 1) {
                            
                            id = busca(contas);
                            
                            if(id != -1) {
                                
                                operacao = "\nA conta " + contas[id]->getNumero() + " foi verificada";
                                
                                historico.registrar(operacao);
                            }
                            
                        } else {
                            
                            tam = contas.size();
                            
                            if(tam != 0) {
                                
                                for(int i = 0; i < tam; i++) {
                                    
                                    contas[i]->exibirDados();
                                }
                                
                                operacao = "\nTodas as contas foram verificadas";
                                
                                historico.registrar(operacao);
                                
                            } else {
                                
                                cout << "\nNenhuma conta foi cadastrada." << endl;
                            }
                        }
                        
                        break;
                    }
                    
                } while(1);
                
                break;
                
                case 5:
                
                id = busca(contas);
                
                if(id != -1) {
                    
                    poupanca = dynamic_cast<ContaPoupanca*>(contas[id]);
                    
                    if(poupanca != nullptr) {
                        
                        poupanca->aplicarJuros();
                        
                        operacao = "A taxa de juros da conta " + contas[id]->getNumero() + " recebeu reajuste a taxa de juros";
                        
                        historico.registrar(operacao);
                        
                    } else {
                        
                        cout << "\nA conta não é do tipo conta poupança." << endl;
                    }
                }
                
                break;
                
                case 6:
                
                cout<<"\n========== HISTÓRICO =========="<<endl;
                
                historico.exibirHistorico();
                
                cout<<"===================================";
                
                break;
                
            default:
                
                cout << "\nDigite uma opção válida" << endl;
                
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }   
    } while(op != 0);

    return 0;
}