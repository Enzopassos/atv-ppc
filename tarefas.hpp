#include "Tipos.hpp"
#include <map>

void tarefa_categorizacao(const Dataset& dados, ResultadoCategorizacao& res);

void tarefa_estatistica(const Dataset& dados, std::map<std::string, EstatisticaColuna>& res);