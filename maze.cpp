#include "maze.hpp"
#include <print>
#include <random>

static std::mt19937 gen(std::random_device{}());

char random_cell() {
    std::uniform_int_distribution<int> dist(1, 3);
    int flag = dist(gen);
    if (flag == 1){
        return '.';
    } 
    if (flag == 2){
        return '|';
    } 
    return '_';
}

LinkedList<char> create_row(int r, int c, int size, int& pathCol) {
    //This determines the critical path
    int newCol;
    if (r == 1) {
        newCol = pathCol; //So if this is the "first" row (technically the last) the top of the endpoint is always free
    } 
    else if (r == size) {
        newCol = c - 1; //If this is the "last" row (the place we begin) the cell to the left is always free
    } 
    else {
        std::uniform_int_distribution<int> dist(0, c - 1); //else generate a random endpoint
        newCol = dist(gen);
    }

    int lo = std::min(pathCol, newCol);
    int hi = std::max(pathCol, newCol);

    LinkedList<char> row;
    for (int coord = 0; coord < c; coord++) {
        if (r == 1 && coord == 0){
            row.append('E');
        }             
        else if (r == size && coord == c - 1){
            row.append('S');
        } 
        else if (coord >= lo && coord <= hi) {
            row.append('.');
        } 
        else{
            row.append(random_cell());
        }                                  
    }

    pathCol = newCol;
    return row;
}

Stack<LinkedList<char>> create_maze(int r, int c) {
    Stack<LinkedList<char>> maze;
    int pathCol = 0;    
    for (int i = 1; i <= r; i++) {
        maze.push(create_row(i, c, r, pathCol));
    }
    return maze;
}

