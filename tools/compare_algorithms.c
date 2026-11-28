#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "case.h"
#include "merge_sort.h"
#include "quick_sort.h"
#include "binary_search.h"
#include "recursive_binary_search.h"
#include "naive.h"
#include "kmp.h"
#include "rabin_karp.h"
#include "citation_graph.h"
#include "bfs.h"
#include "dijkstra.h"
#include "bellman_ford.h"

static double ms(clock_t start) { return 1000.0*(double)(clock()-start)/CLOCKS_PER_SEC; }
static volatile int sink=0;
static int sorted(const Case *a,int n) {for(int i=1;i<n;i++)if(strcmp(a[i-1].case_id,a[i].case_id)>0)return 0;return 1;}
static void sort_bench(int n,int mode) {
    Case *a=calloc((size_t)n,sizeof *a), *b=calloc((size_t)n,sizeof *b);
    if(!a||!b){puts("Allocation failed");free(a);free(b);return;}
    for(int i=0;i<n;i++) {
        int v=mode==0?i:mode==1?n-1-i:(i*7919)%n;
        snprintf(a[i].case_id,MAX_ID,"%08d",v);
    }
    memcpy(b,a,(size_t)n*sizeof *a);
    clock_t t=clock();mergeSort(a,0,n-1);double merge=ms(t);
    t=clock();quickSort(b,0,n-1);double quick=ms(t);
    printf("SORT,%s,%d,%.4f,%.4f,%s\n",mode==0?"sorted":mode==1?"reverse":"shuffled",n,merge,quick,
           sorted(a,n)&&sorted(b,n)?"PASS":"FAIL");
    free(a);free(b);
}
static void string_bench(size_t n,const char *pattern) {
    char *text=malloc(n+1);
    if(!text){puts("Allocation failed");return;}
    memset(text,'a',n);text[n]='\0';
    const int reps=20;
    clock_t t=clock();int a=0,b=0,c=0;
    for(int i=0;i<reps;i++)sink+=(a=naiveSearch(text,pattern,0,NULL,0));
    double naive=ms(t)/reps;
    t=clock();for(int i=0;i<reps;i++)sink+=(b=kmpSearch(text,pattern,0,NULL,0));
    double kmp=ms(t)/reps;
    t=clock();for(int i=0;i<reps;i++)sink+=(c=rabinKarpSearch(text,pattern,0,NULL,0));
    double rk=ms(t)/reps;
    printf("STRING,%zu,%.6f,%.6f,%.6f,%s\n",n,naive,kmp,rk,a==b&&b==c?"PASS":"FAIL");
    free(text);
}
static void binary_bench(void) {
    Case a[20]={0};for(int i=0;i<20;i++)snprintf(a[i].case_id,MAX_ID,"%03d",101+i);
    int ok=1;
    for(int i=0;i<20;i++) {
        int x=binarySearch(a,20,a[i].case_id),y=recursiveBinarySearch(a,20,a[i].case_id);
        if(x!=i||y!=i)ok=0;
    }
    if(binarySearch(a,20,"999")!=-1||recursiveBinarySearch(a,20,"999")!=-1)ok=0;
    printf("BINARY,iterative_vs_recursive,%s\n",ok?"PASS":"FAIL");
}
static void graph_bench(void) {
    CitationGraph g={0};initCitationGraph(&g);
    const char *ids[][2]={{"CASE_0001","CASE_0002"},{"CASE_0002","CASE_0004"},
       {"CASE_0001","CASE_0003"},{"CASE_0003","CASE_0005"},{"CASE_0005","CASE_0004"}};
    const int weights[]={9,9,2,2,2};
    for(int i=0;i<5;i++)addCitationEdge(&g,ids[i][0],ids[i][1]);
    for(int i=0;i<5;i++)g.adjacency[findCaseNode(&g,ids[i][0])][findCaseNode(&g,ids[i][1])]=weights[i];
    int path[MAX_NODES],len=0,cost=0;
    int bfs=bfsShortestPath(&g,"CASE_0001","CASE_0004",path,&len);
    int bfsEdges=len-1;
    int d=dijkstraShortestPath(&g,"CASE_0001","CASE_0004",path,&len,&cost);
    int dCost=cost;
    int f=bellmanFordShortestPath(&g,"CASE_0001","CASE_0004",path,&len,&cost);
    printf("GRAPH,BFS_edges=%d,Dijkstra_cost=%d,BellmanFord_cost=%d,%s\n",
       bfsEdges,dCost,cost,bfs&&d&&f==1&&bfsEdges==2&&dCost==6&&cost==6?"PASS":"FAIL");
}
int main(void) {
    puts("CaseTrace reproducible comparisons (milliseconds; measured locally)");
    puts("SORT,mode,n,merge_ms,quick_ms,status");
    for(int mode=0;mode<3;mode++)for(int n=100;n<=1000;n*=10)sort_bench(n,mode);
    puts("STRING,bytes,naive_ms,kmp_ms,rabin_karp_ms,status");
    string_bench(10240,"aaaaaaaaaab");string_bench(102400,"aaaaaaaaaab");
    binary_bench();graph_bench();
    return 0;
}
