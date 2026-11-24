#include "imagem.h"
#include <fstream>
#include <string>

Imagem::Imagem() {
  this->largura = 0;
  this->altura = 0;
  this->pixels = nullptr;
}

Imagem::Imagem(int largura, int altura) {
  this->largura = largura;
  this->altura = altura;
  int total = largura * altura;
  this->pixels = new Pixel[total];
  for (int i = 0; i < total; i++) {
    this->pixels[i] = Pixel {0, 0, 0};
  }
}

Imagem::~Imagem() {
  delete[] this->pixels;
}

int Imagem::obterLargura() const {
  return this->largura;
}

int Imagem::obterAltura() const {
  return this->altura;
}

Pixel Imagem::obterPixel(int x, int y) const {
  return this->pixels[y * this->largura + x];
}

void Imagem::definePixel(int x, int y, const Pixel& cor) {
  this->pixels[y * this->largura + x] = cor;
}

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
