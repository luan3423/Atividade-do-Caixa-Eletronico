#include <iomanip> // essa biblioteca é necessária para usar setprecision
#include <iostream> // essa biblioteca é necessária para usar cout
#include <memory> // essa biblioteca é necessária para usar smart pointers
#include <sstream> // essa biblioteca é necessária para usar ostringstream
#include <string> // essa biblioteca é necessária para usar string
#include <vector> // essa biblioteca é necessária para usar vector

using namespace std;


// função para formatar o valor monetário com duas casas decimais
string dinheiro(double valor) {
    ostringstream oss;
    oss << fixed << setprecision(2) << valor;
    return oss.str();
}

class Conta {
protected:
    int numero;
    string titular;
    double saldo;
    vector<string> historico; // vetor para armazenar o histórico de transações

    void registrarTransacao(const string& transacao) {
            historico.push_back(transacao);
    }


public:
    Conta(int numero, const string& titular, double saldoInicial)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        registrarTransacao("Conta criada com saldo inicial: " + dinheiro(saldoInicial));
    }

    virtual ~Conta() = default;

    virtual void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            registrarTransacao("Depósito: " + dinheiro(valor));
        } else {
            cout << "Valor de depósito inválido." << endl;
        }
    }

    virtual void sacar(double valor) {
        if (valor > 0 && valor <= saldo) {
            saldo -= valor;
            registrarTransacao("Saque: " + dinheiro(valor));
        } else {
            cout << "Valor de saque inválido ou saldo insuficiente." << endl;
        }
    }

    double getSaldo() const {
        return saldo;
    }

    void exibirHistorico() const {
        cout << "Histórico de transações da conta " << numero << ":" << endl;
        for (const auto& transacao : historico) {
            cout << transacao << endl;
        }
    }
};