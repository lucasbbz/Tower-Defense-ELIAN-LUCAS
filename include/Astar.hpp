#ifndef ASTAR_HPP
#define ASTAR_HPP

#include <vector>
#include <utility>
#include "map.hpp"

std::vector<std::pair<int,int>> AStar(int tileMap[][MAP_WIDTH], 
                                      std::pair<int,int> start, 
                                      std::pair<int,int> goal);

#endif