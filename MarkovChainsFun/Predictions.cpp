#include "Predictions.hpp"
#include <algorithm>
#include <iostream>
#include <iomanip>


// Simple pair of words
void PredictCounter::Learn(const string& sentence)
{
	auto words = SplitWords(sentence);

	for (size_t i = 0; i < words.size() -1; i++)
	{
		string currentWord = words[i];
		string nextWord = words[i + 1];

		counts[currentWord][nextWord]++;

	}

}


vector<string> PredictCounter::Predict(const string& word)
{
	vector<string> predictions;
	
	if (counts.find(word) != counts.end())
	{
		predictions.reserve(counts[word].size());

		for (const auto& pair : counts[word])
		{
			predictions.push_back(pair.first);
		}
	}

	return predictions;
}

float PredictProbability::CalculateProbability(const string& currentWord, const string& nextWord)
{
	const auto& counts = GetCounts();
	int totalTransitions = 0;

	if (counts.find(currentWord) == counts.end())
	{
		return 0.0f;
	}

	for (const auto& pair : counts.at(currentWord))
	{
		totalTransitions += pair.second;
	}

	if (totalTransitions == 0)
	{
		return 0.0f;
	}

	
	auto it = counts.at(currentWord).find(nextWord);
	if (it == counts.at(currentWord).end())
	{
		return 0.0f;
	}

	return static_cast<float>(it->second) / totalTransitions;
}



vector<pair<string, float>> PredictProbability::PredictWithProbability(const string& word)
{
	vector<pair<string, float>> predictions;
	const auto& counts = GetCounts();

	auto it = counts.find(word);
	if (it == counts.end()) return predictions;


	const auto& transitions = it->second;


	predictions.reserve(transitions.size());

	int total = 0;
	for (const auto& pair : transitions) 
	{
		total += pair.second;
	}

	if (total == 0) return predictions;

	for (const auto& pair : transitions) 
	{
		predictions.emplace_back(pair.first, static_cast<float>(pair.second) / total);
	}

	sort(predictions.begin(), predictions.end(),
		[](const auto& a, const auto& b) { return a.second > b.second; });

	return predictions;
}

void PredictMarkovChain::BuildMatrix()
{
	const auto& counts = GetCounts();
	matrix.clear();

	for (const auto& FromState : counts)
	{
		const string& currentWord = FromState.first;
		const auto& transitions = FromState.second;

		int total = 0;

		for (const auto& toState : transitions)
		{
			total += toState.second;
		}

		for (const auto& toState : transitions)
		{
			float probability = static_cast<float>(toState.second) / total;
			matrix[currentWord][toState.first] = probability;
		}
	}
}

void PredictMarkovChain::DisplayMatrix() const
{
	std::cout << " /MATRIX/ " << std::endl;
	for (const auto& fromState : matrix) 
	{
		std::cout << fromState.first << " -> ";
		for (const auto& toState : fromState.second) 
		{
			std::cout << toState.first << "(" << std::fixed << std::setprecision(2)
				<< toState.second * 100 << "%) ";
		}
		std::cout << std::endl;
	}
}

