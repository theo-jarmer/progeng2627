#include <iostream>
#include <string>
#include <vector>

void add_to_solutionGrid(  //This function takes the location and string of word that has been found and puts it in the solution grid by replacing the #s in those locations
    const std::string& solution,
    std::vector<std::string>& solutionGrid,
    const int& solutionIndex, //index of last letter of solution in grid
    const bool& isRow,
    const int& columnOrRowIndex
){
    int word_length = solution.size();
    int startIndex = solutionIndex - word_length+1; //calculating actual starting position in grid
    if(isRow){
        for(int i =startIndex;i<=solutionIndex;i++){
            solutionGrid[columnOrRowIndex][i]=solution[i-startIndex];
        }
    }
    else{
        for(int i =startIndex;i<=solutionIndex;i++){
            solutionGrid[i][columnOrRowIndex]=solution[i-startIndex];
        }
    }
}

void check_string(
    const std::string& thisString, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& solutionGrid,
    const bool& isRow,
    const int& columnOrRowIndex
){
    int string_length = thisString.size(); 
    int n_words = words.size();
    for(int i=0; i<n_words; i++){ //loops through each word
        int word_length = words[i].size();
        int correct_letters = 0;
        for(int j=0; j<string_length ;j++){ //loops through each letter in the string
            if(words[i][correct_letters] == thisString[j]){  //checks if letter matches letter in word
                correct_letters++;
                if(correct_letters == word_length){ //if we have found continuous string of correct letters same size of the word then we know that word exists in the larger string so it is a solution
                    solution.push_back(words[i]);
                    add_to_solutionGrid(words[i],solutionGrid,j,isRow,columnOrRowIndex);
                    correct_letters = 0;
                }
            }
            else{
                j = j - correct_letters; //goes back to the letter after the first letter to catch cases like "apapple"
                correct_letters = 0; //resets correct letters if letter is not matching in case a couple initial letters match but then one doesnt match
            }
        }
    } 
}

void check_columns(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& solutionGrid
){
    int n_columns = grid[0].size();
    int n_rows = grid.size();
    for(int i=0; i<n_columns; i++){ //loops through each column
        std::string thisString;
        thisString.clear();
        for(int j=0; j<n_rows; j++){  //loops through the rows in the matrix to create a string of the column
            thisString.push_back(grid[j][i]);
        }
        check_string(thisString,words,solution,solutionGrid,false,i); //checks column as a string
    } 
}

void check_rows(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& solutionGrid
){
    int n_rows = grid.size();
    for(int i=0; i<n_rows;i++){  //loops through each row
        check_string(grid[i],words,solution,solutionGrid,true,i); //checks row as a string
    } 
}

void get_not_found( 
    const std::vector<std::string>& words,
    const std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    not_found.clear();
    int n_words = words.size();
    int n_solutions = solution.size();
    for(int i = 0; i<n_words; i++){ //loops through search words
        bool found = false;
        for(int j = 0; j <n_solutions; j++){ //loops through solutions to check if word has been found
            if(solution[j]==words[i]){
                found = true;
            }
        }
        if (!found){
            not_found.push_back(words[i]); //if the word is not a solution add it to not_found
        }
    }
}

void makeGrid(std::vector<std::string>& solutionGrid,const std::vector<std::string>& grid){
    solutionGrid.clear();
    int n_rows = grid.size();
    int n_columns = grid[0].size();
    std::string row;
    for(int j = 0;j<n_columns;j++){ //loops through columns
        row += "#";
    }
    for(int i = 0;i<n_rows;i++){ //loops through rows
        solutionGrid.push_back(row);
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solutionGrid,
    std::vector<std::string>& not_found
){
    makeGrid(solutionGrid,grid); //cals function which fills out solutionGrid with #s
    std::vector<std::string> solution; //creates vector with list of found words
    check_rows(grid,words,solution,solutionGrid); //checks rows for words
    check_columns(grid,words,solution,solutionGrid); //checks columns for words
    get_not_found(words,solution,not_found); //creates vector of not found words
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