#include "CSVParser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

std::pair<std::vector<std::string>, Dataset> ler_arquivo(const std::string& caminho) {
    std::ifstream f(caminho);
    std::vector<std::string> cabecalho;
    Dataset dados;

    if (!f.is_open()) {
        std::cerr << "Erro ao abrir o arquivo: " << caminho << std::endl;
        return {cabecalho, dados};
    }

    std::string linha;
    if (std::getline(f, linha)) {
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        std::stringstream ss(linha);
        std::string col;
        while (std::getline(ss, col, ',')) {
            cabecalho.push_back(col);
        }
    }

    while (std::getline(f, linha)) {
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        if (linha.empty()) continue;

        std::vector<std::string> campos;
        std::string atual = "";
        bool dentro_aspas = false;

        for (char caracter : linha) {
            if (caracter == '"') {
                dentro_aspas = !dentro_aspas;
            } else if (caracter == ',' && !dentro_aspas) {
                campos.push_back(atual);
                atual = "";
            } else {
                atual += caracter;
            }
        }
        campos.push_back(atual);

        while (campos.size() < cabecalho.size()) {
            campos.push_back("");
        }

        Row row;
        for (size_t i = 0; i < cabecalho.size(); ++i) {
            row[cabecalho[i]] = campos[i];
        }
        dados.push_back(row);
    }
    return {cabecalho, dados};
}

std::string serializar_json(const ResultadoCategorizacao& res_cat, const std::map<std::string, EstatisticaColuna>& res_stat, int nivel) {
    std::string ind = std::string(nivel * 2, ' ');
    std::string ind2 = std::string((nivel + 1) * 2, ' ');
    std::string ind3 = std::string((nivel + 2) * 2, ' ');
    
    std::stringstream json;
    json << "{\n";
    
    json << ind2 << "\"dicionarios\": {\n";
    size_t i_col = 0;
    for (const auto& par_col : res_cat.dicionarios) {
        json << ind3 << "\"" << par_col.first << "\": {\n";
        size_t i_val = 0;
        for (const auto& par_val : par_col.second) {
            json << ind3 << "  \"" << par_val.first << "\": \"" << par_val.second << "\"";
            if (++i_val < par_col.second.size()) json << ",";
            json << "\n";
        }
        json << ind3 << "}";
        if (++i_col < res_cat.dicionarios.size()) json << ",";
        json << "\n";
    }
    json << ind2 << "},\n";

    json << ind2 << "\"estatisticas\": {\n";
    size_t i_est = 0;
    for (const auto& par_est : res_stat) {
        const auto& s = par_est.second;
        json << ind3 << "\"" << par_est.first << "\": {\n"
             << ind3 << "  \"n\": " << s.n << ",\n"
             << ind3 << "  \"media\": " << s.media << ",\n"
             << ind3 << "  \"mediana\": " << s.mediana << ",\n"
             << ind3 << "  \"variancia\": " << s.variancia << ",\n"
             << ind3 << "  \"desvio_padrao\": " << s.desvio_padrao << ",\n"
             << ind3 << "  \"iqr\": " << s.iqr << ",\n"
             << ind3 << "  \"q1\": " << s.q1 << ",\n"
             << ind3 << "  \"q3\": " << s.q3 << ",\n"
             << ind3 << "  \"minimo\": " << s.minimo << ",\n"
             << ind3 << "  \"maximo\": " << s.maximo << "\n"
             << ind3 << "}";
        if (++i_est < res_stat.size()) json << ",";
        json << "\n";
    }
    json << ind2 << "}\n" << ind << "}";
    return json.str();
}

void salvar_csv_final(const std::vector<std::string>& cabecalho, const Dataset& linhas, const std::string& caminho) {
    std::ofstream f(caminho);
    for (size_t i = 0; i < cabecalho.size(); ++i) {
        f << cabecalho[i] << (i == cabecalho.size() - 1 ? "" : ",");
    }
    f << "\n";

    for (const auto& row : linhas) {
        for (size_t i = 0; i < cabecalho.size(); ++i) {
            auto it = row.find(cabecalho[i]);
            std::string v = (it != row.end()) ? it->second : "";
            
            if (v.find(',') != std::string::npos || v.find('"') != std::string::npos) {
                size_t pos = 0;
                while ((pos = v.find('"', pos)) != std::string::npos) {
                    v.replace(pos, 1, "\"\"");
                    pos += 2;
                }
                v = "\"" + v + "\"";
            }
            f << v << (i == cabecalho.size() - 1 ? "" : ",");
        }
        f << "\n";
    }
}

void salvar_csv_estatisticas(const std::map<std::string, EstatisticaColuna>& res_stat, const std::string& caminho) {
    std::ofstream f(caminho);
    f << "Coluna,n,media,mediana,variancia,desvio_padrao,iqr,q1,q3,minimo,maximo\n";
    for (const auto& par : res_stat) {
        const auto& s = par.second;
        f << par.first << ","
          << s.n << ","
          << s.media << ","
          << s.mediana << ","
          << s.variancia << ","
          << s.desvio_padrao << ","
          << s.iqr << ","
          << s.q1 << ","
          << s.q3 << ","
          << s.minimo << ","
          << s.maximo << "\n";
    }
}

void salvar_csv_dicionarios(const ResultadoCategorizacao& res_cat, const std::string& caminho) {
    std::ofstream f(caminho);
    f << "Coluna,ID,ValorOriginal\n";
    for (const auto& par_col : res_cat.dicionarios) {
        std::string col_nome = par_col.first;
        for (const auto& par_val : par_col.second) {
            int id = par_val.first;
            std::string original = par_val.second;
            
            if (original.find(',') != std::string::npos || original.find('"') != std::string::npos) {
                size_t pos = 0;
                while ((pos = original.find('"', pos)) != std::string::npos) {
                    original.replace(pos, 1, "\"\"");
                    pos += 2;
                }
                original = "\"" + original + "\"";
            }
            f << col_nome << "," << id << "," << original << "\n";
        }
    }
}

void exibir_resultados(const ResultadoCategorizacao& res_cat, const std::map<std::string, EstatisticaColuna>& res_stat) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  TAREFA 1 - DICIONARIOS DE CATEGORIAS\n";
    std::cout << std::string(60, '=') << "\n";
    for (const auto& par : res_cat.dicionarios) {
        std::cout << "\n  [" << par.first << "]  (" << par.second.size() << " valores unicos)\n";
        size_t print_count = 0;
        for (const auto& par_val : par.second) {
            if (print_count++ >= 5) break;
            std::cout << "    " << std::setw(3) << par_val.first << " -> " << par_val.second << "\n";
        }
        if (par.second.size() > 5) {
            std::cout << "    ... (+" << (par.second.size() - 5) << " mais)\n";
        }
    }

    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  TAREFA 2 - ESTATISTICAS DESCRITIVAS\n";
    std::cout << std::string(60, '=') << "\n";
    for (const auto& par : res_stat) {
        std::cout << "\n  [" << par.first << "]\n";
        const auto& s = par.second;
        std::cout << "    n              : " << s.n << "\n"
                  << "    media          : " << s.media << "\n"
                  << "    mediana        : " << s.mediana << "\n"
                  << "    variancia      : " << s.variancia << "\n"
                  << "    desvio_padrao  : " << s.desvio_padrao << "\n"
                  << "    iqr            : " << s.iqr << "\n"
                  << "    q1             : " << s.q1 << "\n"
                  << "    q3             : " << s.q3 << "\n"
                  << "    minimo         : " << s.minimo << "\n"
                  << "    maximo         : " << s.maximo << "\n";
    }
}