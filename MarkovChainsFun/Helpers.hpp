#include <vector>
#include <string>

using namespace std;


// Primitive bu should work fine
inline vector<string> SplitWords(const string& text)
{
    vector<string> words;
    string word;

    bool inWord = false;

    for (char c : text) 
    {
        
        if (isalpha(c) || c == '\'' || c == '-') 
        {
            word += tolower(c);
            inWord = true;
        }
        
        else if (isdigit(c)) 
        {
            if (inWord) {
                words.push_back(word);
                word.clear();
            }
            word += c;
            inWord = true;
        }

        else if (isspace(c) || ispunct(c)) 
        {
            if (inWord) 
            {
                words.push_back(word);
                word.clear();
                inWord = false;
            }
        }
    }

    if (inWord && !word.empty()) 
    {
        words.push_back(word);
    }

    return words;
}

const vector<string> bootstrap =
{
    "compiling code is like waiting for coffee, except sometimes the machine explodes",
    "i tried to teach markov chains sarcasm, now it keeps generating my commit messages",
    "debugging is just my way of spending quality time with the mistakes i made yesterday",
    "if it compiles on the first try, i immediately suspect a deeper problem",
    "markov chains sound smart until they start predicting the word markov again",
    "machine learning is 10 percent math, 90 percent convincing yourself its working",
    "writing c++ feels like playing jenga with pointers and undefined behavior",
    "GPT told me to touch grass, so now im writing a shader for that",
    "sometimes i think the compiler and i are in a toxic relationship, but its the only one that listens",
    "the best optimization is deleting code, it never runs slow if it doesnt exist",
    "Team push first, fix later",
    "Im not arguing, Im just explaining why Im right",
    "I dont need a debugger, I just need to understand what my code is trying to do",
    "Im not lazy, Im just on energy-saving mode",
    "Im not procrastinating, Im prioritizing my tasks in order of importance",
    "Im not ignoring you, Im just in deep thought about how to solve this problem",
    "Im not lost, Im just exploring alternative solutions",
    "Im not avoiding work, Im just taking a strategic break to increase productivity",
    "Im not indecisive, Im just considering all possible options before making a decision",
    "Im not overthinking, Im just analyzing every possible outcome to ensure success"
};
