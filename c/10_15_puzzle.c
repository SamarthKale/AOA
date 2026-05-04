#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 4
#define MAX 100

int goal[N][N];

typedef struct Node {
    int mat[N][N], x, y, g, h;
    struct Node *parent;
    char move[10];
} Node;

int cost(int a[N][N]) {
    int c = 0;
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(a[i][j] && a[i][j]!=goal[i][j])
                c++;
    return c;
}

Node* newNode(int mat[N][N], int x, int y, int nx, int ny, int g, Node* p, char *m) {
    Node* n = (Node*)malloc(sizeof(Node));
    memcpy(n->mat, mat, sizeof(n->mat));
    int t = n->mat[x][y];
    n->mat[x][y] = n->mat[nx][ny];
    n->mat[nx][ny] = t;
    n->x = nx; n->y = ny;
    n->g = g; n->h = cost(n->mat);
    n->parent = p;
    strcpy(n->move, m);
    return n;
}

Node* pq[MAX];
int sz = 0;

void push(Node* n){ pq[sz++] = n; }

Node* pop(){
    int m=0;
    for(int i=1;i<sz;i++)
        if(pq[i]->g+pq[i]->h < pq[m]->g+pq[m]->h)
            m=i;
    Node* t=pq[m];
    pq[m]=pq[--sz];
    return t;
}

int isGoal(int a[N][N]) {
    return cost(a)==0;
}

void print(int a[N][N]){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++) printf("%2d ",a[i][j]);
        printf("\n");
    }
    printf("\n");
}

void path(Node* r){
    if(!r) return;
    path(r->parent);

    static int s=1;
    printf("Step %d (%s):\n", s++, r->move);
    print(r->mat);
}

void solve(int a[N][N], int x, int y){
    push(newNode(a,x,y,x,y,0,NULL,"START"));

    int dx[]={1,-1,0,0}, dy[]={0,0,1,-1};
    char *mv[]={"DOWN","UP","RIGHT","LEFT"};

    while(sz){
        Node* cur=pop();

        if(isGoal(cur->mat)){
            printf("\nSolution Found!\n\n");
            path(cur);
            return;
        }

        for(int i=0;i<4;i++){
            int nx=cur->x+dx[i], ny=cur->y+dy[i];
            if(nx>=0&&ny>=0&&nx<N&&ny<N)
                push(newNode(cur->mat,cur->x,cur->y,nx,ny,cur->g+1,cur,mv[i]));
        }
    }
}

int main(){
    int a[N][N], x, y;

    printf("Enter initial state:\n");
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            scanf("%d",&a[i][j]);
            if(a[i][j]==0) x=i,y=j;
        }

    printf("Enter goal state:\n");
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            scanf("%d",&goal[i][j]);

    solve(a,x,y);

    return 0;
}
