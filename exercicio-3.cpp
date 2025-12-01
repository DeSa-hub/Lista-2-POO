//Frota de Veículos Autônomos (composição e polimorfismo no estilo da Biblioteca)

#include <string>
#include <iostream>
#include <vector>
#include <memory>

using namespace std;

class VeiculoAutonomo
  {
  int id;
  string posicao;
  double bateria;
  string rota;

  public:
    VeiculoAutonomo(int i, const string& p, double b) : id(i), posicao(p), bateria(b)
      {
      cout << "Veiculo(" << id << ") criado\n";
      }
    virtual ~VeiculoAutonomo()
      {
      cout << "Veiculo(" << id << ") destruido\n";
      }

    int getId() const { return id; }
    const string& getPosicao() const { return posicao; }
    double getBateria() const { return bateria; }
    void setBateria(double b) { bateria = (b < 0 ? 0 : (b > 100 ? 100 : b)); }
    void setPosicao(const string& p) { posicao = p; }

    virtual void planejarRota(const string& destino)
      {
      rota = posicao + " -> " + destino;
      cout << "Veiculo(" << id << ") rota planejada: " << rota << "\n";
      }
    virtual void mover()
      {
      if (rota.empty()) { cout << "Veiculo(" << id << ") sem rota\n"; return; }
      if (detectarObstaculos()) { cout << "Veiculo(" << id << ") obstrucao detectada\n"; return; }
      double distanciaEstim = 10.0;
      double gasto = consumoPorKm() * distanciaEstim;
      setBateria(bateria - gasto);
      setPosicao(rota);
      cout << "Veiculo(" << id << ") moveu para " << posicao << " (bateria " << bateria << "%)\n";
      }
    virtual string relatorioStatus() const
      {
      return "ID:" + to_string(id) + " POS:" + posicao + " BAT:" + to_string((int)bateria) + "%";
      }

    virtual double consumoPorKm() const = 0;
    virtual bool detectarObstaculos() const { return false; }
    virtual void estrategiaRecarga() = 0;
  };

class EstrategiaRecarga
  {
  public:
    virtual ~EstrategiaRecarga() {}
    virtual void recarregar(VeiculoAutonomo& v) = 0;
  };

class EstacaoRapida : public EstrategiaRecarga
  {
  public:
    void recarregar(VeiculoAutonomo& v) override { v.setBateria(100); cout << "Recarrega: EstacaoRapida\n"; }
  };

class DocaEspecial : public EstrategiaRecarga
  {
  public:
    void recarregar(VeiculoAutonomo& v) override { v.setBateria(v.getBateria() + 60); cout << "Recarrega: DocaEspecial\n"; }
  };

class CarroAutonomo : public VeiculoAutonomo
  {
  int passageiros;
  unique_ptr<EstrategiaRecarga> rec;

  public:
    CarroAutonomo(int i, const string& p, double b, int pass, unique_ptr<EstrategiaRecarga> r)
      : VeiculoAutonomo(i,p,b), passageiros(pass), rec(move(r))
      {
      cout << "Carro(" << getId() << ") criado\n";
      }
    ~CarroAutonomo() override
      {
      cout << "Carro(" << getId() << ") destruido\n";
      }

    double consumoPorKm() const override { return 0.8; }
    bool detectarObstaculos() const override { return false; }

    void mover() override
      {
      if (getBateria() < 20) rec->recarregar(*this);
      VeiculoAutonomo::mover();
      }
    void estrategiaRecarga() override { rec->recarregar(*this); }

    string relatorioStatus() const override
      {
      return "Carro " + VeiculoAutonomo::relatorioStatus();
      }
  };

class CaminhaoAutonomo : public VeiculoAutonomo
  {
  double capacidadeCarga;
  int eixos;
  unique_ptr<EstrategiaRecarga> rec;

  public:
    CaminhaoAutonomo(int i, const string& p, double b, double carga, int ex, unique_ptr<EstrategiaRecarga> r)
      : VeiculoAutonomo(i,p,b), capacidadeCarga(carga), eixos(ex), rec(move(r))
      {
      cout << "Caminhao(" << getId() << ") criado\n";
      }
    ~CaminhaoAutonomo() override
      {
      cout << "Caminhao(" << getId() << ") destruido\n";
      }

    double consumoPorKm() const override { return 2.0; }

    void planejarRota(const string& destino) override
      {
      string d = destino;
      if (destino.find("restricao_peso") != string::npos) d += "_alternativa";
      VeiculoAutonomo::planejarRota(d);
      }

    bool detectarObstaculos() const override { return false; }

    void mover() override
      {
      if (getBateria() < 25) rec->recarregar(*this);
      VeiculoAutonomo::mover();
      }
    void estrategiaRecarga() override { rec->recarregar(*this); }

    string relatorioStatus() const override
      {
      return "Caminhao " + VeiculoAutonomo::relatorioStatus();
      }
  };

class OnibusAutonomo : public VeiculoAutonomo
  {
  int lotacao;
  bool acessibilidade;
  vector<string> paradas;
  unique_ptr<EstrategiaRecarga> rec;

  public:
    OnibusAutonomo(int i, const string& p, double b, int l, bool a, const vector<string>& pts, unique_ptr<EstrategiaRecarga> r)
      : VeiculoAutonomo(i,p,b), lotacao(l), acessibilidade(a), paradas(pts), rec(move(r))
      {
      cout << "Onibus(" << getId() << ") criado\n";
      }
    ~OnibusAutonomo() override
      {
      cout << "Onibus(" << getId() << ") destruido\n";
      }

    double consumoPorKm() const override { return 1.5; }

    void planejarRota(const string& destino) override
      {
      string d = destino;
      for (const auto& p : paradas) if (d.find(p) == string::npos) d += " +" + p;
      VeiculoAutonomo::planejarRota(d);
      }

    bool detectarObstaculos() const override { return false; }

    void mover() override
      {
      if (getBateria() < 30) rec->recarregar(*this);
      VeiculoAutonomo::mover();
      }
    void estrategiaRecarga() override { rec->recarregar(*this); }

    string relatorioStatus() const override
      {
      return "Onibus " + VeiculoAutonomo::relatorioStatus();
      }
  };

class Despachante
  {
  vector<unique_ptr<VeiculoAutonomo>> frota;

  public:
    void adicionar(unique_ptr<VeiculoAutonomo> v) { frota.push_back(move(v)); }

    void atribuirRotas(const vector<string>& rotas)
      {
      for (size_t i = 0; i < frota.size(); ++i)
        {
        if (i < rotas.size()) frota[i]->planejarRota(rotas[i]);
        else frota[i]->planejarRota("central");
        }
      }

    void moverTodos()
      {
      for (auto& v : frota) v->mover();
      }

    void relatorios() const
      {
      cout << "=== Relatorios ===\n";
      for (const auto& v : frota) cout << v->relatorioStatus() << "\n";
      }
  };

int main()
  {
  Despachante d;

  d.adicionar(make_unique<CarroAutonomo>(1, "BaseA", 70.0, 4, make_unique<EstacaoRapida>()));
  d.adicionar(make_unique<CaminhaoAutonomo>(2, "BaseB", 55.0, 15000.0, 4, make_unique<DocaEspecial>()));
  d.adicionar(make_unique<OnibusAutonomo>(3, "BaseC", 45.0, 50, true, vector<string>{"P1","P2"}, make_unique<EstacaoRapida>()));

  vector<string> rotas = { "TerminalX", "rota_com_restricao_peso", "TerminalY" };
  d.atribuirRotas(rotas);

  d.relatorios();
  d.moverTodos();
  d.relatorios();

  return 0;
  }
