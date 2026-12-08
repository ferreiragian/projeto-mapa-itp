#include "imagem.h"
#include <fstream>
#include <string>

/**
 * Construtor padrão da imagem.
 * Inicializa uma imagem vazia, com largura e altura iguais a zero
 * e sem memória alocada para os pixels.
 */
Imagem::Imagem() {
  this->largura = 0;
  this->altura = 0;
  this->pixels = nullptr;
}

/**
 * Construtor com dimensões.
 * Recebe largura e altura, calcula a quantidade total de pixels,
 * aloca o vetor dinamicamente e inicializa todos os pixels como preto.
 */
Imagem::Imagem(int largura, int altura) {
  this->largura = largura;
  this->altura = altura;
  int total = largura * altura;
  this->pixels = new Pixel[total];
  for (int i = 0; i < total; i++) {
    this->pixels[i] = Pixel {0, 0, 0};
  }
}

/**
 * Destrutor da imagem.
 * Libera da memória o vetor usado para armazenar todos os pixels.
 */
Imagem::~Imagem() {
  if (this->pixels != nullptr) { 
    delete[] this->pixels;
  }
}

/** Retorna a largura da imagem, ou seja, seu número de colunas. */
int Imagem::obterLargura() const {
  return this->largura;
}

/** Retorna a altura da imagem, ou seja, seu número de linhas. */
int Imagem::obterAltura() const {
  return this->altura;
}

/**
 * Obtém o pixel localizado na posição (x, y).
 * Converte a coordenada bidimensional em um índice do vetor utilizando
 * a expressão y * largura + x.
 */
Pixel Imagem::obterPixel(int x, int y) const {
  return this->pixels[y * this->largura + x];
}

/**
 * Define a cor de um pixel localizado na posição (x, y).
 * O método converte as coordenadas bidimensionais em um índice do vetor
 * e substitui o pixel antigo pela cor informada.
 */
void Imagem::definePixel(int x, int y, const Pixel& cor) {
  this->pixels[y * this->largura + x] = cor;
}

/**
 * Lê uma imagem no formato PPM P3.
 * Abre o arquivo, verifica o identificador P3, obtém largura, altura e
 * valor máximo. Se as dimensões forem diferentes, realoca o vetor de pixels.
 * Em seguida, lê os componentes vermelho, verde e azul de cada pixel.
 */
bool Imagem::lerPPM(const std::string& nomeArquivo) {
  std::ifstream arquivo(nomeArquivo);
  if (!arquivo.is_open()) {
    return false;
  }

  std::string identificador;
  arquivo >> identificador;
  if (identificador != "P3") {
    arquivo.close();
    return false;
  }

  int largura, altura, maxValor;
  arquivo >> largura >> altura >> maxValor;

  if (largura != this->largura || altura != this->altura) {
    delete[] this->pixels;
    this->largura = largura;
    this->altura = altura;
    int total = largura * altura;
    this->pixels = new Pixel[total];
  }

  int total = largura * altura * 3;
  for (int i = 0; i < total; i++) {
    int valor;
    arquivo >> valor;
    int indice = i / 3;
    int componente = i % 3;
    if (componente == 0) {
      this->pixels[indice].r = valor;
    } 
    else if (componente == 1) {
      this->pixels[indice].g = valor;
    } 
    else {
      this->pixels[indice].b = valor;
    }
  }

  arquivo.close();
  return true;
}

/**
 * Salva a imagem no formato PPM P3.
 * Abre o arquivo, escreve o cabeçalho P3, as dimensões e o valor máximo 255.
 * Depois percorre a matriz de pixels e grava os componentes R, G e B de cada um.
 */
bool Imagem::salvarPPM(const std::string& nomeArquivo) const {
  std::ofstream arquivo(nomeArquivo);
  if (!arquivo.is_open()) {
    return false;
  }

  arquivo << "P3\n";
  arquivo << this->largura << " " << this->altura << "\n";
  arquivo << "255\n";

  for (int y = 0; y < this->altura; y++) {
    for (int x = 0; x < this->largura; x++) {
      Pixel p = this->pixels[y * this->largura + x];
      arquivo << p.r << " " << p.g << " " << p.b << " ";
    }
    arquivo << "\n";
  }

  arquivo.close();
  return true;
}
