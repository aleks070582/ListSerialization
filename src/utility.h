#pragma once
#include<filesystem>
#include<cstdlib>
#include<fstream>
#include<string_view>
#include<iostream>
#include<optional>
#include<unordered_map>
#include<vector>
#include<memory>
#include<cstring>
#include<atomic>
#include<mutex>
#include<condition_variable>
#include<unistd.h>

constexpr const int BUFFER_SIZE = 1024 * 1024;
constexpr const int W_BUFFER_SIZE = 64 * 1024 * 1024;
struct ListNode { 
ListNode* prev = nullptr; 
ListNode* next = nullptr;
ListNode* rand = nullptr; 
std::string data; 
};

ListNode* GetListNodeFromFile(const std::filesystem::path& path);

struct Data{
    std::string data;
    int index = 0;
};

class FileParser{
    char buff_[BUFFER_SIZE];
    size_t pos_;
    int current_buf_size_;
    bool file_end=false;
    std::ifstream& file_;
    public:
    FileParser(std::ifstream& file);
    std::optional<Data> GetData();
    private:
    bool FillBuff();

};

std::filesystem::path GetCurrentPath();

int ListNodeToBin(char* buffer, int id,const Data* data);

void Serialisation(ListNode* root,const std::filesystem::path& path);

void WriteToFile(std::ofstream &file,char* buffer,int size,std::condition_variable& cv,
                std::atomic_bool& count);
            
ListNode* Deserialisation(const std::string& filename);
   