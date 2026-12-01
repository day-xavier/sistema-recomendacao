import click
import leitura
import time
import sistema_recomendacao as sr #type: ignore

@click.command()
@click.option('--arquivo', required=True, help='Arquivo CSV com as compras')
@click.option('--cliente', required=True, multiple=True, help='Codigo do cliente (pode repetir)')
@click.option('--k', type=int, default=3, help='Quantidade de produtos recomendados')
@click.option('--algoritmo', type=click.Choice(['padrao', 'eficiente', 'csr']), default='csr', help='Matriz usada na similaridade')
def main(arquivo, cliente, k, algoritmo):
    codigo_clientes, indice_clientes, produtos, indice_produtos, compras = leitura.ler_dados(arquivo)
    print("Numero de clientes:", len(codigo_clientes))
    print("Numero de produtos:", len(produtos))

    indices = []
    codigos_validos = []
    for codigo in cliente:
        if codigo in indice_clientes:
            indices.append(indice_clientes[codigo])
            codigos_validos.append(codigo)
        else:
            print(f"Cliente {codigo} nao encontrado.")


    modos = {
        'padrao': 0,
        'eficiente': 1,
        'csr': 2
    }

    modo = modos[algoritmo]

    inicio = time.perf_counter()
    resultado = sr.recomendar_clientes(compras, len(produtos), indices, k, modo)
    tempo = time.perf_counter() - inicio
    print(f"Algoritmo: {algoritmo}")
    print(f"Tempo de execucao: {tempo} segundos")

    for i in range(len(codigos_validos)): 
        print(f"Recomendacoes para o cliente {codigos_validos[i]}:")
        for indice_produto in resultado[i]:
            print(f"  - {produtos[indice_produto]}")

        if not resultado[i]:
            print("  Nenhuma recomendacao encontrada.")

if __name__ == '__main__':
    main()