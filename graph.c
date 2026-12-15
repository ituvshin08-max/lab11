
#include "DS.h"

/*
  Графыг эхлүүлэх функц.
*/
void gr_init_graph(Graph *g, int n)
{
    int i;
    g->adj = (List *) malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/*
  Гүний хайлтаар холбоост бүрдлүүдийг олох функц.
*/
void gr_connected_components(Graph *g, int *cc)
{
    cc[0] = 0;

    char *visited = (char *) calloc(g->n + 1, 1);
    int *stack = (int *) malloc(sizeof(int) * (g->n + 1));
    int s, top;

    /* Очиж үзээгүй орой бүрээс шинэ гүний хайлт эхлүүлнэ. Рекурсийн
       оронд стек ашиглаж, орой бүрийг стект нэг л удаа хийнэ: O(n + m). */
    for (s = 1; s <= g->n; s++) {
        if (visited[s])
            continue;
        int size = 0;
        top = 0;
        visited[s] = 1;
        stack[top++] = s;
        while (top > 0) {
            int u = stack[--top];
            size++;
            Elm *i;
            for (i = g->adj[u].head; i != NULL; i = i->next) {
                if (!visited[i->x]) {
                    visited[i->x] = 1;
                    stack[top++] = i->x;
                }
            }
        }
        cc[++cc[0]] = size;
    }

    free(stack);
    free(visited);
}

/*
  Чиглэлгүй графт ирмэг нэмэх функц.
*/
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);
    g->m++;
}
