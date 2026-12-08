/**
 * Declaração da classe Terreno.
 */

#pragma once

#include <string>
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"

/**
 * Representa um terreno através de um mapa de altitudes (matriz quadrada
 * de tamanho 2^N + 1). As altitudes são armazenadas em um único array
 * alocado dinamicamente, indexado por linha * colunas + coluna.
 */
class Terreno {
private:
  int linhas;          // número de linhas (e colunas, matriz quadrada)
  float* altitudes;    // array alocado dinamicamente com linhas * linhas valores

  /**
   * Retorna um deslocamento aleatório no intervalo [-deslocamento, +deslocamento].
   * @param deslocamento: valor máximo do deslocamento (módulo).
   * @return valor aleatório entre -deslocamento e +deslocamento.
   */
  float deslocamentoAleatorio(float deslocamento);

public:
  /**
   * Construtor: cria um terreno de tamanho 2^N + 1 e inicializa todas as
   * altitudes com o valor default (0).
   * @param N: expoente usado para calcular o tamanho da matriz (2^N + 1).
   */
  Terreno(int N = 0);

  /**
   * Destrutor: libera a memória alocada para as altitudes.
   */
  ~Terreno();

  /**
   * Gera aleatoriamente um mapa de altitudes seguindo o algoritmo
   * Diamond-Square. Recalcula as dimensões conforme N e (re)aloca a matriz.
   * @param N: expoente usado para calcular o tamanho (2^N + 1).
   * @param rugosidade: fator que reduz o deslocamento a cada iteração.
   */
  void gerarAltitudes(int N, float rugosidade);

  /**
   * Consulta a altitude na coordenada (lin, col).
   * @param lin: linha do ponto.
   * @param col: coluna do ponto.
   * @return altitude na coordenada informada.
   */
  float obterAltura(int lin, int col) const;

  /**
   * Retorna a quantidade de linhas da matriz.
   * @return quantidade de linhas.
   */
  int obterLinhas() const;

  /**
   * Retorna a quantidade de colunas da matriz.
   * @return quantidade de colunas.
   */
  int obterColunas() const;

  /**
   * Retorna a largura do terreno (número de colunas).
   * @return largura do terreno.
   */
  int obterLargura() const;

  /**
   * Retorna a profundidade do terreno (número de linhas).
   * @return profundidade do terreno.
   */
  int obterProfundidade() const;

  /**
   * Cria uma imagem a partir das altitudes e da paleta de cores.
   * Cada altitude é associada a uma faixa da paleta e pixels inferiores
   * à altitude superior-esquerda recebem sombreamento de 50%.
   * @param paleta: conjunto de cores usado para representar as altitudes.
   * @return imagem criada com as dimensões do terreno.
   */
  Imagem gerarImagem(const Paleta& paleta) const;

  /**
   * Método alternativo com nome mais direto para criar a imagem do terreno.
   * @param paleta: conjunto de cores usado para representar as altitudes.
   * @return imagem criada com as dimensões do terreno.
   */
  Imagem criarImagem(const Paleta& paleta) const;

  /**
   * Salva a matriz de altitudes em um arquivo, incluindo suas dimensões,
   * para que seja possível relê-la posteriormente.
   * @param nomeArquivo: nome do arquivo a ser salvo.
   * @return true se salvo com sucesso, false caso contrário.
   */
  bool salvar(const std::string& nomeArquivo) const;

  /**
   * Lê a matriz de altitudes de um arquivo. Se já houver uma matriz alocada,
   * desaloca-a e aloca uma nova com as dimensões informadas no arquivo.
   * @param nomeArquivo: nome do arquivo a ser lido.
   * @return true se lido com sucesso, false caso contrário.
   */
  bool ler(const std::string& nomeArquivo);

  // Métodos expostos publicamente para facilitar testes passo a passo
  // das etapas Diamond e Square (conforme sugerido no enunciado).
  void etapaDiamond(int passo, float deslocamento);
  void etapaSquare(int passo, float deslocamento);
};