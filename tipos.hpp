#pragma once
#include <string>
#include <vector>
#include <map>

using Row = std::map<std::string, std::string>;
using Dataset = std::vector<Row>;

struct ResultadoCategorizacao {
    std::map<std::string, std::map<int, std::string>> dicionarios;
    std::map<std::string, std::map<std::string, int>> mapas;
    Dataset linhas_cod;
};

struct EstatisticaColuna {
    size_t n;
    double media;
    double mediana;
    double variancia;
    double desvio_padrao;
    double iqr;
    double q1;
    double q3;
    double minimo;
    double maximo;
};

extern const std::vector<std::string> COLUNAS_CATEGORICAS;
extern const std::vector<std::string> COLUNAS_NUMERICAS;