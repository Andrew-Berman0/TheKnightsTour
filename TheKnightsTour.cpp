// TheKnightsTour.cpp

// Essential: Include your own header file. This provides the declarations.
#include "TheKnightsTour.h"

// Include other necessary standard library headers for the *implementations*
// (only those strictly needed for the function bodies defined below)
#include <iostream>    // For std::cout, std::cerr, std::endl
#include <algorithm>   // For std::sort
#include <utility>     // For std::pair (already in .h, but good to ensure if needed locally)

// =========================================================================
// Constructor Definition
// Note: x_moves and y_moves are initialized in the member initializer list
TheKnightsTour::TheKnightsTour(int board_size)
    : N(board_size),
      x_moves{2, 1, -1, -2, -2, -1, 1, 2}, // Initialize const array members here
      y_moves{1, 2, 2, 1, -1, -2, -2, -1}  // in the constructor's initializer list
{
    // Resize the board directly and initialize all elements to 0
    board.resize(N, std::vector<int>(N, 0));
}

// =========================================================================
// Private Helper Function Definitions (matching declarations in .h)

// isValidMove: Checks if a potential move (x, y) is within bounds and unvisited.
bool TheKnightsTour::isValidMove(const std::vector<std::vector<int>>& current_board, int x, int y) const {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return false; // Out of bounds
    }
    if (current_board[x][y] != 0) {
        return false; // Already visited
    }
    return true;
}

// countWarnsdorffMoves: Counts valid onward moves from a given square.
int TheKnightsTour::countWarnsdorffMoves(const std::vector<std::vector<int>>& current_board, int x_coord, int y_coord) const {
    int count = 0;
    for (int i = 0; i < 8; ++i) {
        int new_x_coord = x_coord + x_moves[i];
        int new_y_coord = y_coord + y_moves[i];
        if (isValidMove(current_board, new_x_coord, new_y_coord)) {
            count++;
        }
    }
    return count;
}

// getSortedNextMoves: Collects, sorts, and returns valid next moves.
std::vector<std::pair<int, std::pair<int, int>>> TheKnightsTour::getSortedNextMoves(
    const std::vector<std::vector<int>>& current_board, int x_coord, int y_coord) const {

    std::vector<std::pair<int, std::pair<int, int>>> candidates;

    for (int i = 0; i < 8; ++i) {
        int new_x_coord = x_coord + x_moves[i];
        int new_y_coord = y_coord + y_moves[i];

        if (isValidMove(current_board, new_x_coord, new_y_coord)) {
            int onward_degree = countWarnsdorffMoves(current_board, new_x_coord, new_y_coord);
            candidates.push_back({onward_degree, {new_x_coord, new_y_coord}});
        }
    }

    std::sort(candidates.begin(), candidates.end());

    return candidates;
}

// The core recursive backtracking function
bool TheKnightsTour::solveKnightTour(std::vector<std::vector<int>>& current_board, int x, int y, int move_count) {
    if (move_count == N * N) {
        return true;
    }

    std::vector<std::pair<int, std::pair<int, int>>> sorted_candidates =
        getSortedNextMoves(current_board, x, y);

    for (const auto& candidate : sorted_candidates) {
        int next_x = candidate.second.first;
        int next_y = candidate.second.second;

        current_board[next_x][next_y] = move_count + 1;

        if (solveKnightTour(current_board, next_x, next_y, move_count + 1)) {
            return true;
        }

        current_board[next_x][next_y] = 0; // BACKTRACK
    }

    return false;
}

// =========================================================================
// Public Member Function Definitions (matching declarations in .h)

// Public method to start the tour
bool TheKnightsTour::runTour(int start_x, int start_y) {
    if (start_x < 0 || start_x >= N || start_y < 0 || start_y >= N) {
        std::cerr << "Error: Starting coordinates (" << start_x << ", " << start_y << ") are out of bounds.\n";
        return false;
    }

    board[start_x][start_y] = 1; // Mark starting square as the first move (1)

    bool found = solveKnightTour(board, start_x, start_y, 1);

    if (found) {
        std::cout << "Knight's Tour found!\n";
        // The previous version called printBoard() here, which is fine
    } else {
        std::cout << "No Knight's Tour found from (" << start_x << ", " << start_y << ").\n";
    }
    return found;
}

// Public method to print the board
void TheKnightsTour::printBoard() const {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            std::cout << (board[i][j] < 10 ? "  " : " ") << board[i][j];
        }
        std::cout << std::endl;
    }
}

// Definition for getBoard() - declared in .h but missing in your .cpp
const std::vector<std::vector<int>>& TheKnightsTour::getBoard() const {
    return board;
}