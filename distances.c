#include <stdio.h>
#include <limits.h>

#define V 15

char cities[V][20] = {
"Delhi","Mumbai","Kolkata","Chennai","Bengaluru",
"Hyderabad","Jaipur","Lucknow","Bhopal","Ahmedabad",
"Pune","Kochi","Patna","Chandigarh","Guwahati"
};

int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, index;

    for (int i = 0; i < V; i++) {
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

void dijkstra(int graph[V][V], int src) {
    int dist[V], visited[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited);
        visited[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\nShortest distances:\n");
    for (int i = 0; i < V; i++) {
        printf("%s -> %s = %d km\n",
               cities[src], cities[i], dist[i]);
    }
}

int main() {

int graph[V][V] = {

/*D  M  K  C  B  H  J  L  BP A  P  KO PA CH GU*/
{0,1149,1500,2200,2150,1560,280,550,780,950,1400,2600,1000,250,1900}, //Delhi
{1149,0,1960,1330,980,710,1150,1400,770,530,150,1200,1700,1600,2700}, //Mumbai
{1500,1960,0,1670,1870,1500,1500,1000,1400,1800,2000,2300,600,1800,1000}, //Kolkata
{2200,1330,1670,0,350,630,2100,1900,1400,1800,1150,680,2000,2400,2600}, //Chennai
{2150,980,1870,350,0,570,2000,1800,1300,1500,840,550,1900,2300,2800}, //Bengaluru
{1560,710,1500,630,570,0,1400,1300,800,1200,560,1000,1400,1800,2400}, //Hyderabad
{280,1150,1500,2100,2000,1400,0,600,600,700,1300,2500,1100,500,2000}, //Jaipur
{550,1400,1000,1900,1800,1300,600,0,600,1100,1500,2300,300,800,1500}, //Lucknow
{780,770,1400,1400,1300,800,600,600,0,500,800,2000,900,1000,2200}, //Bhopal
{950,530,1800,1800,1500,1200,700,1100,500,0,650,2100,1600,1200,2500}, //Ahmedabad
{1400,150,2000,1150,840,560,1300,1500,800,650,0,1100,1800,1700,2600}, //Pune
{2600,1200,2300,680,550,1000,2500,2300,2000,2100,1100,0,2400,2800,3000}, //Kochi
{1000,1700,600,2000,1900,1400,1100,300,900,1600,1800,2400,0,1200,1200}, //Patna
{250,1600,1800,2400,2300,1800,500,800,1000,1200,1700,2800,1200,0,2100}, //Chandigarh
{1900,2700,1000,2600,2800,2400,2000,1500,2200,2500,2600,3000,1200,2100,0} //Guwahati

};

int src;

printf("Cities:\n");
for(int i=0;i<V;i++)
    printf("%d - %s\n",i,cities[i]);

printf("Enter source city index: ");
scanf("%d",&src);

dijkstra(graph,src);

return 0;
}