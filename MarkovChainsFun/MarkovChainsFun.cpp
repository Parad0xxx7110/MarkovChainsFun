#include "Predictions.hpp"
#include <iostream>
#include <iomanip>
#include <unordered_set>


// Code by Cyril 'Parad0x141' Bouvier

// Simple console application to demonstrate Markov Chains for text prediction,
// well to be honest it's a quick and dirty implementation for fun and learning markov chains
// since i watched a video about it and found that it was a fun idea to implement it myself
// and see if i could make a simple text predictor with it.

// It's pretty primitive and not optimized, but it works. At least it build the transition matrix correctly
// and can predict the next word based on the previous one with a probability score, next step would be to
// 

using namespace std;

static void SimpleTest()
{
    cout << "/Quick tests/" << endl;

    PredictMarkovChain simplePrediction;

    
    for (const auto& sentence : bootstrap) 
    {
        string temp = sentence;
        simplePrediction.Learn(temp);
    }


    vector<string> testWords = { "i", "you", "markov", "are" };

    for (const auto& word : testWords) 
    {
        auto predictions = simplePrediction.PredictWithProbability(word);
        if (!predictions.empty())
        {
            cout << "\nAfter '" << word << "':" << endl;
            for (int i = 0; i < min(3, (int)predictions.size()); i++) 
            {
                cout << "  " << predictions[i].first << " ("
                    << fixed << setprecision(0) << predictions[i].second * 100 << "%)" << endl;
            }
        }
    }
    cout << endl;


}

static void MatrixTest()
{
    PredictMarkovChain markov;

    markov.Learn("i love a good code without bugs");
    markov.Learn("Some tea and a good smoke after that because i'm on the verge of hitting someone with the keyboard");
    markov.Learn("let me smash F5 harder see if it's compile now");

    markov.BuildMatrix();
    markov.DisplayMatrix();
}


static void InteractiveMode()
{
    cout << "=== INTERACTIVE MODE ===" << endl;
    cout << "Type sentences to train the predictor (or 'quit' to exit)" << endl;
    cout << "The system will suggest next words based on your input.\n" << endl;

    PredictMarkovChain predictor;
    string input;
	unordered_set<string> uniqueWords; // set for unique words

    for (const auto& sentence : bootstrap) 
    {
        string temp = sentence;
        predictor.Learn(temp);
        auto words = SplitWords(temp);
        uniqueWords.insert(words.begin(), words.end());
    }

    cout << "Pre-trained with " << bootstrap.size() << " sentences ("
        << uniqueWords.size() << " unique words)\n" << endl;

    while (true)
    {
        cout << "> ";
        getline(cin, input);

        if (input == "quit") break;
        if (input.empty()) continue;

        predictor.Learn(input);

        auto newWords = SplitWords(input);
        uniqueWords.insert(newWords.begin(), newWords.end());

        cout << "Learned! Unique words: " << uniqueWords.size()
            << ", Transitions: " << predictor.GetCounts().size() << endl;

        if (!newWords.empty())
        {
            string lastWord = newWords.back();
            auto suggestions = predictor.PredictWithProbability(lastWord);

            if (!suggestions.empty())
            {
                cout << "After '" << lastWord << "': ";
                for (int i = 0; i < min(3, (int)suggestions.size()); i++)
                {
                    cout << suggestions[i].first << " ("
                        << static_cast<int>(suggestions[i].second * 100) << "%)";
                    if (i < min(3, (int)suggestions.size()) - 1) cout << ", ";
                }
                cout << endl;
            }
            else
            {
                cout << "Try: the, i, you, is, are" << endl;
            }
        }

        cout << endl;
    }
}
int main() 
{
    cout << " Markov Chains Text Predictor v0.0.2" << endl;


    SimpleTest();
	MatrixTest();
    InteractiveMode();

    cout << "\n GTFO" << endl;
    return 0;
}