#include <bits/stdc++.h>
using namespace std;

const int b_sz = 3;
const int inf = 110;

bool play = true, clear = true;
char state[b_sz][b_sz];

//Clear Screen in any operational system
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//Output current game state
void curState() {
    cout << "Current board:\n" << flush; 
    for (int i = 0; i < b_sz; i++) {
        for (int j = 0; j < b_sz; j++) {
            if(state[i][j] == '\0' || clear) state[i][j] = '#';
            cout << state[i][j] << ' ' << flush;
        }
        cout << '\n' << flush;
    }
}

//Input user move, handle and update the game state
void userMove() {
    curState();

    bool valid = false;
    int a, b; 
    while(!valid) {
        cout << "Please give the coordinate (Column, Line) where you want to place\n" << flush;
        cout << "Give it separeted by space like: '1 3' reffering to the column and line respectively.\n" << flush;
        cin >> b >> a;
        a--; b--;
        if(state[a][b] == '#') valid = true;
        else {
            clearScreen();
            cout << "Invalid position!\n" << flush;
            curState();
        } 
    }
    state[a][b] = 'O';
    clearScreen();
}

int checkState(char state[b_sz][b_sz]) {
    bool foundPosition = false, win = false, userWin = false;
    //mantain the last value in each column/line to check if the bot win
    vector<pair<char, bool>> column(b_sz, {'.', true}), line(b_sz, {'.', true});
    for (int i = 0; i < b_sz; i++) {
        for (int j = 0; j < b_sz; j++) {
            if(state[i][j] == '#') {
                foundPosition = true;
                line[i].second = false; column[j].second = false;
                continue;
            }
            
            if(line[i].second) {
                if(line[i].first == '.') line[i].first = state[i][j];
                else if(line[i].first != state[i][j]) line[i].second = false;
            } 
            if(column[j].second) {
                if(column[j].first == '.') column[j].first = state[i][j];
                else if(column[j].first != state[i][j]) column[j].second = false;
            }
        }   
    }
    
    
    //diag1 check
    char last1 = '.', last2 = '.';
    bool checkDiag1 = true, checkDiag2 = true;
    for (int i = 0; i < b_sz; i++) {
        if((state[i][i] != last1 && last1 != '.') || state[i][i] == '#') checkDiag1 = false;
        last1 = state[i][i];
        
        if((state[i][b_sz - i - 1] != last2 && last2 != '.') || state[i][b_sz - i - 1] == '#') checkDiag2 = false;
        last2 = state[i][b_sz - i - 1];

        //check if column i or line i is true
        if(column[i].second) {
            if(column[i].first == 'O') userWin = true;
            else if(column[i].first == 'X') win = true;
        } 
        if(line[i].second) {
            if(line[i].first == 'O') userWin = true;
            else if(line[i].first == 'X') win = true;
        }
    }
    
    if(checkDiag1) {
        if(last1 == 'O') userWin = true;
        else win = true;
    }
    if(checkDiag2) {
        if(last2 == 'O') userWin = true;
        else win = true;
    }
    
    if(userWin) return -1;
    if(win) return 1;
    if(!win && !userWin && !foundPosition) return 0;
    return 2;
}

int minimax(bool turn, char state[b_sz][b_sz], int alpha, int beta) {
    int cur = checkState(state);
    if(cur != 2) return cur;

    int eval;
    if(turn) {
        eval = -inf;
        for (int i = 0; i < b_sz; i++) {
            for (int j = 0; j < b_sz; j++) {
                if(state[i][j] != '#') continue;
                state[i][j] = 'X';
                eval = max(eval, minimax(!turn, state, alpha, beta));
                state[i][j] = '#';
                alpha = max(alpha, eval);
                if(beta <= alpha) return eval;
            }
        }
    } else {
        eval = inf;
        for (int i = 0; i < b_sz; i++) {
            for (int j = 0; j < b_sz; j++) {
                if(state[i][j] != '#') continue;
                state[i][j] = 'O';
                eval = min(eval, minimax(!turn, state, alpha, beta));
                state[i][j] = '#';

                beta = min(beta, eval);
                if(beta <= alpha) return eval;
            }
        }
    }
    return eval;
}

void game() {
    curState(); clear = false;
    cout << "YOU ARE PLAYING WITH 'O' AND COMPUTER WITH 'X'\n" << flush;
    cout << "The board is 1-indexed, it means that the upper left position reffers to (1, 1), and so on.\n\n" << flush;
    
    cout << "Wanna play first? (Yes(default)/No)\n" << flush;
    bool turn = true;
    string s; cin >> s;
    clearScreen();
    
    if(s != "No") userMove();
    
    bool finished = false;
    int cnt = 0;
    while(!finished) {  
        if(!turn) {
            turn = !turn;
            userMove();
            continue;
        }
        //Consider all possible moves in the current state, 
        //for each, use backtracking to calculate the maximum lost and finaly choose the one which has the minimum 
        int best = -1, posX = -1, posY = -1;
        for (int i = 0; i < b_sz; i++) {
            for (int j = 0; j < b_sz; j++) {
                if(state[i][j] != '#') continue;
                if(posX == -1) {
                    posX = i; posY = j;
                }
                state[i][j] = 'X';
                int finalState = checkState(state);
                int evaluate = (finalState == 2 ? minimax(!turn, state, -inf, inf) : finalState);
                if(evaluate > best) {
                    posX = i; posY = j;
                    best = evaluate;  
                }
                state[i][j] = '#';
            }
        }
        state[posX][posY] = 'X';
        
        int finalState = checkState(state);
        if(finalState != 2) {
            curState();
            if(finalState == 1) cout << "You Lost!\n" << flush;
            else if(finalState == 0) cout << "Draw!\n" << flush;
            else cout << "You Won!\n" << flush; // i wish you don't see this in your game hehe
            finished = true;
        }
        cnt++;
        turn = !turn;
    }
    
    cout << "Try again? (Yes / No)" << flush;
    cin >> s;
    if(s != "Yes") play = false;
}

int32_t main() {
    ios_base::sync_with_stdio(false); cin.tie(0);
    if(b_sz >= 15) {
        cout << "Board can't be too large! (b_sz < 15)\n" << flush;
        return 0;
    }

    bool a = false;
    while(play) {
        clearScreen();
        clear = true;
        game();
    }

    return 0;
}
