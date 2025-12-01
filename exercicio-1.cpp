// Sistema de Pagamentos de Funcionários
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <iomanip>

using namespace std;

class Funcionario
{
protected:
    int id;
    string nome;
    string documento;

public:
    Funcionario(int id_, const string& nome_, const string& documento_)
      : id(id_), nome(nome_), documento(documento_)
    {
        cout << "Funcionario('" << nome << "') criado\n";
    }

    virtual ~Funcionario()
    {
        cout << "Funcionario('" << nome << "') destruido\n";
    }

    virtual double calcularPagamento() const = 0;
    virtual string gerarDemonstrativo() const = 0;

    int getId() const { return id; }
    const string& getNome() const { return nome; }
    const string& getDocumento() const { return documento; }
};

class Assalariado : public Funcionario
{
    double salarioMensal;
    double percentualProdutividade;

public:
    Assalariado(int id_, const string& nome_, const string& documento_, double salarioMensal_, double percentualProdutividade_ = 0.0)
      : Funcionario(id_, nome_, documento_), salarioMensal(salarioMensal_), percentualProdutividade(percentualProdutividade_)
    {
        if (salarioMensal < 0) salarioMensal = 0;
        if (percentualProdutividade < 0) percentualProdutividade = 0;
        if (percentualProdutividade > 100) percentualProdutividade = 100;
        cout << "Assalariado('" << nome << "') criado\n";
    }

    ~Assalariado() override
    {
        cout << "Assalariado('" << nome << "') destruido\n";
    }

    double calcularPagamento() const override
    {
        double bonus = salarioMensal * (percentualProdutividade / 100.0);
        return salarioMensal + bonus;
    }

    string gerarDemonstrativo() const override
    {
        ostringstream out;
        out << fixed << setprecision(2);
        out << "Demonstrativo - Assalariado\n";
        out << "ID: " << id << " Nome: " << nome << "\n";
        out << "Salario base: R$ " << salarioMensal << "\n";
        out << "Produtividade: " << percentualProdutividade << "%\n";
        out << "Total a receber: R$ " << calcularPagamento() << "\n";
        return out.str();
    }
};

class Horista : public Funcionario
{
    double valorHora;
    double horasPorSemana;
    double percentualProdutividade;
    static constexpr double LIMITE_SEMANAL = 44.0;
    static constexpr double SEMANAS_POR_MES = 4.0;

public:
    Horista(int id_, const string& nome_, const string& documento_, double valorHora_, double horasPorSemana_, double percentualProdutividade_ = 0.0)
      : Funcionario(id_, nome_, documento_), valorHora(valorHora_), horasPorSemana(horasPorSemana_), percentualProdutividade(percentualProdutividade_)
    {
        if (valorHora < 0) valorHora = 0;
        if (horasPorSemana < 0) horasPorSemana = 0;
        if (percentualProdutividade < 0) percentualProdutividade = 0;
        if (percentualProdutividade > 100) percentualProdutividade = 100;
        cout << "Horista('" << nome << "') criado\n";
    }

    ~Horista() override
    {
        cout << "Horista('" << nome << "') destruido\n";
    }

    double calcularPagamento() const override
    {
        double horasBase = horasPorSemana;
        if (horasBase > LIMITE_SEMANAL) horasBase = LIMITE_SEMANAL;
        double horasExtraSemanais = horasPorSemana > LIMITE_SEMANAL ? horasPorSemana - LIMITE_SEMANAL : 0.0;
        double pagamentoSemanal = horasBase * valorHora + horasExtraSemanais * (valorHora * 1.5);
        double pagamentoMensal = pagamentoSemanal * SEMANAS_POR_MES;
        double bonus = pagamentoMensal * (percentualProdutividade / 100.0);
        return pagamentoMensal + bonus;
    }

