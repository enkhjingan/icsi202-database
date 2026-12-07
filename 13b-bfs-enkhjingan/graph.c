#include "DS.h"
/*
  Графыг эхлүүлэх функц: `g` графын хөршүүдийг хадгалах жагсаалтан хүснэгтийг эхлүүлэх функц.
  Санах ойг бэлдэж, жагсаалтын `head`, `tail` утгуудад `NULL` онооно.
 */
void gr_init_graph(Graph *g, int n)
{
	int i;
	g->adj = (List *) malloc(sizeof(List) * (n + 1));
	g->n = n;
	for (i = 0; i <= n; i++) {
		g->adj[i].head = g->adj[i].tail = NULL;
		g->adj[i].len = 0;
	}
}

/*
  Төвшний нэвтрэлтийн функц: `g` граф дээр `s` оройгоос эхлэн төвшний нэвтрэлтийг хийнэ.
  `pi`: Төвшний нэвтрэлт хийсний дараа `pi[u]` нь `u` оройд ямар оройгоос ирснийг хадгална.
 */
void gr_bfs(Graph *g, int s, int pi[])
{
	int i;
	int *visited = (int*) malloc(sizeof(int) * (g->n + 1));
	for (i = 0; i <= g->n; i++) {
		visited[i] = 0;
		pi[i] = -1;
	}
	Queue q;
	q.head = q.tail = NULL;
	q.len = 0;
	q_push(&q, s);
	visited[s] = 1;
	pi[s] = s;
	while (q.len > 0) {
		int u = q.head->x;
		q_pop(&q);
		Elm *cur = g->adj[u].head;
		while (cur != NULL) {
			int v = cur->x;
			if (!visited[v]) {
				q_push(&q, v);
				visited[v] = 1;
				pi[v] = u;
			}
		cur = cur->next;
		}
	}
	free(visited);
}

/*
  Замын оройнуудыг хэвлэх функц: `pi` хүснэгтээс `s`, `t` орой хоорондын замын мэдээллийг хэвлэнэ.
  Хамгийн эхний мөрөнд замын уртыг, дараагийн мөрөнд `s` оройгоос эхлэн ямар оройгоор дамжиж
  очиж байгаа оройнуудыг 1 хоосон зайгаар тусгаарлан хэвлэнэ.
  Хэрэв зам байхгүй бол `-1` гэсэн ганц утга хэвлэнэ.
 */
void gr_print_path(int pi[], int s, int t)
{
	Stack st;
	st.len = 0;
	st.top = NULL;
	/* Энд функцийг хэрэгжүүл */
	
	if (pi[t] == -1) {
		printf("-1\n");
	return;
	}
	// Зам буцааж хадгалах
	int curr = t;
	int length = 0;
	while (curr != s) {
		s_push(&st, curr);
		curr = pi[curr];
		length++;
	}
	s_push(&st, s);
	length++;
	printf("%d\n", length);
	while (st.len > 0) {
		int node = st.top->x;
		s_pop(&st);
		printf("%d", node);
		if (st.len > 0) printf(" ");
	}
	printf("\n");
}

/*
  Ирмэг нэмэх функц: `g` графын ирмэгүүдийг хадгалах `adj` жагсаалтан хүснэгтэд ирмэг нэмнэ.
  Уг граф нь чиглэлгүй граф тул `x`-с `y`, `y`-с `x` гэсэн хоёр ирмэгийг оруулна.
 */
void gr_add_edge(Graph *g, int x, int y)
{
	l_push_back(&g->adj[x], y);
	l_push_back(&g->adj[y], x);
	g->m++;
}
