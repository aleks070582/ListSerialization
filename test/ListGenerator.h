#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>
#include <chrono>
#include <memory>
#include <unordered_map>
#include"utility.h"
std::string generateRandomText(size_t length, std::mt19937& gen); 

int randomInt(int max, std::mt19937& gen);



class ListGenerator {
private:
    std::mt19937 gen;
    ListNode* root;
    std::unordered_map<ListNode*,int> id_by_ptr;
    std::unordered_map<int,ListNode*> ptr_by_id;
    std::unordered_map<int,int> random_by_id;
     unsigned int seed;
public:
    ListGenerator();
    void generateList(size_t size);
    void saveToFile(const std::string& filename);
    std::unordered_map<int, int>& GetRandom_by_id();
};

