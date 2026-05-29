#include "Matematica.hpp"
#include <cmath>
#include <algorithm>

double arredondar(double v, int casas) {
    double fator = std::pow(10.0, casas);
    return std::round(v * fator) / fator;
}

bool to_float(const std::string& str, double& valor) {
    if (str.empty()) return false;
    try {
        size_t idx;
        valor = std::stod(str, &idx);
        return idx == str.size();
    } catch (...) {
        return false;
    }
}

double calcula_media(const std::vector<double>& valores) {
    double soma = 0.0;
    for (double v : valores) soma += v;
    return soma / valores.size();
}

double calcula_mediana(std::vector<double> valores) {
    std::sort(valores.begin(), valores.end());
    size_t n = valores.size();
    size_t m = n / 2;
    if (n % 2 != 0) {
        return valores[m];
    } else {
        return (valores[m - 1] + valores[m]) / 2.0;
    }
}

double calcula_variancia(const std::vector<double>& valores) {
    double m = calcula_media(valores);
    double soma = 0.0;
    for (double x : valores) {
        soma += (x - m) * (x - m);
    }
    return soma / valores.size();
}

double calcula_desvio(const std::vector<double>& valores) {
    double v = calcula_variancia(valores);
    if (v <= 0.0) return 0.0;
    double x = v;
    for (int i = 0; i < 50; ++i) {
        x = (x + v / x) / 2.0;
    }
    return x;
}

void calcula_iqr(std::vector<double> valores, double& iqr, double& q1, double& q3) {
    std::sort(valores.begin(), valores.end());
    size_t n = valores.size();
    
    std::vector<double> metade_inferior(valores.begin(), valores.begin() + n / 2);
    std::vector<double> metade_superior(valores.begin() + (n + 1) / 2, valores.end());

    q1 = calcula_mediana(metade_inferior);
    q3 = calcula_mediana(metade_superior);
    iqr = q3 - q1;
}