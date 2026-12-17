#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long groups[5] = {};
        unsigned long long result = 0;
        int end = k.size();
        for(int group = 4; group >= 0 && end > 0; group--){
            int start = end > 6 ? end - 6 : 0;
            for(int pos = start; pos < end; pos++){
                groups[group] = groups[group] * 36 + letterDigitToNumber(k[pos]);
            }
            result += rValues[group] * groups[group];
            end = start;
        }
        return result;


    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        if(letter >= '0' && letter <= '9'){
            return 26 + letter - '0';
        }
        if(letter >= 'A' && letter <= 'Z'){
            return letter - 'A';
        }
        return letter - 'a';

    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
