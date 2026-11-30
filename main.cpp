///  @brief CS 141 Project - Word Search - Skeleton
///  @author [Zaid Asif]
///  @date [09/27/2026]
///  CS 141 Fall 2026, Professor Koehler and Professor Gu

#include <algorithm>    // sort, invoked from ranges as ranges::sort(...)
#include <array>        // C++ array container
#include <fstream>      // input & output with file stream buffers
#include <iostream>     // input & output with character buffers (cin/cout)
#include <span>         // Needed for modern C++ container printing
#include <string>       
#include <string_view>  // Utilized to pass strings that should not change
#include <vector>       // C++ vector container

using namespace std;

// The puzzle will always have exactly 20 columns.
// constexpr is used here to fulfill a compile-time requirement for arrays.
constexpr int numCols = 20;

void readPuzzle(vector<array<char, numCols>>& puzzle, vector<string>& wordBank, 
    string_view filename);

void searchPuzzle(const vector<array<char, numCols>>& puzzle, const vector<string>& wordBank, 
    vector<string>& discovered);
    

void printElements(span<const string> v);

// TODO: Declare any helper functions you plan to use here.
// They may follow a similar parameter pattern to the searchPuzzle function but may not need
// all the arguments that the entire searchPuzzle function needs. However, they may need other
// information such as where to start looking from so you do not need to repeat all the logic of
// the primary searchPuzzle function.
bool checkDirection (const vector<array<char, numCols>>& puzzle,
 const string& word, int row, int col, int rowDirection, int colDirection);

int main()
{
    cout << "Welcome to the Word Search Project!" << endl;
    cout << "Enter the puzzle filename: " << endl;
    string filename;
    // TODO: acquire the filename from user input and open it for reading using an ifstream
    // TODO: grab the array row dimension and amount of words from the file
    // store them in local integer variables (e.g., initialRows, initialWords)
    // TODO: close the file (you will open it again later in readPuzzle)
    cin >> filename;
    ifstream inputFile(filename);
    int initialRows;
    int initialWords;
    inputFile>> initialRows;
    inputFile>> initialWords;
// COMMENTED OUT CODE IS FOR TESTING/FIXING BUGS
// cout << "Rows: " << initialRows <<endl;
//cout<< "Words: " << initialWords << endl;
    inputFile.close();
    // TODO: initialize the structures with the dimensions grabbed from the file
    //       HINT: use the vector class' resize member function
    vector<array<char, numCols>> puzzle; 
    
    vector<string> wordBank;  
    puzzle.resize(initialRows);
    wordBank.resize(initialWords);           
  
    // TODO: implement function (invoked here) to store the puzzle in our container
    readPuzzle(puzzle, wordBank, filename); 
// *COMMENTED OUT CODE IS DEBUG TESTING
//cout << "Puzzle:" << endl;
//for (int row = 0; row < puzzle.size(); ++row)
//  {
//        for (int col = 0; col < numCols; ++col)
//        {
//           cout << puzzle.at(row).at(col);
//       }
//        cout << endl;
//   }
//   cout << "Word1:" << wordBank.at(0) << endl;
//   cout << "Word 2: " << wordBank.at(1) << endl;
    // set up discovery vector
    vector<string> discovered;

// cout << "Words in word bank" << endl;
// for (const string& word : wordBank)
// {
//     cout << word << endl;
//  }

    // search for words from the word bank
    searchPuzzle(puzzle, wordBank, discovered);
    
    // sort the results using the modern ranges library
    ranges::sort(discovered);

    // Print sequence of discovered words
    printElements(discovered);

    return 0;
}

// TODO: implement the readPuzzle function using file IO 
// Hint: Remember to use .at() for all bounds-checked access instead of square brackets!
void readPuzzle(vector<array<char, numCols>>& puzzle, vector<string>& wordBank, 
    string_view filename)
{
    ifstream inputFile{string(filename)};
    int initialRows;
    int initialWords;

    inputFile >> initialRows;
    inputFile >> initialWords;
    for (int row =0; row < puzzle.size(); ++row)
    {
        for (int col = 0; col < numCols; ++col)
        {
            inputFile >> puzzle.at(row).at(col);
        }
    }
    for (int word = 0; word < wordBank.size(); ++word) 
    {
        inputFile >> wordBank.at(word);
    }
    inputFile.close();
}

// TODO: implement searchPuzzle and any helper functions you choose to create
void searchPuzzle(const vector<array<char, numCols>>& puzzle, const vector<string>& wordBank, 
    vector<string>& discovered)
{
    for (size_t wordIndex=0; wordIndex < wordBank.size(); ++wordIndex)
      {
        const string& word = wordBank.at(wordIndex);
    
        for( int row = 0; row < puzzle.size(); ++row)
        {
            for (int col = 0; col < numCols; ++col)
            {
                if(puzzle.at(row).at(col) == word.at(0))
                {
                    if (checkDirection(puzzle,word,row,col,-1,-1)||
                    checkDirection(puzzle,word,row,col, -1,0)||
                    checkDirection(puzzle,word,row,col, -1, 1)||
                    checkDirection(puzzle,word,row,col, 0,-1)||
                    checkDirection(puzzle,word,row,col, 0,1)||
                    checkDirection(puzzle,word,row,col, 1,-1)||
                    checkDirection(puzzle,word,row,col,1,0)||
                    checkDirection(puzzle,word,row,col,1,1))
                    {
                        discovered.push_back(word);
                    }

                }
            }
        }

    }
}
bool checkDirection( const vector<array<char, numCols>>& puzzle, const string& word,
 int row, int col, int rowDirection, int colDirection)
{
    for (int letter = 0; letter < word.size(); ++letter)
    {
        int currentRow = row + letter * rowDirection;
        int currentCol = col + letter * colDirection;

        if (currentRow < 0 || currentRow >= puzzle.size()||
        currentCol < 0 || currentCol >= numCols)
        {
            return false;
        }
        if (puzzle.at(currentRow).at(currentCol) != word.at(letter))
        {
            return false;
        }
    }

    return true;

}
// TODO: implement element by element printing
void printElements(span<const string> v)
{
    for(size_t index = 0; index <v.size(); ++index)
    {
        cout << v[index] << endl;
    }
}