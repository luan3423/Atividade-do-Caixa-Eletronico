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