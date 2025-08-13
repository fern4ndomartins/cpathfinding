#include "raylib.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include <time.h>  

#define GRAPHSIZE 10

typedef struct {
    int distance_from_source;
    int visited;
    int id;
    int x, y; 
    int num_neighbors;
    int *neighbors;
} Node;

int contains(int *array, int array_size, int value) {
    for (int i = 0; i < array_size; i++) {
        if (array[i] == value) {
            return 1; 
        }
    }
    return 0; 
}

void initialization(Node *nodes, int size) {
    for (int i=0; i<size; i++) {
        Node *node = &nodes[i];
        node->distance_from_source=__INT_MAX__;
        node->visited = 0;
        node->num_neighbors=0;
        node->neighbors=malloc(sizeof(int));
    }
}

int get_rounded_distance(int firstnode, int secondnode, Node *nodes) {
    Node *node1 = &nodes[firstnode]; 
    Node *node2 = &nodes[secondnode]; 
    int distx = node1->x - node2->x;
    int disty = node1->y - node2->y;
    float distance = sqrt(distx*distx + disty*disty);
    return (int)distance;
}

void add_node(Node *nodes, int id) {
    Node *node = &nodes[id];
    node->id = id;
    node->x = (rand() % 81) *10;
    node->y = (rand() % 41) *10;
    node->num_neighbors = 0;
    node->neighbors = NULL;
    int max_neighbors = rand() % (GRAPHSIZE / 3 + 1);
    while (node->num_neighbors < max_neighbors) {
        int num = rand() % GRAPHSIZE;
        if (num == id) continue;
        if (contains(node->neighbors, node->num_neighbors, num)) continue;

        node->neighbors = realloc(node->neighbors, (node->num_neighbors + 1) * sizeof(int));
        node->neighbors[node->num_neighbors] = num;
        node->num_neighbors++;

        Node *other = &nodes[num];
        if (!contains(other->neighbors, other->num_neighbors, id)) {
            other->neighbors = realloc(other->neighbors, (other->num_neighbors + 1) * sizeof(int));
            other->neighbors[other->num_neighbors] = id;
            other->num_neighbors++;
        }
    }
}


void find_shortest_distance(int start, int end, Node *nodes) {
    Node *start_node = &nodes[start];
    start_node->distance_from_source = 0;
    while (1) {
        float min_distance = __INT_MAX__;
        Node *current = NULL;
        for (int i = 0; i < GRAPHSIZE; i++) {
            if (!nodes[i].visited && nodes[i].distance_from_source < min_distance) {
                min_distance = nodes[i].distance_from_source;
                current = &nodes[i];
            }
        }
        if (current == NULL || current->id == end) break; 
        current->visited = 1;
        
        for (int i=0;i<current->num_neighbors; i++) {
            int neighborId = current->neighbors[i];
            Node *neighbor = &nodes[neighborId];

            if (neighbor->visited) continue;

            float distance = get_rounded_distance(current->id, neighborId, nodes);
            float alt = current->distance_from_source + distance;

            if (alt < neighbor->distance_from_source) {
                neighbor->distance_from_source = alt;
            }
        }
        
    } 
}

int main(void) {
    srand(time(NULL));
    Node graph[GRAPHSIZE];
    initialization(graph, GRAPHSIZE);
    for (int i=0; i<GRAPHSIZE; i++) {
        add_node(graph, i);
    }
    int start, end;
    printf("type in starting and ending nodes: \n");
    scanf("%d %d", &start, &end);

    const int screenWidth = 800;
    const int screenHeight = 450;
    SetTraceLogLevel(LOG_NONE);
    InitWindow(screenWidth, screenHeight, "dijkstra");
    SetTargetFPS(60); 

    
    start -=1;
    end -=1;
    for (int i = 0; i < GRAPHSIZE; i++) {
        printf("Node %d (%d, %d): ", i, graph[i].x, graph[i].y);
        for (int j = 0; j < graph[i].num_neighbors; j++) {
            printf("%d ", graph[i].neighbors[j]);
        }
        printf("\n");
    }

    find_shortest_distance(start, end, graph);
    printf("the sortest path between %d and %d is %d\n", start+1, end+1, graph[end].distance_from_source);

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int i=0; i<GRAPHSIZE; i++) {
            DrawCircle(graph[i].x, graph[i].y, 3, BLACK);
            char buffer[12];
            sprintf(buffer, "%d", i+1);
            DrawText(buffer, graph[i].x+5, graph[i].y+5, 10, BLUE);
            for (int j=0; j<graph[i].num_neighbors; j++) {
                int neighbor_id = graph[i].neighbors[j];
                if (graph[i].id < neighbor_id) {
                    Node neighbor = graph[graph[i].neighbors[j]];
                    int distx = graph[i].x - neighbor.x;
                    int disty = graph[i].y - neighbor.y;
                    float distance = sqrt(distx*distx + disty*disty);
                    char buffer[12];
                    sprintf(buffer, "%d", (int)distance);
                    DrawText(buffer, (graph[i].x+neighbor.x)/2, (graph[i].y+neighbor.y)/2, 10, BLACK);
                    DrawLine(graph[i].x, graph[i].y, neighbor.x, neighbor.y, GREEN);
                }
            }
        }
        
        EndDrawing();
    }

    CloseWindow();

    return 0;
}



