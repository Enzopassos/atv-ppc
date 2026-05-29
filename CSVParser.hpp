#pragma once
#include "Tipos.hpp"
#include <string>
#include <vector>

std::pair<std::vector<std::string>, Dataset> ler_arquivo(const std::string& caminho);

std::string serializar_json(const ResultadoCategorizacao& res_cat, const std::map<std::string, EstatisticaColuna>& res_stat, int nivel = 0);

void salvar_csv_final(const std::vector<std::string>& cabecalho, const Dataset& linhas, const std::string& caminho);

void salvar_csv_estatisticas(const std::map<std::string, EstatisticaColuna>& res_stat, const std::string& caminho);

void salvar_csv_dicionarios(const ResultadoCategorizacao& res_cat, const std::string& caminho);

void exibir_resultados(const ResultadoCategorizacao& res_cat, const std::map<std::string, EstatisticaColuna>& res_stat);