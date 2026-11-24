/**
 * Declaração da classe Imagem.
 */

#pragma once

#include <string>
#include "../paleta/paleta.h"
using Pixel = Cor; // Pixel agora é outro nome para Cor, representando a cor de um pixel da imagem.

/**
 * Representa uma imagem digital como uma grade de pixels, onde cada pixel armazena uma cor (tipo Pixel/Cor).
 * Os pixels são armazenados internamente em um único array alocado dinamicamente, de tamanho largura * altura.
 * O acesso ao pixel na coordenada (x, y), com x = coluna e y = linha, usa o índice y * largura + x.
 */
class Imagem {
private:
  int largura;   // número de colunas
  int altura;    // número de linhas
  Pixel* pixels; // array alocado dinamicamente com largura * altura pixels

public:
  /**
   * Construtor padrão: cria uma imagem vazia (sem pixels alocados).
   */
  Imagem();

  /**
   * Construtor: cria uma imagem com as dimensões dadas e aloca dinamicamente sua matriz
   * de pixels, inicializando todos com valor 0 (preto).
   * @param largura: número de colunas da imagem.
   * @param altura: número de linhas da imagem.
   */
  Imagem(int largura, int altura);

  /**
   * Destrutor: libera a memória alocada para os pixels.
   */
  ~Imagem();

  /**
   * Retorna a largura da imagem (número de colunas).
   * @return largura da imagem.
   */
  int obterLargura() const;

  /**
   * Retorna a altura da imagem (número de linhas).
   * @return altura da imagem.
   */
  int obterAltura() const;

  /**
   * Consulta o pixel na coordenada (x, y), onde x é a coluna e y é a linha.
   * @param x: coluna do pixel.
   * @param y: linha do pixel.
   * @return cor do pixel na coordenada informada.
   */
  Pixel obterPixel(int x, int y) const;

  /**
   * Define a cor do pixel na coordenada (x, y), onde x é a coluna e y é a linha.
   * @param x: coluna do pixel.
   * @param y: linha do pixel.
   * @param cor: cor a ser atribuída ao pixel.
   */
  void definePixel(int x, int y, const Pixel& cor);

  /**
   * Lê uma imagem no formato PPM (P3), dado o nome do arquivo.
   * Se as dimensões da imagem no arquivo forem diferentes da imagem atual, os dados
   * são redimensionados.
   * @param nomeArquivo: nome do arquivo PPM a ser lido.
   * @return true se o arquivo foi aberto e lido com sucesso, false caso contrário.
   */
  bool lerPPM(const std::string& nomeArquivo);

  /**
   * Salva a imagem no formato PPM (P3), dado o nome do arquivo.
   * @param nomeArquivo: nome do arquivo PPM a ser criado.
   * @return true se o arquivo foi aberto e escrito com sucesso, false caso contrário.
   */
  bool salvarPPM(const std::string& nomeArquivo) const;
};
