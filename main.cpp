#include <array>
#include <algorithm>
#include <random>
#include <iostream>


int current_row = 1;
int current_column = 1;

int difficulty_easy = 27;
int difficulty_meduim = 41;
int difficulty_hard = 53;

int board [9][9]; /*x first than y*/


int get_random_number() {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> dist(1, 9);
    return dist(gen);
}


bool check_row(int number, int row) {
    for (int i = 0; i < 9; i++) {
        if (number == board[row][i]) {
            return false;
        }
    }
    return true;
}

bool check_column(int number, int column) {
    for (int i = 0; i < 9; i++) {
        if (number == board[i][column]) {
            return false;
        }
    }
    return true;

    
}

bool check_block(int number, int row, int column) {

    int box_row = row - row % 3;
    int box_column = column - column % 3;

    for (int r = 0; r < 3; r++){
        for (int c = 0; c < 3; c++) {
            if (board[box_row + r][box_column + c] == number) {
                return false;
            }
        }
    }

    return true;
    
}


void write_board() {

    for (int r = 0; r < 9; r++) {

        for (int c = 0; c < 9; c++) {
            
            int rand_num = get_random_number();
            bool got_num = false;


            while (got_num == false) {
                rand_num = get_random_number();
                got_num = check_column(rand_num, c);
                got_num = check_row(rand_num, r);
            }
            
            board[r][c] = rand_num;

        }
    }
}



void print_board() {
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {

            if (board[r][c] == 0) {
                std::cout << " " << "  ";
            }
            else {
                std::cout << board[c][r] << "  ";
            }
            
            if ((c + 1) % 3 == 0 && c != 8) {
                std::cout << "|  ";
            }
        }
        std::cout << '\n';
        if ((r + 1) % 3 == 0 && r != 8){
            std::cout << "--------------------------------" << '\n';
        }
        
    }
}

void delete_board_numbers(int value) {
    if (value == 1) {
        value = difficulty_easy;
    }
    else if (value == 2) {
        value = difficulty_meduim;
    }
    else if (value == 3) {
        value = difficulty_hard;
    }
    else {
        value = difficulty_easy;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> dist(0, 8);
    int deleted = 0;

    while (deleted < value) {
        int r = dist(gen);
        int c = dist(gen);

        if (board[r][c] == 0) {
            continue;
        }

        board[r][c] = 0;
        deleted++;
    }

  

}


int main() {
    /*choose difficultly level*/
    std::cout << "Choose your Difficulty level" << '\n';
    std::cout << "enter 1, 2 or 3" << '\n';
    std::cout << "1 for easy" << '\n';
    std::cout << "2 for meduim" << '\n';
    std::cout << "3 for hard" << '\n';
    int difficulty_level;
    std::cin >> difficulty_level;


    write_board();
    delete_board_numbers(difficulty_level);
    print_board();

    int n;
    std::cin >> n;
    
}