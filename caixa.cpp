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

// ======================= Classe abstrata Conta =======================
class Conta {
protected:
    int numero;
    string titular;
    double saldo;
    vector<string> historico;

    void registrar(const string& descricao) { historico.push_back(descricao); }

public:
    Conta(int numero, const string& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        if (saldoInicial > 0)
            registrar("Saldo inicial: " + dinheiro(saldoInicial));
    }

    virtual ~Conta() = default;

    int getNumero() const { return numero; }

    // Depósito: permitido em qualquer tipo de conta
    void depositar(double valor) {
        if (valor <= 0) {
            cout << "Valor de deposito invalido.\n";
            return;
        }
        saldo += valor;
        registrar("Deposito: +" + dinheiro(valor));
        cout << "Deposito realizado com sucesso!\n";
    }

    // Saque: cada tipo de conta tem sua regra (polimorfismo)
    virtual bool sacar(double valor) = 0;

    double consultarSaldo() const { return saldo; }

    virtual void exibirDados() const {
        cout << "Conta: " << numero << " | Titular: " << titular
             << " | Saldo: " << dinheiro(saldo);
    }

    void exibirHistorico() const {
        cout << "\n--- Historico da conta " << numero << " ---\n";
        if (historico.empty()) {
            cout << "Nenhuma transacao registrada.\n";
            return;
        }
        for (const string& item : historico)
            cout << "- " << item << "\n";
    }
};

// ======================= Conta Corrente =======================
class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(int numero, const string& titular, double saldoInicial, double limite)
        : Conta(numero, titular, saldoInicial), limiteChequeEspecial(limite) {}

    // Pode sacar usando o limite do cheque especial
    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            return false;
        }
        if (valor > saldo + limiteChequeEspecial) {
            cout << "Saque negado: ultrapassa saldo + limite de cheque especial.\n";
            return false;
        }
        saldo -= valor;
        registrar("Saque: -" + dinheiro(valor));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void exibirDados() const override {
        cout << "[Corrente] ";
        Conta::exibirDados();
        cout << " | Limite especial: " << dinheiro(limiteChequeEspecial) << "\n";
    }
};