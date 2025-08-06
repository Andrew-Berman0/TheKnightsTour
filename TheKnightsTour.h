#ifndef THEKNIGHTS_TOUR_H
#define THEKNIGHTS_TOUR_H

#include <vector>  // For std::vector
#include <utility> // For std::pair

// No need for iostream or algorithm here, as their usage is in implementation.

class TheKnightsTour {
private:
    std::vector<std::vector<int>> board;
    int N;

    // Standard Knight's moves (const members must be initialized in constructor's initializer list)
    const int x_moves[8];
    const int y_moves[8];

    // Private helper functions - declared here because they are part of the class's interface
    bool isValidMove(const std::vector<std::vector<int>>& current_board, int x, int y) const;
    int countWarnsdorffMoves(const std::vector<std::vector<int>>& current_board, int x_coord, int y_coord) const;
    std::vector<std::pair<int, std::pair<int, int>>> getSortedNextMoves(
        const std::vector<std::vector<int>>& current_board, int x_coord, int y_coord) const;

    // The core recursive function
    bool solveKnightTour(std::vector<std::vector<int>>& current_board, int x, int y, int move_count);

public:
    // Public Constructor - will now include initialization for x_moves and y_moves
    TheKnightsTour(int board_size);

    // Public API to run the tour
    bool runTour(int start_x, int start_y);

    // Public API to get the final board state
    // You declared this in .h, but it's not in your .cpp yet. I'll add a placeholder for it.
    const std::vector<std::vector<int>>& getBoard() const;

    // Public API to print the board (useful for debugging/output)
    void printBoard() const;
};

#endif // THEKNIGHTS_TOUR_H