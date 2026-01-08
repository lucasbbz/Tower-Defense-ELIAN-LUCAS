#include "Astar.hpp"
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <limits>

struct Node {
    int x, y;
    float gCost; // coût depuis le départ
    float hCost; // heuristique jusqu'à l'arrivée
    Node* parent = nullptr;

    float fCost() const { return gCost + hCost; }
};

std::vector<std::pair<int,int>> AStar(int tileMap[][MAP_WIDTH],
                                      std::pair<int,int> start,
                                      std::pair<int,int> goal)
{
    // Grille pour marquer les cases fermées
    bool closed[MAP_HEIGHT][MAP_WIDTH] = {false};

    // Stockage des noeuds par valeur (pas besoin de new/delete)
    Node allNodes[MAP_HEIGHT][MAP_WIDTH];

    // Initialisation des noeuds
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            allNodes[y][x] = Node{x, y, std::numeric_limits<float>::infinity(), 0.f, nullptr};
        }
    }

    auto heuristic = [](int x1, int y1, int x2, int y2) {
        return float(std::abs(x1 - x2) + std::abs(y1 - y2)); // Manhattan
    };

    auto cmp = [](Node* a, Node* b) { return a->fCost() > b->fCost(); };
    std::priority_queue<Node*, std::vector<Node*>, decltype(cmp)> open(cmp);

    Node* startNode = &allNodes[start.second][start.first];
    startNode->gCost = 0.f;
    startNode->hCost = heuristic(start.first, start.second, goal.first, goal.second);
    open.push(startNode);

    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    Node* endNode = nullptr;

    while(!open.empty()) {
        Node* current = open.top(); open.pop();
        int x = current->x;
        int y = current->y;

        if(closed[y][x]) continue;
        closed[y][x] = true;

        if(x == goal.first && y == goal.second) {
            endNode = current;
            break;
        }

        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // éviter les bords
            if(nx < 0 || ny < 0 || nx >= MAP_WIDTH-1 || ny >= MAP_HEIGHT-1) continue;

            // seulement cases noires (1) et grises (5)
            if(tileMap[ny][nx] != 1 && tileMap[ny][nx] != 2 && tileMap[ny][nx] != 3 && tileMap[ny][nx] != 5) continue;
            if(closed[ny][nx]) continue;

            Node* neighbor = &allNodes[ny][nx];
            float tentativeG = current->gCost + 1.f;

            if(tentativeG < neighbor->gCost) {
                neighbor->gCost = tentativeG;
                neighbor->hCost = heuristic(nx, ny, goal.first, goal.second);
                neighbor->parent = current;
                open.push(neighbor);
            }
        }
    }

    std::vector<std::pair<int,int>> path;
    Node* node = endNode;
    while(node) {
        path.emplace_back(node->x, node->y);
        node = node->parent;
    }
    std::reverse(path.begin(), path.end());

    return path;
}