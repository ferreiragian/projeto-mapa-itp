#include "terreno.h"
#include <cmath>
#include <cstdlib>
#include <fstream>

/**
 * Construtor do terreno.
 * Calcula o tamanho da matriz como 2^N + 1, aloca o vetor de altitudes
 * e inicia todas as posições com altura zero.
 */
Terreno::Terreno(int N) {
  this->linhas = static_cast<int>(std::pow(2, N)) + 1;
  int total = this->linhas * this->linhas;
  this->altitudes = new float[total];
  for (int i = 0; i < total; i++) {
    this->altitudes[i] = 0.0f;
  }
}

/**
 * Destrutor do terreno.
 * Libera da memória o vetor usado para armazenar as altitudes.
 */
Terreno::~Terreno() {
  delete[] this->altitudes;
  this->altitudes = nullptr;
}

/**
 * Gera um deslocamento aleatório.
 * Retorna um valor no intervalo [-deslocamento, +deslocamento], usado
 * para adicionar variação às alturas calculadas pelo algoritmo Diamond-Square.
 */
float Terreno::deslocamentoAleatorio(float deslocamento) {
  return ((float)std::rand() / RAND_MAX) * 2.0f * deslocamento - deslocamento;
}

/**
 * Gera as altitudes de todo o terreno.
 * Recalcula o tamanho da matriz e executa repetidamente as etapas Diamond
 * e Square. O deslocamento diminui a cada nível conforme a rugosidade.
 */
void Terreno::gerarAltitudes(int N, float rugosidade) {
  this->linhas = static_cast<int>(std::pow(2, N)) + 1;
  int total = this->linhas * this->linhas;
  delete[] this->altitudes;
  this->altitudes = new float[total];
  for (int i = 0; i < total; i++) {
    this->altitudes[i] = 0.0f;
  }

  int passo = this->linhas - 1; // 2^N
  int ultimo = this->linhas - 1;
  float deslocamento = 10.0f;

  // Gera aleatoriamente as alturas dos 4 cantos do terreno.
  this->altitudes[0] = deslocamentoAleatorio(deslocamento);
  this->altitudes[ultimo] = deslocamentoAleatorio(deslocamento);
  this->altitudes[ultimo * this->linhas] = deslocamentoAleatorio(deslocamento);
  this->altitudes[ultimo * this->linhas + ultimo] = deslocamentoAleatorio(deslocamento);

  while (passo > 1) {
    this->etapaDiamond(passo, deslocamento);
    this->etapaSquare(passo, deslocamento);
    passo /= 2;
    deslocamento *= rugosidade;
  }
}

/**
 * Executa a etapa Diamond do algoritmo Diamond-Square.
 * Para cada quadrado, calcula a média dos quatro cantos e adiciona um
 * deslocamento aleatório no ponto central do quadrado.
 */
void Terreno::etapaDiamond(int passo, float deslocamento) {
  int meio = passo / 2;
  for (int y = 0; y < this->linhas - 1; y += passo) {
    for (int x = 0; x < this->linhas - 1; x += passo) {
      int cy = y + meio;
      int cx = x + meio;
      float soma = this->altitudes[y * this->linhas + x] +
                   this->altitudes[y * this->linhas + x + passo] +
                   this->altitudes[(y + passo) * this->linhas + x] +
                   this->altitudes[(y + passo) * this->linhas + x + passo];
      this->altitudes[cy * this->linhas + cx] = soma / 4.0f + deslocamentoAleatorio(deslocamento);
    }
  }
}

/**
 * Executa a etapa Square do algoritmo Diamond-Square.
 * Calcula a média dos vizinhos disponíveis para cada ponto médio e adiciona
 * um deslocamento aleatório. Pontos já definidos são ignorados.
 */
void Terreno::etapaSquare(int passo, float deslocamento) {
  int meio = passo / 2;
  for (int y = 0; y < this->linhas; y += meio) {
    for (int x = 0; x < this->linhas; x += meio) {
      // Pula pontos que já possuem valor definido:
      // cantos do quadrado (múltiplos de passo) e centros (meio, meio).
      if ((x % passo == 0 && y % passo == 0) ||
          (x % passo == meio && y % passo == meio)) {
        continue;
      }
      float soma = 0.0f;
      int count = 0;
      if (y - meio >= 0) {
        soma += this->altitudes[(y - meio) * this->linhas + x];
        count++;
      }
      if (y + meio < this->linhas) {
        soma += this->altitudes[(y + meio) * this->linhas + x];
        count++;
      }
      if (x - meio >= 0) {
        soma += this->altitudes[y * this->linhas + x - meio];
        count++;
      }
      if (x + meio < this->linhas) {
        soma += this->altitudes[y * this->linhas + x + meio];
        count++;
      }
      this->altitudes[y * this->linhas + x] = soma / count + deslocamentoAleatorio(deslocamento);
    }
  }
}

/**
 * Consulta a altura armazenada em uma linha e coluna específicas.
 * Converte a posição bidimensional (lin, col) para o índice do vetor.
 */
float Terreno::obterAltura(int lin, int col) const {
  return this->altitudes[lin * this->linhas + col];
}

/** Retorna a quantidade de linhas da matriz do terreno. */
int Terreno::obterLinhas() const {
  return this->linhas;
}

/** Retorna a quantidade de colunas da matriz do terreno. */
int Terreno::obterColunas() const {
  return this->linhas;
}

/** Retorna a largura do terreno, que corresponde ao número de colunas. */
int Terreno::obterLargura() const {
  return this->linhas;
}

/** Retorna a profundidade do terreno, que corresponde ao número de linhas. */
int Terreno::obterProfundidade() const {
  return this->linhas;
}

/**
 * Salva o terreno em um arquivo de texto.
 * Primeiro grava as dimensões da matriz e, em seguida, todas as altitudes
 * em formato de linhas e colunas. Retorna false se o arquivo não puder abrir.
 */
bool Terreno::salvar(const std::string& nomeArquivo) const {
  std::ofstream arquivo(nomeArquivo);
  if (!arquivo.is_open()) {
    return false;
  }

  arquivo << this->linhas << " " << this->linhas << "\n";
  for (int y = 0; y < this->linhas; y++) {
    for (int x = 0; x < this->linhas; x++) {
      arquivo << this->altitudes[y * this->linhas + x];
      if (x < this->linhas - 1) {
        arquivo << " ";
      }
    }
    arquivo << "\n";
  }

  arquivo.close();
  return true;
}

/**
 * Lê um terreno de um arquivo de texto.
 * Obtém as dimensões, libera o vetor antigo, aloca um novo vetor e carrega
 * todas as altitudes. Retorna false em caso de arquivo inválido ou fechado.
 */
bool Terreno::ler(const std::string& nomeArquivo) {
  std::ifstream arquivo(nomeArquivo);
  if (!arquivo.is_open()) {
    return false;
  }

  int linhas, colunas;
  arquivo >> linhas >> colunas;
  if (linhas <= 0 || colunas <= 0) {
    arquivo.close();
    return false;
  }

  // Desaloca a matriz existente e aloca uma nova com as dimensões do arquivo.
  delete[] this->altitudes;
  this->linhas = linhas;
  int total = linhas * colunas;
  this->altitudes = new float[total];
  for (int i = 0; i < total; i++) {
    arquivo >> this->altitudes[i];
  }

  arquivo.close();
  return true;
}
