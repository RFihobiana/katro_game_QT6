#include "gameengine.h"
#include <QMessageBox>

GameEngine::GameEngine(QObject *parent) : QObject(parent)
{
    playerNames[0]="joueur 1";
    playerNames[1]="joueur 2";
    initializeGame();
}

void GameEngine::initializeGame()
{
    boards.resize(2);
    for(auto& board : boards) {
        board.resize(2);
        for(auto& row : board) {
            row.fill(2, 8);
        }
    }
    currentPlayer = 0;
}

bool GameEngine::playTurn(int playerIndex, int row, int col)
{
    if(playerIndex != currentPlayer) return false;
    if(boards[playerIndex][row][col] < 1) return false;
    int seeds = boards[playerIndex][row][col];
    boards[playerIndex][row][col] = 0;

    int currentPlayerTemp = playerIndex;
    int currentRow = row;
    int currentCol = col;

    while(seeds > 0) {
        // Déterminer la case suivante
        currentCol++;

        if(currentCol >= 8) {
            currentCol = 0;
            currentRow = (currentRow + 1) % 2;

            /* if(currentRow == row && currentCol == col) {
                currentPlayerTemp = (currentPlayerTemp + 1) % 2;
            } */
        }

        boards[currentPlayerTemp][currentRow][currentCol]++;

        seeds--;

        if(boards[currentPlayerTemp][currentRow][currentCol]==1 && seeds==0){
            currentPlayerTemp = (currentPlayerTemp + 1) % 2;
            break;
        }

        if(seeds == 0) {
            if(boards[currentPlayerTemp][currentRow][currentCol] > 1) {
                seeds = boards[currentPlayerTemp][currentRow][currentCol];
                boards[currentPlayerTemp][currentRow][currentCol] = 0;

                if(currentPlayerTemp==0){

                    if(currentRow==1){
                        if(currentPlayerTemp == playerIndex){
                            int opponent = (playerIndex + 1)%2;
                            int opponentRow = (currentRow + 1)%2;
                            int opponentSeeds = boards[opponent][opponentRow][currentCol];
                            if(opponentSeeds > 0) {
                                seeds += opponentSeeds;
                                boards[opponent][opponentRow][currentCol] = 0;
                            }
                            int penetrable = 0;

                        }

                    }

                }
                if(currentPlayerTemp==1){

                    if(currentRow==0){
                        if(currentPlayerTemp == playerIndex){
                            int opponent = (playerIndex + 1)%2;
                            int opponentRow = (currentRow + 1)%2;
                            int opponentSeeds = boards[opponent][opponentRow][currentCol];
                            if(opponentSeeds > 0) {
                                seeds += opponentSeeds;
                                boards[opponent][opponentRow][currentCol] = 0;
                            }
                        }

                    }

                }
            }
        }
    }

    // Vérifier si le jeu est terminé
    bool gameOvervar = false;
    for(int p = 0; p < 2; ++p) {
        bool allEmpty = true;
        for(const auto& row : boards[p]) {
            for(int val : row) {
                if(val > 0) {
                    allEmpty = false;
                    break;
                }
            }
            if(!allEmpty) break;
        }
        if(allEmpty) {
            gameOvervar = true;
            emit gameOver((p + 1) % 2); // L'autre joueur gagne
            break;
        }
    }

    if(!gameOvervar) {
        currentPlayer = (currentPlayer + 1) % 2;
        emit boardChanged();
    }

    return true;
}
void GameEngine::setPlayerNames(const QString& player1 , const QString& player2){
    playerNames[0]=player1;
    playerNames[1]=player2;
}
int GameEngine::getCurrentPlayer() const {
    return currentPlayer;
}
int GameEngine::getCellValue(int playerIndex,int row , int col) const {
    if(playerIndex < 0 || playerIndex >= boards.size() || row<0 || row >= boards[playerIndex].size()){
        return 0;
    }
    return boards[playerIndex][row][col];
}
QString GameEngine::getPlayerName(int index) const {
    if(index >= 0 && index < 2){
        return playerNames[index];
    }
    return "Joueur Invalide";
}
