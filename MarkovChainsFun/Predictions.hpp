	#include "Helpers.hpp"
	#include <unordered_map>


	using namespace std;

	class PredictCounter
	{
	private:
		unordered_map<string, unordered_map<string, int>> counts;

	public:
		virtual void Learn(const string& sentence);
		virtual vector<string> Predict(const string& word);
		
		inline const unordered_map<string, unordered_map<string, int >> & GetCounts() const 
		{
			return counts;
		};
	};



	class PredictProbability : public PredictCounter
	{
	public:

		virtual float CalculateProbability(const string& currentWord, const string& nextWord);
		virtual vector<pair<string, float>> PredictWithProbability(const string& word);

	};

	class PredictMarkovChain final : public PredictProbability
	{
	private:
		unordered_map<string, unordered_map<string, float>> matrix;

	public:
		void BuildMatrix();
		void DisplayMatrix() const;

	};