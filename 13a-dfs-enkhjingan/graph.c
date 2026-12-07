#include "DS.h"
#define bool int
#define true 1
#define false 0

/*
  Графыг эхлүүлэх функц: `g` графын хөршүүдийг хадгалах жагсаалтан хүснэгтийг эхлүүлэх функц.
  Санах ойг бэлдэж, жагсаалтын `head`, `tail` утгуудад `NULL` онооно.
 */
void gr_init_graph(Graph *g, int n) //g graph hayg, n oroin too
{
	int i;
	g->adj = (List *) malloc(sizeof(List) * (n + 1)); //g->adj hurshin jagsaalt, oroig 1 ees ehluulj ashiglah 
	g->n = n; //oroin toog
	for (i = 0; i <= n; i++) { //graph buh oroi ehendee hurshguui
		g->adj[i].head = g->adj[i].tail = NULL;
		g->adj[i].len = 0;
	}
}

void gr_add_edge(Graph *g, int x, int y) { //x, y hoyr irmeg nemeh funkts
    l_push_back(&(g->adj[x]), y);
    l_push_back(&(g->adj[y]), x);
}

/*
  Ирмэг нэмэх функц: `g` графын ирмэгүүдийг хадгалах `adj` жагсаалтан хүснэгтэд ирмэг нэмнэ.
  Уг граф нь чиглэлгүй граф тул `x`-с `y`, `y`-с `x` гэсэн хоёр ирмэгийг оруулна.
 */
static void gr_dfs(Graph *g, int v, int cc_num, int *cc, bool *visited) { //gunii nevtrelt
    visited[v] = true;
    cc[v] = cc_num;

    for (Elm *cur = g->adj[v].head; cur != NULL; cur = cur->next) {
		int u = cur->x;
		if (!visited[u]) {
			gr_dfs(g, u, cc_num, cc, visited);
		}
	}
}

/*
  Гүний нэвтрэлтийн функц: `g` граф дээр гүний нэвтрэлт хийн холбоост бүрдлүүдийн талаарх
  даалгаварт заагдсан мэдээллийг хэвлэнэ.
 */
void gr_connected_components(Graph *g, int *cc)
{
    bool *visited = (bool *)malloc((g->n + 1) * sizeof(bool)); //ymr oroi zochilson esehiig shalgah
    for (int i = 1; i <= g->n; i++) { //buh oroig zochlooguigeer bolgoh
        visited[i] = false;
        cc[i] = 0;
    }

    int cc_num = 0;
    for (int i = 1; i <= g->n; i++) { //buh oroigoor yvah
        if (!visited[i]) { //zovhloogui bol shine burdel ehelj, oroigoos dfsehluulj buh oroig temdegleh
            cc_num++;
            gr_dfs(g, i, cc_num, cc, visited);
        }
    }

    int *component_sizes = (int *)calloc(cc_num + 1, sizeof(int)); //burdel buriin heden oroitoig tooloh
    for (int i = 1; i <= g->n; i++) {
        component_sizes[cc[i]]++; //cc[i] n i burdel ymar oroid bgag zaadg
    }

    cc[0] = cc_num; //niit burdliin too
    for (int i = 1; i <= cc_num; i++) {
        cc[i] = component_sizes[i];
    }

    free(visited);
    free(component_sizes);
}
