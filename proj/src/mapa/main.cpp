/**
 * Arquivo com a função principal do programa, que integra Paleta, Terreno
 * e Imagem para gerar uma visualização colorida de um terreno aleatório.
 */
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

#include "../paleta/paleta.h"
#include "../terreno/terreno.h"
#include "../imagem/imagem.h"

int main() {
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  std::string nomePaleta;
  std::string nomeImagem;
  int N;

  std::cout << "Nome do arquivo da paleta: ";
  std::cin >> nomePaleta;

  Paleta paleta(nomePaleta);
  if (paleta.obterQuantidade() == 0) {
    std::cout << "Nao foi possivel carregar a paleta de cores.\n";
    return 1;
  }

  std::cout << "Valor de N para o tamanho 2^N + 1: ";
  std::cin >> N;

  if (N < 1) {
    std::cout << "O valor de N deve ser maior ou igual a 1.\n";
    return 1;
  }

  std::cout << "Nome do arquivo PPM de saida: ";
  std::cin >> nomeImagem;

  Terreno terreno(N);
  terreno.gerarAltitudes(N, 0.5f);

  Imagem imagem = terreno.gerarImagem(paleta);

  if (!imagem.salvarPPM(nomeImagem)) {
    std::cout << "Nao foi possivel salvar a imagem.\n";
    return 1;
  }

  std::cout << "Imagem gerada com sucesso: " << nomeImagem << "\n";
  return 0;
}