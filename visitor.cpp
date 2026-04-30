#include <iostream>
#include <string>
#include <vector>
#include <memory>

class RelatorioVendas;
class RelatorioEstoque;
class RelatorioFinanceiro;

class RelatorioVisitor {
public:
    virtual ~RelatorioVisitor() = default;

    virtual void visitar(const RelatorioVendas& relatorio) = 0;
    virtual void visitar(const RelatorioEstoque& relatorio) = 0;
    virtual void visitar(const RelatorioFinanceiro& relatorio) = 0;
};

class Relatorio {
public:
    virtual ~Relatorio() = default;

    virtual std::string tipoRelatorio() const = 0;
    virtual void aceitar(RelatorioVisitor& visitor) const = 0;
};

class RelatorioVendas : public Relatorio {
private:
    double totalVendas;
    int quantidadePedidos;

public:
    RelatorioVendas(double totalVendas, int quantidadePedidos)
        : totalVendas(totalVendas),
          quantidadePedidos(quantidadePedidos) {}

    std::string tipoRelatorio() const override {
        return "Relatorio de Vendas";
    }

    double getTotalVendas() const {
        return totalVendas;
    }

    int getQuantidadePedidos() const {
        return quantidadePedidos;
    }

    void aceitar(RelatorioVisitor& visitor) const override {
        visitor.visitar(*this);
    }
};

class RelatorioEstoque : public Relatorio {
private:
    int produtosDisponiveis;
    int produtosEsgotados;

public:
    RelatorioEstoque(int produtosDisponiveis, int produtosEsgotados)
        : produtosDisponiveis(produtosDisponiveis),
          produtosEsgotados(produtosEsgotados) {}

    std::string tipoRelatorio() const override {
        return "Relatorio de Estoque";
    }

    int getProdutosDisponiveis() const {
        return produtosDisponiveis;
    }

    int getProdutosEsgotados() const {
        return produtosEsgotados;
    }

    void aceitar(RelatorioVisitor& visitor) const override {
        visitor.visitar(*this);
    }
};

class RelatorioFinanceiro : public Relatorio {
private:
    double receita;
    double despesa;

public:
    RelatorioFinanceiro(double receita, double despesa)
        : receita(receita),
          despesa(despesa) {}

    std::string tipoRelatorio() const override {
        return "Relatorio Financeiro";
    }

    double getReceita() const {
        return receita;
    }

    double getDespesa() const {
        return despesa;
    }

    double getLucro() const {
        return receita - despesa;
    }

    void aceitar(RelatorioVisitor& visitor) const override {
        visitor.visitar(*this);
    }
};

class GeradorPDF : public RelatorioVisitor {
public:
    void visitar(const RelatorioVendas& relatorio) override {
        std::cout << "[PDF]\n";
        std::cout << "Tipo: " << relatorio.tipoRelatorio() << '\n';
        std::cout << "Total de vendas: " << relatorio.getTotalVendas() << '\n';
        std::cout << "Quantidade de pedidos: " << relatorio.getQuantidadePedidos() << "\n\n";
    }

    void visitar(const RelatorioEstoque& relatorio) override {
        std::cout << "[PDF]\n";
        std::cout << "Tipo: " << relatorio.tipoRelatorio() << '\n';
        std::cout << "Produtos disponiveis: " << relatorio.getProdutosDisponiveis() << '\n';
        std::cout << "Produtos esgotados: " << relatorio.getProdutosEsgotados() << "\n\n";
    }

    void visitar(const RelatorioFinanceiro& relatorio) override {
        std::cout << "[PDF]\n";
        std::cout << "Tipo: " << relatorio.tipoRelatorio() << '\n';
        std::cout << "Receita: " << relatorio.getReceita() << '\n';
        std::cout << "Despesa: " << relatorio.getDespesa() << '\n';
        std::cout << "Lucro: " << relatorio.getLucro() << "\n\n";
    }
};

