#include "WordCount.h"
#include "tddFuncs.h"
#include <iostream>
#include <sstream>

int main() {
    WordCount wc;

    std::cout << "testing makeValidWord" << std::endl;
    ASSERT_EQUALS(std::string("monkeys"),
                  WordCount::makeValidWord("12mOnkEYs-$"));
    ASSERT_EQUALS(std::string("money"),
                  WordCount::makeValidWord("$money!"));
    ASSERT_EQUALS(std::string("word"),
                  WordCount::makeValidWord("$1wo,rd-%#"));
    ASSERT_EQUALS(std::string("c"),
                  WordCount::makeValidWord("C++"));
    ASSERT_EQUALS(std::string(""), 
                  WordCount::makeValidWord("1234!!"));

    ASSERT_EQUALS(std::string("rock-n-roll"),
                  WordCount::makeValidWord("!!rock-n-roll!"));
    ASSERT_EQUALS(std::string("cat"),
                  WordCount::makeValidWord("CAT"));

    std::cout << "Testing isWordChar" << std::endl;
    ASSERT_TRUE(WordCount::isWordChar('a'));
    ASSERT_TRUE(WordCount::isWordChar('Z'));
    ASSERT_TRUE(!WordCount::isWordChar('-'));
    ASSERT_TRUE(!WordCount::isWordChar('1'));
    ASSERT_TRUE(!WordCount::isWordChar('!'));

    std::cout << "Testing empty table" << std::endl;
    ASSERT_EQUALS(0, wc.getTotalWords());
    ASSERT_EQUALS(0, wc.getNumUniqueWords());
    ASSERT_EQUALS(0, wc.getWordCount("hello"));

    std::cout << "Testing incrWordCount" << std::endl;
    ASSERT_EQUALS(1, wc.incrWordCount("Hello"));
    ASSERT_EQUALS(2, wc.incrWordCount("hello"));
    ASSERT_EQUALS(3, wc.incrWordCount("HELLO"));
    ASSERT_EQUALS(3, wc.getWordCount("HeLlO"));

    ASSERT_EQUALS(1, wc.incrWordCount("world!"));
    ASSERT_EQUALS(2, wc.incrWordCount("world"));
    ASSERT_EQUALS(2, wc.getWordCount("WORLD"));
    ASSERT_EQUALS(1, wc.incrWordCount("cat"));

    std::cout << "Testing decrWordCount" << std::endl;
    ASSERT_EQUALS(2, wc.decrWordCount("HELLO"));
    ASSERT_EQUALS(1, wc.decrWordCount("hello"));
    ASSERT_EQUALS(0, wc.decrWordCount("hello"));
    ASSERT_EQUALS(-1, wc.decrWordCount("hello"));
    ASSERT_EQUALS(2, wc.getWordCount("world"));

    //new function
    std::cout << "Testing addAllWords basic" << std::endl;
    WordCount wc2;
    wc2.addAllWords("Sentence is a sentence");

    ASSERT_EQUALS(2, wc2.getWordCount("sentence"));
    ASSERT_EQUALS(1, wc2.getWordCount("is"));
    ASSERT_EQUALS(1, wc2.getWordCount("a"));
    ASSERT_EQUALS(4, wc2.getTotalWords());
    ASSERT_EQUALS(3, wc2.getNumUniqueWords());

    std::cout << "Testing addAllWords harder" << std::endl;
    WordCount wc3;
    std::string text =
        "  Hello,\tworld!!\n"
        "HELLO   \n"
        "   good-hearted  \t can't \n\n";

    wc3.addAllWords(text);

    ASSERT_EQUALS(2, wc3.getWordCount("hello"));
    ASSERT_EQUALS(1, wc3.getWordCount("world"));
    ASSERT_TRUE(wc3.getWordCount("good-hearted") >= 1);
    ASSERT_TRUE(wc3.getWordCount("can't") >= 0);

   //new function word
    std::cout << "Testing dumpWordsSortedByWord" << std::endl;
    WordCount wc4;
    wc4.addAllWords("Sentence is a sentence Zzz");

    std::stringstream ssWord;
    wc4.dumpWordsSortedByWord(ssWord);
    // zzz,1
    // sentence,2
    // is,1
    // a,1
    ASSERT_EQUALS(std::string("zzz,1\nsentence,2\nis,1\na,1\n"),
                  ssWord.str());

    //new function occurance
    std::cout << "Testing dumpWordsSortedByOccurence" << std::endl;
    WordCount wc5;
    wc5.addAllWords("Sentence is a fun fun sentence Zzz zzz");

    std::stringstream ssOcc;
    wc5.dumpWordsSortedByOccurence(ssOcc);
    // a,1
    // is,1
    // fun,2
    // sentence,2
    // zzz,2
    ASSERT_EQUALS(std::string("a,1\nis,1\nfun,2\nsentence,2\nzzz,2\n"),
                  ssOcc.str());
    return 0;
}
