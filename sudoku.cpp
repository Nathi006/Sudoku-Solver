#include <iostream>
#include <vector>
#include <stack>
#include <utility>



//sudoku project 2024
//this is for the 16 x 16 sudoku problem

using namespace std;

int n = 16; //size of the n x n sudoku

//initialize a stack 

stack<pair<int, int>>coordinates; //stores the coordinates of the grid
vector<char>values = {'1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};

// create a function that checks the validity of the rows
bool check_row(vector<vector<char>>m, int row, char value){ //row - the desired row & value checks if the value is valid
    for (int i = 0; i < n; ++i){
            if (m[row][i] == value){ //checks if a value is being repeated in that row
                return false;
            }
    }
    return true;
}
// create a function that checks the validity of the columns
bool check_cols(vector<vector<char>>m, int col, char value){ //cols - the desired column & value checks i fthe value is valid
    for (int i = 0; i < n; ++i){
        if (m[i][col] == value){ //checks if a value is being repeated in that col
            return false;
        }
    }
    return true;
}

//create a function that checks the subgrids
bool check_subG(vector<vector<char>>sudoku,int row, int col, char value){
    //we want to access the top left positions in the subgrids
    int topL_row = (row/4)*4; //gets the position of the row of the top left index of the subgrid
    int topL_col = (col/4)*4; //gets the position of the col of the left index of the subgrid

    for (int i = topL_row ; i < topL_row+4; ++i){
        for(int j = topL_col; j < topL_col+4; ++j){
            if (sudoku[i][j] == value){
                return false;
            }
        }

    }
    return true;
}

//create a function that simultaneously checks all 3 function-might decrease efficiency
bool checking(vector<vector<char>>m,int row, int col, char value){
    return (check_row(m, row, value) && check_cols(m, col, value) && check_subG(m, row, col, value)); 
}

//counts the no. of empty spaces in a subgrid
int countEmpty(vector<vector<char>>grid, int row, int col){
    //iterates through the subgrid

    int count =0;
    for (int i =0; i < 4; ++i){
        for (int j = 0; j <4; ++j){
            if (grid[i+row][j+col]==0){
                count++;
            }
        }
    }
    return count;
}



//returns true if all the values are true


/* so far we have made functions that check for the validity of the state of our sudoku grid 
-now we need to implement ones that now solve for all configuratoions of the n x n sudoku grid*/

bool Solve(vector<vector<char>> &sudoku){//pass the vector  by reference
    //i wanted to iterate through the rows and columns but instead i can iterate through the 3x3 subGrids

    
    for (int subRow = 0; subRow < n; subRow = subRow+4){ // goes through each row in the 3x3 subgrid
        for (int subCol = 0; subCol < n; subCol = subCol+4){ // goes through each column in the 3x3 subgrid
            // Iterate through each cell within the current 3x3 subgrid

            for (int row =0; row < 4; ++row){
                for (int col =0; col < 4; ++col){
                    if (sudoku[row+subRow][col+subCol] == '0'){  //if there is an empty row/col in the cell
                        for(char val : values){
                                if (checking(sudoku, row+subRow, col+subCol, val)){ //if the value is valid 
                                    sudoku[row+subRow][col+subCol] = val;
                                    //call the funtion again -(recursion) implement a base case
                                    //recursively attempt to solve the rest of the grid
                                    if(Solve(sudoku)){
                                        return true;
                                    }

                                    //if it fails , backtrack and reset the cell
                                    sudoku[row+subRow][col+subCol] = 0; //reset back to zero
                                }
                        }
                        return false;
                    }
                }
            }
        }
    }
    //if there is no empty cell then the puzzle is solved
    return true;
}

void print(vector<vector<char>>sudoku){
    for (int row =0; row< n; row++){
        for(int col=0; col<n; col++){
            if (col != n-1){
                cout << sudoku[row][col] << " ";
            }
            else{
                cout << sudoku[row][col];
            }
        }
        cout << endl;
    }         
}

int main(){
        // Sample 9x9 Sudoku grid (0 represents empty cells)
vector<vector<char>> sudoku(16, vector<char>(16));
    sudoku = {
        {'C', '0', '8', '9', '0', '6', 'F', '0', '4', '0', '0', 'B', 'E', '0', 'D', '1'},
        {'0', '0', '5', '0', '0', '8', '0', '0', '0', 'D', '0', 'G', 'B', '0', '0', '3'},
        {'B', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '5', '4', '8', '0', '0'},
        {'0', '0', '6', '0', '0', '0', 'A', 'G', '0', '0', '0', '0', '0', '0', '0', '9'},
        {'0', '5', '0', '0', 'C', '9', '0', '0', '0', 'F', '0', '8', 'A', '4', '0', '0'},
        {'0', '0', 'F', '4', '8', 'D', '0', '0', '0', '0', 'G', 'E', 'C', '0', '0', '5'},
        {'A', 'G', '0', '8', '0', '0', '6', 'E', '0', '4', '0', '0', '0', '0', '9', '0'},
        {'6', '0', '0', 'E', '0', 'G', '4', '0', '3', '5', 'B', '9', 'D', '0', '1', '0'},
        {'0', '9', '0', '0', '0', '0', '0', '0', 'C', '0', '0', '0', '0', '1', 'E', '6'},
        {'0', '0', 'E', '0', '0', '0', '0', '0', '0', '9', '0', '0', 'G', '0', 'F', '0'},
        {'0', '0', 'B', '0', 'A', '0', 'G', '0', '0', '7', '8', '0', '0', '0', 'C', 'D'},
        {'0', '0', '0', 'D', '0', 'B', 'C', '0', '0', '0', '0', 'F', '8', '3', '5', '0'},
        {'8', 'B', '0', 'A', '0', 'C', '2', '0', '0', '0', '6', '0', '0', '7', '4', '0'},
        {'E', '0', 'D', 'F', 'G', '0', '8', '0', 'B', '0', '0', '0', '0', '9', '0', '0'},
        {'0', '0', '0', '0', 'F', '0', 'B', '0', '0', 'E', '0', '0', '6', '0', '0', '0'},
        {'0', '7', '4', '6', '1', 'A', 'D', '0', '0', 'C', '0', '0', 'F', '0', '0', '0'}
    };


/*for (int i=0; i < n; i++){
    for(int j=0; j < n; j++){
        cin >> sudoku[i][j];
    }
}*/
    if (Solve(sudoku)){
    print(sudoku);
    }
    else{
        cout << "No Solution" << endl;
    }

    return 0;

}
