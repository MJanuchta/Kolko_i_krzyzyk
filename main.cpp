#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include "Board.hpp"
#include "AIPlayer.hpp"

using namespace std;

void drawGame(sf::RenderWindow& window, const Board& board, int cellSize) {
    window.clear(sf::Color(30, 30, 30)); 

    int n = board.getSize();

    for (int i = 1; i < n; ++i) {
        sf::RectangleShape hLine(sf::Vector2f(n * cellSize, 4.f));
        hLine.setPosition(0, i * cellSize - 2.f);
        hLine.setFillColor(sf::Color(100, 100, 100));
        window.draw(hLine);

        sf::RectangleShape vLine(sf::Vector2f(4.f, n * cellSize));
        vLine.setPosition(i * cellSize - 2.f, 0);
        vLine.setFillColor(sf::Color(100, 100, 100));
        window.draw(vLine);
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            char cell = board.getCell(i, j);
            if (cell == 'O') {
                float radius = cellSize * 0.35f;
                sf::CircleShape circle(radius);
                circle.setFillColor(sf::Color::Transparent);
                circle.setOutlineThickness(6.f);
                circle.setOutlineColor(sf::Color::Cyan);
                circle.setPosition(j * cellSize + cellSize / 2.f - radius, i * cellSize + cellSize / 2.f - radius);
                window.draw(circle);
            }
            else if (cell == 'X') {
                sf::RectangleShape line1(sf::Vector2f(cellSize * 0.7f, 6.f));
                line1.setFillColor(sf::Color::Red);
                line1.setOrigin(line1.getSize().x / 2, line1.getSize().y / 2);
                line1.setPosition(j * cellSize + cellSize / 2.f, i * cellSize + cellSize / 2.f);
                line1.setRotation(45.f);

                sf::RectangleShape line2 = line1;
                line2.setRotation(-45.f);

                window.draw(line1);
                window.draw(line2);
            }
        }
    }
}

int main() {
    int n, m;
    cout << "--- KOLKO I KRZYZYK (Wersja Graficzna) ---\n";
    cout << "Podaj rozmiar planszy (N): ";
    cin >> n;
    cout << "Podaj ilosc znakow do wygranej (M): ";
    cin >> m;

    int aiDepth = (n == 3) ? 9 : ((n == 4) ? 5 : 4);
    Board board(n, m);
    AIPlayer ai('O', aiDepth);

    cout << "\nLosowanie gracza zaczynajacego...\n";
    this_thread::sleep_for(chrono::seconds(1));

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(0, 1);
    char currentPlayer = (distrib(gen) == 0) ? 'X' : 'O';

    if (currentPlayer == 'X') cout << "-> ZACZYNASZ TY (X)!\n";
    else cout << "-> ZACZYNA BOT (O)!\n";

    cout << "Otwieram okno gry...\n";
    this_thread::sleep_for(chrono::seconds(2));

    int windowSize = 600; 
    int cellSize = windowSize / n; 

    sf::RenderWindow window(sf::VideoMode(windowSize, windowSize), "Kolko i Krzyzyk vs AI");
    window.setFramerateLimit(60);

    bool gameOver = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (!gameOver && currentPlayer == 'X' && event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    int col = event.mouseButton.x / cellSize;
                    int row = event.mouseButton.y / cellSize;

                    if (board.makeMove(row, col, currentPlayer)) {
                        drawGame(window, board, cellSize);
                        window.display();

                        if (board.checkWin(currentPlayer)) {
                            cout << "\n*** KONIEC GRY - WYGRALES! ***\n";
                            gameOver = true;
                        }
                        else if (board.isFull()) {
                            cout << "\n*** KONIEC GRY - REMIS! ***\n";
                            gameOver = true;
                        }
                        else {
                            currentPlayer = 'O'; 
                        }
                    }
                }
            }
        }

        if (!gameOver && currentPlayer == 'O') {
            drawGame(window, board, cellSize);
            window.display();

            pair<int, int> bestMove = ai.getBestMove(board);
            board.makeMove(bestMove.first, bestMove.second, currentPlayer);

            if (board.checkWin(currentPlayer)) {
                cout << "\n*** KONIEC GRY - BOT WYGRAL! ***\n";
                gameOver = true;
            }
            else if (board.isFull()) {
                cout << "\n*** KONIEC GRY - REMIS! ***\n";
                gameOver = true;
            }
            else {
                currentPlayer = 'X';
            }
        }

        drawGame(window, board, cellSize);
        window.display();
    }

    return 0;
}