#include <stdio.h>
#define TAMANHO 100
struct Vertice 
{
    char nome;
};
struct Aresta 
{
    struct Vertice a, b;
    int peso;
};
int grafo[TAMANHO][TAMANHO];
void nomear(struct Vertice *vertices, int n) 
{
    for (int i = 0; i < n; i++) 
    {
        vertices[i].nome = 'A' + i;
    }
}
int cicla(int origem, int destino, int visitado[], int V) 
{
    if (origem == destino)
    {
        return 1;
    }        
    visitado[origem] = 1;
    for (int i = 0; i < V; i++) 
    {
        if (grafo[origem][i] && !visitado[i]) 
        {
            if (cicla(i, destino, visitado, V))
            {
                return 1;
            }
                
        }
    }
    return 0;
}
int indice(char nome) 
{
    return nome - 'A'; 
}
int main() 
{
    int V = 3;
    struct Vertice vertices[V];
    int A = 1;
    nomear(vertices, V);
    struct Aresta arestas[] = 
    {
        {{'A'}, {'B'}, 3}   
    };
    for (int i = 0; i < A; i++) 
    {
        int u = indice(arestas[i].a.nome);
        int v = indice(arestas[i].b.nome);
        grafo[u][v] = grafo[v][u] = 1;
    }
    int conexo = 1;
    for (int i = 1; i < V; i++) 
    {
        int visitado[TAMANHO] = {0};
        if (!cicla(0, i, visitado, V)) 
        {
            conexo = 0;
            break;
        }
    }
    if (conexo == 1)
    {
        printf("O GRAFO É CONEXO");
    }
    else
    {
        printf("O GRAFO NÃO É CONEXO");
    }
}