/*
The idea of the task is to get in input a grid of letters and a list of words, look for the words in the grid horizontally (left to right) and vertically (top to bottom) and output a solution (more details on this in the example below) and a list of words that haven't been found.

To be clear, "input" and "output" are general conceptual terms, "input" doesn't always mean "read from the user" and output doesn't always mean "print on the screen". For example often functions do not print and the output is what is returned by the function. See also the example of main below.

In the case of our function find_words (see declaration below), the function does not print and does not have a return. It has input parameters and output parameters. The implementation must be based on this function and everything about this function declaration must be kept exactly as it is:


void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
You can (and should) of course also define and use other functions.

Here is an example of main testing the function on one instance which also shows what is the format of the expected input and output of the function:


Please note that it is possible that rows or columns of grid contain more than one of the entries in words. For example:


    std::vector<std::string> grid = {
        "zapplexyzwxbotyz"
    };

    std::vector<std::string> words = {"bot", "apple"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#####bot##"
    };

*/

#include <iostream>
#include <string>
#include <vector>

std::string extract_col(const std::vector<std::string>& grid, int col){
    std::string s;
    for(int row = 0; row < grid.size(); row++){
        s.push_back(grid[row][col]);
    }
    return s;
}


int find_word_in_cols(const std::vector<std::string>& grid, std::string word, int& col_out){
        for(int col = 0; col < grid[0].size(); col++){
            //int word_idx = find_substring(words[i], grid[row]); /// this happens to exist!
            // option 1
            // option 2
            int word_idx = extract_col(grid, col).find(word);
            if(word_idx != std::string::npos){
                col_out = col;
                return word_idx;
            }
            
        }
       
        return -1;
        
}

int find_word_in_rows(const std::vector<std::string>& grid, std::string word, int& row_out){
        for(int row = 0; row < grid.size(); row++){
            //int word_idx = find_substring(words[i], grid[row]); /// this happens to exist!
            // option 1
            // option 2
            int word_idx = grid[row].find(word);
            if(word_idx != std::string::npos){
                row_out = row;
                return word_idx;
            }
            
        }
       
        return -1;
        
}



void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    
    // prepare solution as a matrix of #

    for(int i = 0; i < words.size(); i++){
        int coord;
        int word_idx = find_word_in_rows(grid, words[i], coord);
        if(word_idx == -1){
            word_idx = find_word_in_cols(grid, words[i]);
        }
        else{
            add_word_to_row(words[i], coord, solution);
        }
// apple allow weappleasallow
        if(word_idx == -1){
            not_found.push_back(words[i]);
        }
        else{
            add_word_to_col(words[i], coord, solution);
        }
    }


}


int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}
