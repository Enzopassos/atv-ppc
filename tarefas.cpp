#include "Tarefas.hpp"
#include "Matematica.hpp"
#include <set>
#include <algorithm>

const std::vector<std::string> COLUNAS_CATEGORICAS = {
    "cdtup", "berco", "portoatracacao", "mes", "tipooperacao",
    "tiponavegacaoatracacao", "terminal", "nacionalidadearmador",
    "origem", "destino", "cdmercadoria", "naturezacarga", "sentido"
};

const std::vector<std::string> COLUNAS_NUMERICAS = {
    "tesperaatracacao", "tesperacainicioop", "toperacao",
    "tesperadesatracacao", "tatracado", "testadia",
    "qtcarga", "pesocargabruta", "pesocarga_cntr"
};

void tarefa_categorizacao(const Dataset& dados, ResultadoCategorizacao& res) {
    for (const auto& col : COLUNAS_CATEGORICAS) {
        std::set<std::string> vistos;
        for (const auto& row : dados) {
            auto it = row.find(col);
            std::string v = (it != row.end()) ? it->second : "";
            vistos.insert(v);
        }

        std::vector<std::string> vistos_ordenados(vistos.begin(), vistos.end());
        std::sort(vistos_ordenados.begin(), vistos_ordenados.end());

        std::map<int, std::string> dic;
        std::map<std::string, int> inv;
        for (size_t i = 0; i < vistos_ordenados.size(); ++i) {
            int cod = i + 1;
            dic[cod] = vistos_ordenados[i];
            inv[vistos_ordenados[i]] = cod;
        }
        res.dicionarios[col] = dic;
        res.mapas[col] = inv;
    }

    for (const auto& row : dados) {
        Row nova;
        for (const auto& par : row) {
            std::string k = par.first;
            std::string v = par.second;
            if (res.mapas.find(k) != res.mapas.end()) {
                auto& mapa_col = res.mapas[k];
                if (mapa_col.find(v) != mapa_col.end()) {
                    nova[k] = std::to_string(mapa_col[v]);
                } else {
                    nova[k] = v;
                }
            } else {
                nova[k] = v;
            }
        }
        res.linhas_cod.push_back(nova);
    }
}

void tarefa_estatistica(const Dataset& dados, std::map<std::string, EstatisticaColuna>& res) {
    for (const auto& col : COLUNAS_NUMERICAS) {
        std::vector<double> valores;
        for (const auto& row : dados) {
            auto it = row.find(col);
            std::string v_str = (it != row.end()) ? it->second : "";
            double v_float;
            if (to_float(v_str, v_float)) {
                valores.push_back(v_float);
            }
        }

        if (!valores.empty()) {
            double iq, q1, q3;
            calcula_iqr(valores, iq, q1, q3);

            double val_min = *std::min_element(valores.begin(), valores.end());
            double val_max = *std::max_element(valores.begin(), valores.end());

            EstatisticaColuna est;
            est.n = valores.size();
            est.media = arredondar(calcula_media(valores));
            est.mediana = arredondar(calcula_mediana(valores));
            est.variancia = arredondar(calcula_variancia(valores));
            est.desvio_padrao = arredondar(calcula_desvio(valores));
            est.iqr = arredondar(iq);
            est.q1 = arredondar(q1);
            est.q3 = arredondar(q3);
            est.minimo = arredondar(val_min);
            est.maximo = arredondar(val_max);

            res[col] = est;
        }
    }
}