    string gerarDemonstrativo() const override
    {
        ostringstream out;
        out << fixed << setprecision(2);
        out << "Demonstrativo - Horista\n";
        out << "ID: " << id << " Nome: " << nome << "\n";
        out << "Valor/hora: R$ " << valorHora << " Horas/semana: " << horasPorSemana << "\n";
        out << "Produtividade: " << percentualProdutividade << "%\n";
        out << "Total a receber (mensal, aproximado): R$ " << calcularPagamento() << "\n";
        return out.str();
    }
};

class Comissionado : public Funcionario
{
    double salarioBase;
    double percentualComissao;
    double vendasMensais;
    double tetoComissao;
    double percentualProdutividade;

public:
    Comissionado(int id_, const string& nome_, const string& documento_, double salarioBase_, double percentualComissao_, double vendasMensais_, double tetoComissao_ = 1e12, double percentualProdutividade_ = 0.0)
      : Funcionario(id_, nome_, documento_), salarioBase(salarioBase_), percentualComissao(percentualComissao_), vendasMensais(vendasMensais_), tetoComissao(tetoComissao_), percentualProdutividade(percentualProdutividade_)
    {
        if (salarioBase < 0) salarioBase = 0;
        if (percentualComissao < 0) percentualComissao = 0;
        if (percentualComissao > 100) percentualComissao = 100;
        if (vendasMensais < 0) vendasMensais = 0;
        if (tetoComissao < 0) tetoComissao = 0;
        if (percentualProdutividade < 0) percentualProdutividade = 0;
        if (percentualProdutividade > 100) percentualProdutividade = 100;
        cout << "Comissionado('" << nome << "') criado\n";
    }

    ~Comissionado() override
    {
        cout << "Comissionado('" << nome << "') destruido\n";
    }

    double calcularPagamento() const override
    {
        double comissaoBruta = vendasMensais * (percentualComissao / 100.0);
        double comissaoLiquida = comissaoBruta;
        if (comissaoLiquida > tetoComissao) comissaoLiquida = tetoComissao;
        double total = salarioBase + comissaoLiquida;
        double bonus = total * (percentualProdutividade / 100.0);
        return total + bonus;
    }

    string gerarDemonstrativo() const override
    {
        ostringstream out;
        out << fixed << setprecision(2);
        out << "Demonstrativo - Comissionado\n";
        out << "ID: " << id << " Nome: " << nome << "\n";
        out << "Salario base: R$ " << salarioBase << "\n";
        out << "Vendas mensais: R$ " << vendasMensais << "\n";
        out << "Percentual comissao: " << percentualComissao << "%\n";
        out << "Teto comissao: R$ " << tetoComissao << "\n";
        out << "Produtividade: " << percentualProdutividade << "%\n";
        out << "Total a receber: R$ " << calcularPagamento() << "\n";
        return out.str();
    }
};

void processarFolha(const vector<unique_ptr<Funcionario>>& folha)
{
    cout << "=== Processando folha de pagamento ===\n";
    for (const auto& fptr : folha)
    {
        cout << fptr->gerarDemonstrativo() << "\n";
    }
    cout << "=== Fim da folha ===\n";
}

int main()
{
    vector<unique_ptr<Funcionario>> folha;
    folha.push_back(make_unique<Assalariado>(1, "João Pereira", "CPF 987.654.321-00", 4200.00, 8.0));
    folha.push_back(make_unique<Horista>(2, "Marina Alves", "CPF 456.789.123-55", 32.00, 50.0, 3.0));
    folha.push_back(make_unique<Comissionado>(3, "Ricardo Lima", "CPF 123.987.456-77", 1500.00, 12.0, 45000.00, 3000.00, 4.0));

    processarFolha(folha);

    double totalPagar = 0.0;
    for (const auto& f : folha) totalPagar += f->calcularPagamento();

    cout << fixed << setprecision(2);
    cout << "Total geral da folha: R$ " << totalPagar << "\n";

    return 0;
}
