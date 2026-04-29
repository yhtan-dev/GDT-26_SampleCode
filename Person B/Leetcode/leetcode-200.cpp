
#include <iostream>
#include <vector>


class Solution {
public:
  typedef std::vector<std::vector<char>> GridChar;

  int numIslands(GridChar& grid) {
    int len_x = grid[0].size();
    int len_y = grid.size();

    bool** traversed = new bool* [len_y];
    for (int i = 0; i < len_y; i++) {
      traversed[i] = new bool[len_x];
      memset(traversed[i], 0, len_x);
    }

    int num = 0;
    for (int y = 0; y < len_y; y++) {
      for (int x = 0; x < len_x; x++) {
        // if tile is not traversed, try to fill
        if (traversed[y][x])
          continue;
        bool land = floodIsland(grid, traversed, x, y, grid[y][x]);

        if (land.)
          num++;

      }
    }

    for (int i = 0; i < len_y; i++) {
      delete[] traversed[i];
    }
    delete[] traversed;
    traversed = nullptr;

    return num;
  }

  bool floodIsland(GridChar& grid, bool** traversed, int x, int y, bool land) {
    // exit if already traversed or if different
    if (traversed[y][x] == true) {
      return land;
    }
    if (grid[y][x] != land) {
      return land;
    }


    traversed[y][x] = true;

    // explore surrounding tiles
    if (y > 0) {
      floodIsland(grid, traversed, x, y - 1, land);
    }
    if (y < grid.size() - 1) {
      floodIsland(grid, traversed, x, y + 1, land);
    }
    if (x > 0) {
      floodIsland(grid, traversed, x - 1, y, land);
    }
    if (x < grid[0].size() - 1) {
      floodIsland(grid, traversed, x + 1, y, land);
    }

    
    return (grid[y][x] == land);
  }

};