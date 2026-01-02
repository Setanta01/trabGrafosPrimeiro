#include <stdio.h>

#define TAMANHO 100

struct Vertice 
{
    char nome;
    int grau;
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
        return 1;

    visitado[origem] = 1;

    for (int i = 0; i < V; i++) 
    {
        if (grafo[origem][i] && !visitado[i]) 
        {
            if (cicla(i, destino, visitado, V))
                return 1;
        }
    }

    return 0;
}


int indice(char nome) 
{
    return nome - 'A'; 
}

int custo = 0;

void gere(struct Vertice *vertices, struct Aresta *arestas, int A, int V) 
{
    
    for (int i = 0; i < A - 1; i++) 
    {
        for (int j = i + 1; j < A; j++) 
        {
            if (arestas[i].peso > arestas[j].peso) 
            {
                struct Aresta temp = arestas[i];
                arestas[i] = arestas[j];
                arestas[j] = temp;
            }
        }
    } 
    for (int i = 0; i < V; i++) 
    {
    vertices[i].grau = 0;
    }
    for (int i = 0; i < A; i++) 
    {
        int u = indice(arestas[i].a.nome);
        int v = indice(arestas[i].b.nome);

        int visitado[TAMANHO] = {0};

        if (cicla(u, v, visitado, V)) 
        {
            continue; 
        }

        grafo[u][v] = 1;
        grafo[v][u] = 1;

        vertices[u].grau++;
        vertices[v].grau++;

        custo += arestas[i].peso;
        
    }
}

int main() 
{
    int V = 7;
    struct Vertice vertices[V];
    int A = 10;
    nomear(vertices, V);
    struct Aresta arestas[] = 
    {
        {{'A'}, {'B'}, 3},
        {{'A'}, {'C'}, 1},
        {{'B'}, {'C'}, 4},
        {{'B'}, {'D'}, 6},
        {{'C'}, {'D'}, 5},
        {{'C'}, {'E'}, 2},
        {{'D'}, {'E'}, 7},
        {{'D'}, {'F'}, 8},
        {{'E'}, {'G'}, 3},
        {{'F'}, {'G'}, 4}
    };
    gere(vertices, arestas, A, V);
    for (int i = 0; i < V; i++) 
    {
        if (vertices[i].grau == 1)
        {   
            for (int j = 0; j < A; j++) 
            {
                int u = indice(arestas[j].a.nome);
                int v = indice(arestas[j].b.nome);
                
                if (grafo[u][v] == 1){
                   continue; 
                }
                

                if ((u == i || v == i) && grafo[u][v] == 0) 
                { 
                    int visitado[TAMANHO] = {0};
                    grafo[u][v] = grafo[v][u] = 1;
                    vertices[u].grau++;
                    vertices[v].grau++;
                    custo += arestas[j].peso;
                    break;  
                }
            }
        }
    }
    for (int i = 0; i < V; i++) 
    {
    printf("Vertice %c é grau %d\n", vertices[i].nome, vertices[i].grau);
    }
    printf("Custo total: %d\n", custo);
}