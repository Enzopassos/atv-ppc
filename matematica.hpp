#pragma once
#include <vector>
#include <string>

double arredondar(double v, int casas = 4);
bool to_float(const std::string& str, double& valor);
double calcula_media(const std::vector<double>& valores);
double calcula_mediana(std::vector<double> valores);
double calcula_variancia(const std::vector<double>& valores);
double calcula_desvio(const std::vector<double>& valores);
void calcula_iqr(std::vector<double> valores, double& iqr, double& q1, double& q3);