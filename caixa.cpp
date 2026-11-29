#include <iomanip> // essa biblioteca é necessária para usar setprecision
#include <iostream> // essa biblioteca é necessária para usar cout
#include <memory> // essa biblioteca é necessária para usar smart pointers
#include <sstream> // essa biblioteca é necessária para usar ostringstream
#include <string> // essa biblioteca é necessária para usar string
#include <vector> // essa biblioteca é necessária para usar vector

using namespace std;


// função para formatar o valor monetário com duas casas decimais
string dinheiro(double valor) {
    ostringstream ss;
    ss << "R$" << fixed << setprecision(2) << valor;
    return ss.str();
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

// ======================= Conta Poupança =======================
class ContaPoupanca : public Conta {
private:
    double taxaJuros;  // em porcentagem (ex.: 1.5 = 1,5%)

public:
    ContaPoupanca(int numero, const string& titular, double saldoInicial, double taxa)
        : Conta(numero, titular, saldoInicial), taxaJuros(taxa) {}

    // Só pode sacar até o valor do saldo
    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            return false;
        }
        if (valor > saldo) {
            cout << "Saque negado: saldo insuficiente.\n";
            return false;
        }
        saldo -= valor;
        registrar("Saque: -" + dinheiro(valor));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    // Acrescenta rendimentos ao saldo conforme a taxa
    void aplicarJuros() {
        double rendimento = saldo * taxaJuros / 100.0;
        saldo += rendimento;
        registrar("Juros aplicados: +" + dinheiro(rendimento));
        cout << "Juros aplicados: " << dinheiro(rendimento) << "\n";
    }

    void exibirDados() const override {
        cout << "[Poupanca] ";
        Conta::exibirDados();
        cout << " | Taxa de juros: " << taxaJuros << "%\n";
    }
};

// ======================= Funções auxiliares de entrada =======================
double lerNumero(const string& mensagem) {
    while (true) {
        cout << mensagem;
        string linha;
        getline(cin, linha);
        for (char& c : linha)
            if (c == ',') c = '.';  // aceita vírgula
        try {
            size_t pos;
            double valor = stod(linha, &pos);
            if (pos == linha.size()) return valor;
        } catch (...) {
        }
        cout << "Entrada invalida. Digite um numero.\n";
    }
}

int lerInteiro(const string& mensagem) {
    while (true) {
        cout << mensagem;
        string linha;
        getline(cin, linha);
        try {
            size_t pos;
            int valor = stoi(linha, &pos);
            if (pos == linha.size()) return valor;
        } catch (...) {
        }
        cout << "Entrada invalida. Digite um numero inteiro.\n";
    }
}

Conta* buscarConta(const vector<unique_ptr<Conta>>& contas, int numero) {
    for (const auto& c : contas)
        if (c->getNumero() == numero) return c.get();
    return nullptr;
}

// Pede o número da conta e retorna o ponteiro (ou nullptr se não existir)
Conta* selecionarConta(const vector<unique_ptr<Conta>>& contas) {
    int numero = lerInteiro("Numero da conta: ");
    Conta* conta = buscarConta(contas, numero);
    if (!conta) cout << "Conta nao encontrada.\n";
    return conta;
}

// ======================= Operações do menu =======================
void cadastrarConta(vector<unique_ptr<Conta>>& contas) {
    cout << "\n1 - Conta Corrente\n2 - Conta Poupanca\n";
    int tipo = lerInteiro("Tipo de conta: ");
    if (tipo != 1 && tipo != 2) {
        cout << "Tipo invalido.\n";
        return;
    }

    int numero = lerInteiro("Numero da conta: ");
    if (buscarConta(contas, numero)) {
        cout << "Ja existe uma conta com esse numero.\n";
        return;
    }

    cout << "Titular: ";
    string titular;
    getline(cin, titular);

    double saldoInicial = lerNumero("Saldo inicial: ");
    if (saldoInicial < 0) {
        cout << "Saldo inicial nao pode ser negativo.\n";
        return;
    }

    if (tipo == 1) {
        double limite = lerNumero("Limite de cheque especial: ");
        if (limite < 0) {
            cout << "Limite nao pode ser negativo.\n";
            return;
        }
        contas.push_back(make_unique<ContaCorrente>(numero, titular, saldoInicial, limite));
    } else {
        double taxa = lerNumero("Taxa de juros (%): ");
        if (taxa < 0) {
            cout << "Taxa nao pode ser negativa.\n";
            return;
        }
        contas.push_back(make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa));
    }
    cout << "Conta cadastrada com sucesso!\n";
}

void aplicarJurosPoupanca(const vector<unique_ptr<Conta>>& contas) {
    Conta* conta = selecionarConta(contas);
    if (!conta) return;

    // Juros só existem na poupança: verifica o tipo real do objeto
    ContaPoupanca* poupanca = dynamic_cast<ContaPoupanca*>(conta);
    if (!poupanca) {
        cout << "Juros so podem ser aplicados em Conta Poupanca.\n";
        return;
    }
    poupanca->aplicarJuros();
}

void listarContas(const vector<unique_ptr<Conta>>& contas) {
    cout << "\n--- Contas cadastradas ---\n";
    if (contas.empty()) {
        cout << "Nenhuma conta cadastrada.\n";
        return;
    }
    for (const auto& c : contas) c->exibirDados();
}


// ======================= Programa principal =======================
int main() {
    vector<unique_ptr<Conta>> contas;
    int opcao;

    do {
        cout << "\n===== CAIXA ELETRONICO =====\n"
             << "1 - Cadastrar conta\n"
             << "2 - Depositar\n"
             << "3 - Sacar\n"
             << "4 - Consultar saldo\n"
             << "5 - Aplicar juros (poupanca)\n"
             << "6 - Exibir dados das contas\n"
             << "7 - Exibir historico de transacoes\n"
             << "0 - Sair\n";
        opcao = lerInteiro("Escolha: ");

        switch (opcao) {
            case 1:
                cadastrarConta(contas);
                break;
            case 2:
                if (Conta* c = selecionarConta(contas))
                    c->depositar(lerNumero("Valor do deposito: "));
                break;
            case 3:
                if (Conta* c = selecionarConta(contas))
                    c->sacar(lerNumero("Valor do saque: "));
                break;
            case 4:
                if (Conta* c = selecionarConta(contas))
                    cout << "Saldo atual: " << dinheiro(c->consultarSaldo()) << "\n";
                break;
            case 5:
                aplicarJurosPoupanca(contas);
                break;
            case 6:
                listarContas(contas);
                break;
            case 7:
                if (Conta* c = selecionarConta(contas)) c->exibirHistorico();
                break;
            case 0:
                cout << "Encerrando o sistema. Ate logo!\n";
                break;
            default:
                cout << "Opcao invalida.\n";
        }
    } while (opcao != 0);

    return 0;
}