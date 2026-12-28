#ifndef CPP_ADT_PATTERNS_BFS_PATTERNS_HPP
#define CPP_ADT_PATTERNS_BFS_PATTERNS_HPP

#include <queue>
#include <utility>
#include <vector>

// Grid BFS patterns. All functions take grids by value so they can mark cells
// in place as visited without mutating the caller's data.
namespace cppadt::patterns {

// Shortest clear path through an n×n binary matrix (0=open, 1=blocked).
// Movement is 8-directional. Returns -1 if no path exists.
inline int shortest_path_binary_matrix(std::vector<std::vector<int>> grid) {
  int n = static_cast<int>(grid.size());
  if (grid[0][0] != 0 || grid[n - 1][n - 1] != 0) return -1;
  if (n == 1) return 1;
  std::queue<std::pair<int, int>> q;
  q.push({0, 0});
  grid[0][0] = 1;
  int dist = 1;
  while (!q.empty()) {
    dist++;
    int sz = static_cast<int>(q.size());
    while (sz--) {
      auto [r, c] = q.front();
      q.pop();
      for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
          if (dr == 0 && dc == 0) continue;
          int nr = r + dr, nc = c + dc;
          if (nr < 0 || nr >= n || nc < 0 || nc >= n || grid[nr][nc] != 0) continue;
          if (nr == n - 1 && nc == n - 1) return dist;
          grid[nr][nc] = 1;
          q.push({nr, nc});
        }
      }
    }
  }
  return -1;
}

// Count the number of islands (connected '1' cells). O(rows × cols).
inline int num_islands(std::vector<std::vector<char>> grid) {
  int rows = static_cast<int>(grid.size());
  int cols = static_cast<int>(grid[0].size());
  const int dr[] = {-1, 1, 0, 0};
  const int dc[] = {0, 0, -1, 1};
  int count = 0;
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      if (grid[r][c] != '1') continue;
      ++count;
      std::queue<std::pair<int, int>> q;
      q.push({r, c});
      grid[r][c] = '0';
      while (!q.empty()) {
        auto [cr, cc] = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d) {
          int nr = cr + dr[d], nc = cc + dc[d];
          if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == '1') {
            grid[nr][nc] = '0';
            q.push({nr, nc});
          }
        }
      }
    }
  }
  return count;
}

// Minimum minutes for all fresh oranges to rot via multi-source BFS.
// 0=empty, 1=fresh, 2=rotten. Returns -1 if any fresh orange can never rot.
inline int oranges_rotting(std::vector<std::vector<int>> grid) {
  int rows = static_cast<int>(grid.size());
  int cols = static_cast<int>(grid[0].size());
  std::queue<std::pair<int, int>> q;
  int fresh = 0;
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      if (grid[r][c] == 2) q.push({r, c});
      else if (grid[r][c] == 1) ++fresh;
    }
  }
  if (fresh == 0) return 0;
  const int dr[] = {-1, 1, 0, 0};
  const int dc[] = {0, 0, -1, 1};
  int minutes = 0;
  while (!q.empty() && fresh > 0) {
    ++minutes;
    int sz = static_cast<int>(q.size());
    while (sz--) {
      auto [r, c] = q.front();
      q.pop();
      for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
          grid[nr][nc] = 2;
          --fresh;
          q.push({nr, nc});
        }
      }
    }
  }
  return fresh == 0 ? minutes : -1;
}

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_BFS_PATTERNS_HPP
