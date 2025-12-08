#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void combination(size_t i,
    std::string& in,
    std::string& floating,
    const std::map<std::string, bool>& dict,
    std::set<std::string>& words);



// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    std::map<std::string, bool> hashDict;
    for(const std::string& word : dict){
      hashDict[word] = true;
    }
    std::string word = in;
    std::string letters = floating;
    std::set<std::string> possibleWords;
    combination(0, word, letters, hashDict, possibleWords);
    return possibleWords;
}

// Define any helper functions here

void combination(size_t i,
    std::string& in,
    std::string& floating,
    const std::map<std::string, bool>& dict,
    std::set<std::string>& words){
    if(i == in.size()){
      if(floating.empty() && dict.find(in) != dict.end()){
        words.insert(in);
      }
      return;
    }

    int blanks = 0;
    for(int k = i; k < in.size(); k++){
      if(in[k] == '-'){
        blanks++;
      }
    }
    if(floating.size() > blanks){
      return;
    }
    
    if(in[i] != '-'){
      combination(i + 1, in, floating, dict, words);
      return;
    }

    for(size_t j = 0; j < floating.size(); j++){
      char c = floating[j];

      in[i] = c;
      floating.erase(j, 1);
      combination(i + 1, in, floating, dict, words);

      floating.insert(j, 1, c);
      in[i] = '-';
    }

    for(char alpha = 'a'; alpha <= 'z'; ++alpha){
      if(floating.find(alpha) == std::string::npos){
        in[i] = alpha;
        combination(i + 1, in, floating, dict, words);
        in[i] = '-';
      }
    }
}