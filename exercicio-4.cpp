//Editor de Formas Vetoriais - Relacionamento com polimorfismo simples

#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Forma
  {
  public:
    virtual ~Forma() {}

    virtual void desenhar() const = 0;
    virtual void mover(int dx, int dy) = 0;
    virtual float area() const = 0;
    virtual float perimetro() const = 0;

    virtual Forma* clonar() const = 0; //clonagem polimorfica
  };

class Circulo : public Forma
  {
  int x, y;
  float raio;

  public:
    Circulo(int cx, int cy, float r) : x(cx), y(cy), raio(r)
      {
      if (raio <= 0) cout << "Raio invalido!\n";
      }

    ~Circulo()
      {
      cout << "Circulo destruido\n";
      }

    void desenhar() const override
      {
      cout << "Desenhando Circulo no (" << x << "," << y << ") com raio " << raio << "\n";
      }

    void mover(int dx, int dy) override
      {
      x += dx;
      y += dy;
      }

    float area() const override
      {
      return 3.14f * raio * raio;
      }

    float perimetro() const override
      {
      return 2 * 3.14f * raio;
      }

    Forma* clonar() const override
      {
      return new Circulo(*this);
      }
  };


class Retangulo : public Forma
  {
  int x, y;
  float largura, altura;

  public:
    Retangulo(int cx, int cy, float l, float a) : x(cx), y(cy), largura(l), altura(a)
      {
      if (l <= 0 || a <= 0) cout << "Dimensoes invalidas!\n";
      }

    ~Retangulo()
      {
      cout << "Retangulo destruido\n";
      }

    void desenhar() const override
      {
      cout << "Desenhando Retangulo no (" << x << "," << y << ") "
           << "L=" << largura << " A=" << altura << "\n";
      }

    void mover(int dx, int dy) override
      {
      x += dx;
      y += dy;
      }

    float area() const override
      {
      return largura * altura;
      }

    float perimetro() const override
      {
      return 2 * (largura + altura);
      }

    Forma* clonar() const override
      {
      return new Retangulo(*this);
      }
  };


class Poligono : public Forma
  {
  vector<pair<int,int>> vertices;

  public:
    Poligono(const vector<pair<int,int>>& v) : vertices(v)
      {
      if (vertices.size() < 3) cout << "Poligono deve ter pelo menos 3 vertices!\n";
      }

    ~Poligono()
      {
      cout << "Poligono destruido\n";
      }

    void desenhar() const override
      {
      cout << "Desenhando Poligono com " << vertices.size() << " vertices\n";
      }

    void mover(int dx, int dy) override
      {
      for (auto& p : vertices)
        {
        p.first += dx;
        p.second += dy;
        }
      }

    float area() const override
      {
      return 0; //simplificado
      }

    float perimetro() const override
      {
      return 0; //simplificado
      }

    Forma* clonar() const override
      {
      return new Poligono(*this);
      }
  };


class Ferramenta
  {
  public:
    virtual ~Ferramenta() {}
    virtual void aplicar(Forma& f) = 0;
  };


class FerramentaRedimensionar : public Ferramenta
  {
  float fator;

  public:
    FerramentaRedimensionar(float f) : fator(f)
      {
      if (f <= 0) cout << "Fator invalido!\n";
      }

    void aplicar(Forma& ) override
      {
      cout << "Redimensionando forma (operacao generica)\n";
      }
  };


class FerramentaRotacionar : public Ferramenta
  {
  int graus;

  public:
    FerramentaRotacionar(int g) : graus(g) {}

    void aplicar(Forma& ) override
      {
      cout << "Rotacionando forma em " << graus << " graus\n";
      }
  };


class Renderer
  {
  vector<Forma*> formas;

  public:
    void adicionar(Forma* f)
      {
      formas.push_back(f);
      }

    void renderizar() const
      {
      cout << "Renderizando todas as formas:\n";
      for (const auto& f : formas) f->desenhar();
      }
  };


int main()
  {
  Circulo c1(15, 30, 8);
  Retangulo r1(5, -5, 25, 12);
  Poligono p1({{2,2},{12,2},{12,14},{5,18}});

  Renderer renderer;
  renderer.adicionar(&c1);
  renderer.adicionar(&r1);
  renderer.adicionar(&p1);

  renderer.renderizar();

  FerramentaRotacionar rot(45);
  FerramentaRedimensionar red(2);

  rot.aplicar(c1);
  red.aplicar(r1);

  return 0;
  }
