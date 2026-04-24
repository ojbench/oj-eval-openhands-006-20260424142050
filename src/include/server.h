#ifndef SERVER_H
#define SERVER_H

#include <cstdlib>
#include <iostream>

/*
 * You may need to define some global variables for the information of the game map here.
 * Although we don't encourage to use global variables in real cpp projects, you may have to use them because the use of
 * class is not taught yet. However, if you are member of A-class or have learnt the use of cpp class, member functions,
 * etc., you're free to modify this structure.
 */
int rows;         // The count of rows of the game map. You MUST NOT modify its name.
int columns;      // The count of columns of the game map. You MUST NOT modify its name.
int total_mines;  // The count of mines of the game map. You MUST NOT modify its name. You should initialize this
                  // variable in function InitMap. It will be used in the advanced task.
int game_state;  // The state of the game, 0 for continuing, 1 for winning, -1 for losing. You MUST NOT modify its name.

bool is_mine[35][35];
bool is_visited[35][35];
bool is_marked[35][35];
int mine_count_map[35][35];
int visited_non_mine_count = 0;
int total_non_mine_grids = 0;

/**
 * @brief The definition of function InitMap()
 */
void InitMap() {
  if (!(std::cin >> rows >> columns)) return;
  total_mines = 0;
  visited_non_mine_count = 0;
  game_state = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char c;
      std::cin >> c;
      is_mine[i][j] = (c == 'X');
      if (is_mine[i][j]) total_mines++;
      is_visited[i][j] = false;
      is_marked[i][j] = false;
    }
  }
  total_non_mine_grids = rows * columns - total_mines;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      mine_count_map[i][j] = 0;
      if (!is_mine[i][j]) {
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && is_mine[nr][nc]) {
              mine_count_map[i][j]++;
            }
          }
        }
      }
    }
  }
}

/**
 * @brief The definition of function VisitBlock(int, int)
 */
void VisitBlock(int r, int c) {
  if (game_state != 0) return;
  if (r < 0 || r >= rows || c < 0 || c >= columns) return;
  if (is_visited[r][c] || is_marked[r][c]) return;

  is_visited[r][c] = true;
  if (is_mine[r][c]) {
    game_state = -1;
    return;
  }

  visited_non_mine_count++;
  if (visited_non_mine_count == total_non_mine_grids) {
    game_state = 1;
    return;
  }

  if (mine_count_map[r][c] == 0) {
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) continue;
        VisitBlock(r + dr, c + dc);
        if (game_state != 0) return;
      }
    }
  }
}

/**
 * @brief The definition of function MarkMine(int, int)
 */
void MarkMine(int r, int c) {
  if (game_state != 0) return;
  if (r < 0 || r >= rows || c < 0 || c >= columns) return;
  if (is_visited[r][c] || is_marked[r][c]) return;

  is_marked[r][c] = true;
  if (!is_mine[r][c]) {
    game_state = -1;
  }
}

/**
 * @brief The definition of function AutoExplore(int, int)
 */
void AutoExplore(int r, int c) {
  if (game_state != 0) return;
  if (r < 0 || r >= rows || c < 0 || c >= columns) return;
  if (!is_visited[r][c] || is_mine[r][c]) return;

  int marked_count = 0;
  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr, nc = c + dc;
      if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && is_marked[nr][nc]) {
        marked_count++;
      }
    }
  }

  if (marked_count == mine_count_map[r][c]) {
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) continue;
        int nr = r + dr, nc = c + dc;
        if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && !is_visited[nr][nc] && !is_marked[nr][nc]) {
          VisitBlock(nr, nc);
          if (game_state != 0) return;
        }
      }
    }
  }
}

/**
 * @brief The definition of function ExitGame()
 */
void ExitGame() {
  if (game_state == 1) {
    std::cout << "YOU WIN!" << std::endl;
    std::cout << visited_non_mine_count << " " << total_mines << std::endl;
  } else {
    std::cout << "GAME OVER!" << std::endl;
    int correctly_marked = 0;
    for (int i = 0; i < rows; ++i) {
      for (int j = 0; j < columns; ++j) {
        if (is_marked[i][j] && is_mine[i][j]) correctly_marked++;
      }
    }
    std::cout << visited_non_mine_count << " " << correctly_marked << std::endl;
  }
  exit(0);
}

/**
 * @brief The definition of function PrintMap()
 */
void PrintMap() {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (game_state == 1) {
        if (is_mine[i][j]) std::cout << "@";
        else std::cout << mine_count_map[i][j];
      } else {
        if (is_marked[i][j]) {
          if (is_mine[i][j]) std::cout << "@";
          else std::cout << "X";
        } else if (is_visited[i][j]) {
          if (is_mine[i][j]) std::cout << "X";
          else std::cout << mine_count_map[i][j];
        } else {
          std::cout << "?";
        }
      }
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

#endif
