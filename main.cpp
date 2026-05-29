#include "Tipos.hpp"
#include "CSVParser.hpp"
#include "Tarefas.hpp"
#include <iostream>
#include <thread>
#include <fstream>

#ifdef _WIN32
#include <direct.h>
#define CREATE_DIR(dir) _mkdir(dir)
#else
#include <sys/stat.h>
#define CREATE_DIR(dir) mkdir(dir, 0777)
#endif

int main() {
    std::string caminho_dataset = "dataset_00_1000_sem_virg.csv";

    auto par_dados = ler_arquivo(caminho_dataset);
    auto cabecalho = par_dados.first;
    auto dados = par_dados.second;

    if (dados.empty()) {
        std::cerr << "Falha ao carregar o dataset." << std::endl;
        return 1;
    }

    CREATE_DIR("resultados");

    ResultadoCategorizacao res_cat;
    std::map<std::string, EstatisticaColuna> res_stat;

    std::cout << "Iniciando processamento concorrente com threads nativas...\n";

    std::thread t1(tarefa_categorizacao, std::cref(dados), std::ref(res_cat));
    std::thread t2(tarefa_estatistica, std::cref(dados), std::ref(res_stat));

    t1.join();
    t2.join();

    exibir_resultados(res_cat, res_stat);


    // JSON
    std::string json_str = serializar_json(res_cat, res_stat);
    std::ofstream f_json("resultados/resultado.json");
    f_json << json_str;
    f_json.close();

    // CSV com estatísticas numéricas
    salvar_csv_estatisticas(res_stat, "resultados/estatisticas_numericos.csv");

    // CSV com dicionários das strings
    salvar_csv_dicionarios(res_cat, "resultados/dicionarios_strings.csv");

    // CSV final
    salvar_csv_final(cabecalho, res_cat.linhas_cod, "resultados/dataset_codificado.csv");

    std::cout << "\nProcessamento completo.\n";
    std::cout << "Arquivos gerados com sucesso na pasta 'resultados/':\n";
    std::cout << "  -> resultado.json\n";
    std::cout << "  -> estatisticas_numericos.csv\n";
    std::cout << "  -> dicionarios_strings.csv\n";
    std::cout << "  -> dataset_codificado.csv (Final consolidado)\n";

    return 0;
}