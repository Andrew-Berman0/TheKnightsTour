// main.cpp

#include <QApplication>   // Required for QCoreApplication and QApplication
#include <QMainWindow>    // For the main application window
#include <QVBoxLayout>    // For arranging widgets vertically
#include <QWidget>        // For the central widget and general widget handling
#include <chrono>
#include <thread>
#include "BoardWidget.h"  // Your custom board visualization widget
#include "TheKnightsTour.h" // Your solver logic (assuming this is how it's named)

int main(int argc, char *argv[]) {
    // 1. Create the QApplication instance. This must be done first.
    QApplication app(argc, argv);

    // --- Configuration for your Knight's Tour (you can make these dynamic later) ---
    int boardSize = 20; // Example: 8x8 board
    int startX = 0;    // Example: starting X coordinate
    int startY = 0;    // Example: starting Y coordinate
    int timeMult = 1000;

    // 2. Create your main application window.
    QMainWindow mainWindow;
    mainWindow.setWindowTitle("Knight's Tour Visualizer"); // Set the window title
    mainWindow.setStyleSheet("QMainWindow { background-color: white; }");

    // 3. Create an instance of your custom BoardWidget.
    //    We pass &mainWindow as the parent, which handles memory management.
    BoardWidget *boardWidget = new BoardWidget(boardSize, &mainWindow);

    // 4. Create a central widget and a layout for the main window.
    //    QMainWindow needs a central widget. We use a basic QWidget
    //    and then apply a layout to it to hold our BoardWidget.
    QWidget *centralWidget = new QWidget(&mainWindow); // Central widget for QMainWindow
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget); // Layout for the central widget

    // 5. Add your BoardWidget to the layout.
    mainLayout->addWidget(boardWidget);

    // Optional: Add other widgets here if you want buttons, labels, etc.
    // For example, if you had a QPushButton:
    // QPushButton *startButton = new QPushButton("Start Tour", centralWidget);
    // mainLayout->addWidget(startButton);

    // 6. Set the central widget for the main window.
    mainWindow.setCentralWidget(centralWidget);
    mainWindow.show();

    app.processEvents();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // 7. Perform the Knight's Tour calculation (using your existing solver logic)
    TheKnightsTour tour(boardSize);
    if (tour.runTour(startX, startY)) {
        std::vector<std::vector<int>> solvedBoard = tour.getBoard();
        std::vector<std::vector<int>> currentNewBoard;
        currentNewBoard.resize(boardSize, std::vector<int>(boardSize, 0));
        boardWidget->updateBoard(solvedBoard); // Make sure this is called once to populate m_board

        boardWidget->clearPath();

        for (int step = 1; step <= boardSize * boardSize; step++) {
            bool foundCurrentStep = false;
            for (int i = 0; i < boardSize; i++) {
                for (int j = 0; j < boardSize; j++) {
                    if (solvedBoard[i][j] == step) {
                        foundCurrentStep = true;
                        boardWidget->addPathPoint(i, j);
                        currentNewBoard[i][j] = step;
                        boardWidget->setKnightPosition(i, j);
                        break;
                    }

                }
                if (foundCurrentStep) {break;}
            }

            boardWidget->updateBoard(currentNewBoard);

            std::this_thread::sleep_for(std::chrono::milliseconds(100 / timeMult));
            app.processEvents();

        }


    } else {
        // Handle case where no tour is found (e.g., display a message)
        qDebug() << "No Knight's Tour found for the given parameters.";
    }

    // 9. Show the main window.
    // 10. Start the application's event loop.
    //     This line passes control to Qt, which then handles all events
    //     (like drawing, user input, etc.) until the application exits.
    return app.exec();
}