class GeradorHTML : public RelatorioVisitor {
public:
    void visitar(const RelatorioVendas& relatorio) override {
        std::cout << "<html>\n";
        std::cout << "<body>\n";
        std::cout << "  <h1>" << relatorio.tipoRelatorio() << "</h1>\n";
        std::cout << "  <p>Total de vendas: " << relatorio.getTotalVendas() << "</p>\n";
        std::cout << "  <p>Quantidade de pedidos: " << relatorio.getQuantidadePedidos() << "</p>\n";
        std::cout << "</body>\n";
        std::cout << "</html>\n\n";
    }

    void visitar(const RelatorioEstoque& relatorio) override {
        std::cout << "<html>\n";
        std::cout << "<body>\n";
        std::cout << "  <h1>" << relatorio.tipoRelatorio() << "</h1>\n";
        std::cout << "  <p>Produtos disponiveis: " << relatorio.getProdutosDisponiveis() << "</p>\n";
        std::cout << "  <p>Produtos esgotados: " << relatorio.getProdutosEsgotados() << "</p>\n";
        std::cout << "</body>\n";
        std::cout << "</html>\n\n";
    }

    void visitar(const RelatorioFinanceiro& relatorio) override {
        std::cout << "<html>\n";
        std::cout << "<body>\n";
        std::cout << "  <h1>" << relatorio.tipoRelatorio() << "</h1>\n";
        std::cout << "  <p>Receita: " << relatorio.getReceita() << "</p>\n";
        std::cout << "  <p>Despesa: " << relatorio.getDespesa() << "</p>\n";
        std::cout << "  <p>Lucro: " << relatorio.getLucro() << "</p>\n";
        std::cout << "</body>\n";
        std::cout << "</html>\n\n";
    }
};

class GeradorCSV : public RelatorioVisitor {
public:
    void visitar(const RelatorioVendas& relatorio) override {
        std::cout << "Tipo,Total de Vendas,Quantidade de Pedidos\n";
        std::cout << relatorio.tipoRelatorio() << ','
                  << relatorio.getTotalVendas() << ','
                  << relatorio.getQuantidadePedidos() << "\n\n";
    }

    void visitar(const RelatorioEstoque& relatorio) override {
        std::cout << "Tipo,Produtos Disponiveis,Produtos Esgotados\n";
        std::cout << relatorio.tipoRelatorio() << ','
                  << relatorio.getProdutosDisponiveis() << ','
                  << relatorio.getProdutosEsgotados() << "\n\n";
    }

    void visitar(const RelatorioFinanceiro& relatorio) override {
        std::cout << "Tipo,Receita,Despesa,Lucro\n";
        std::cout << relatorio.tipoRelatorio() << ','
                  << relatorio.getReceita() << ','
                  << relatorio.getDespesa() << ','
                  << relatorio.getLucro() << "\n\n";
    }
};

void gerarRelatorios(
    const std::vector<std::unique_ptr<Relatorio>>& relatorios,
    RelatorioVisitor& gerador
) {
    for (const auto& relatorio : relatorios) {
        relatorio->aceitar(gerador);
    }
}

int main() {
    std::vector<std::unique_ptr<Relatorio>> relatorios;

    relatorios.push_back(std::make_unique<RelatorioVendas>(15000.0, 120));
    relatorios.push_back(std::make_unique<RelatorioEstoque>(350, 25));
    relatorios.push_back(std::make_unique<RelatorioFinanceiro>(50000.0, 32000.0));

    GeradorPDF geradorPDF;
    GeradorHTML geradorHTML;
    GeradorCSV geradorCSV;

    std::cout << "PDF\n\n";
    gerarRelatorios(relatorios, geradorPDF);

    std::cout << "HTML\n\n";
    gerarRelatorios(relatorios, geradorHTML);

    std::cout << "CSV\n\n";
    gerarRelatorios(relatorios, geradorCSV);

    return 0;
}