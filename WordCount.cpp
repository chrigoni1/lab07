#include "WordCount.h"
#include <cctype>
#include <sstream>


// Default constructor
WordCount::WordCount() {}

// Simple hash function. Do not modify.
size_t WordCount::hash(std::string word) const {
	size_t accumulator = 0;
	for (size_t i = 0; i < word.size(); i++) {
		accumulator += word.at(i);
	}
	return accumulator % CAPACITY;
}

int WordCount::getTotalWords() const {
	int total = 0;
	for(size_t i = 0 ; i< CAPACITY; i++){
		for(const auto &p :table[i]){
			total +=p.second;
		}
	}
	return total;
}

int WordCount::getNumUniqueWords() const {
	int unique = 0;
	for(size_t i =0; i< CAPACITY; i++){
		unique += static_cast<int>(table[i].size());
	}
	return unique;
}

int WordCount::getWordCount(std::string word) const {
	std::string valid = makeValidWord(word);
	if(valid.empty()){
		return 0;
	}

	size_t inx = hash(valid);
	const auto &bucket = table[inx];

	for(const auto &p : bucket){
		if (p.first ==valid){
			return p.second;
		}
	}
	return 0;
}
	
int WordCount::incrWordCount(std::string word) {
	std::string valid = makeValidWord(word);
	if (valid.empty()){
		return 0;
	}

	size_t inx = hash(valid);
	auto &bucket = table[inx];
	for(auto &p :bucket){
		if(p.first ==valid){
			++p.second;
			return p.second;
		}
	}
	bucket.push_back(std::make_pair(valid,1));
	return 1;
}

int WordCount::decrWordCount(std::string word) {
	std::string valid = makeValidWord(word);
	if(valid.empty()){
		return -1;
	}

	size_t inx = hash(valid);
	auto &bucket = table[inx];

	for(auto it = bucket.begin(); it != bucket.end(); it++){
		if(it->first ==valid){
			if(it->second >1){
				--(it->second);
				return it->second;
			}else{
				bucket.erase(it);
				return 0;
			}
		}
	}
	return -1;
}

bool WordCount::isWordChar(char c) {
	// STUB
	return std::isalpha(c) != 0;
}

std::string WordCount::makeValidWord(std::string word) {
	std::string cleaned;
	for( char c : word){
		if(std::isalpha(c)){
			cleaned.push_back(static_cast<char>(std::tolower(c)));
		}else if (c =='-' || c=='\''){
			cleaned.push_back(c);
		}
	}
	while(!cleaned.empty() && !std::isalpha(cleaned.front())){
		cleaned.erase(cleaned.begin());
	}

	while(!cleaned.empty() && !std::isalpha(cleaned.back())){
		cleaned.pop_back();
	}

	return cleaned;
}



void WordCount::dumpWordsSortedByWord(std::ostream &out) const {
	//collects all word, count pairs into a vector
	std::vector<std::pair<std::string,int>> allWords;
	for(size_t i = 0; i< CAPACITY;i++){
		const auto &bucket = table[i];
		for(const auto &entry : bucket){
			allWords.push_back(entry);
		}
	}
	std::sort(allWords.begin(), allWords.end(),[](const std::pair<std::string, int> &a, const std::pair<std::string,int> &b){
		return a.first > b.first;
	});
	for( const auto &ptr : allWords){
		out<<ptr.first<< "," <<ptr.second <<"\n";
	
	}
}

void WordCount::dumpWordsSortedByOccurence(std::ostream &out) const {
	std::vector<std::pair<std::string,int>> allWords;
	for (size_t i = 0; i< CAPACITY; i++){
		const auto &bucket = table[i];
		for(const auto &entry : bucket){
			allWords.push_back(entry);
		}
	}
	std::sort(allWords.begin(), allWords.end(), [] (const std::pair<std::string, int> &a, const std::pair<std::string,int> &b){
		if (a.second != b.second){
			return a.second< b.second;
		}
		return a.first <b.first;
	});
	for (const auto &ptr :allWords){
		out <<ptr.first << ","<< ptr.second <<"\n";
	}
}

void WordCount::addAllWords(std::string text) {
	std::stringstream ss(text);
	std::string word;

	while(ss >> word){
		std::string valid = makeValidWord(word);
		if(!valid.empty()){
			incrWordCount(valid);
		}
	}
}
