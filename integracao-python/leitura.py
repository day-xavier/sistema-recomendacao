import pandas as pd

def ler_dados(caminho):
    codigo_clientes = []
    indice_clientes = {}
    produtos = []
    indice_produtos = {}
    compras = []

    tabela = pd.read_csv(caminho, dtype=str, encoding="latin-1")

    for cliente, produto, nome in zip(tabela["COD_CLIENTE"], tabela["COD_PRODUTO"], tabela["NOME_PRODUTO"]):
        nome = nome.strip()

        if cliente not in indice_clientes:
            indice_clientes[cliente] = len(codigo_clientes)
            codigo_clientes.append(cliente)
            compras.append([])

        if produto not in indice_produtos:
            indice_produtos[produto] = len(produtos)
            produtos.append(nome)

        ic = indice_clientes[cliente]
        ip = indice_produtos[produto]
        if ip not in compras[ic]:
            compras[ic].append(ip)

    return codigo_clientes, indice_clientes, produtos, indice_produtos, compras

if __name__ == "__main__":
    c, ic, p, ip, comp = ler_dados("../dados/dados_venda_cluster_17.csv")
    print(len(c), len(p), comp[1])