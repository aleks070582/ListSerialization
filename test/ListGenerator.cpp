#include"ListGenerator.h"
  

std::string generateRandomText(size_t length, std::mt19937& gen) {
    const std::string chars = 
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::uniform_int_distribution<> charDist(0, chars.size() - 1);
    std::string result;
    result.reserve(length);
    for (size_t i = 0; i < length; ++i) {
        result += chars[charDist(gen)];
    }
    return result;
}

int randomInt(int max, std::mt19937& gen) {
    std::uniform_int_distribution<> dist(1, max);
    return dist(gen);
}

ListGenerator::ListGenerator(){
 seed = std::chrono::steady_clock::now().time_since_epoch().count();
  gen = std::mt19937(seed);
}

void ListGenerator::generateList(size_t size)
{
    root = new ListNode();
    int lenght = randomInt(50,gen);
    root->data = generateRandomText(lenght,gen);
    ptr_by_id[0]=root;
    id_by_ptr[root] = 0;
    ListNode* current = root;
    ListNode* prev_node = root;
    size_t count = 1;
    while(count < size){
        current = new ListNode();
        lenght = randomInt(50,gen);
        current->data = generateRandomText(lenght,gen);
        prev_node->next = current;
        ptr_by_id[count] = current;
        id_by_ptr[current] = count;
        prev_node = current;
        ++count;
    }
    current = root;
    while(current != nullptr){
        count = id_by_ptr[current];
        int random = randomInt(size - 1,gen);
        if (random >randomInt(size - 1,gen)){
            current->rand = nullptr;
            random_by_id[count] = random;
        }
        else{
            current->rand = ptr_by_id[random];
            random_by_id[count]=random;
        }
        current = current->next;
    }

}

void ListGenerator::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing");
    }
    ListNode* current = root;
    while(current != nullptr){
        file << current->data;
        file << ';' ;
        int current_node_id = id_by_ptr[current];
        int random = random_by_id[current_node_id];
        file << random << '\n';
        current = current->next;
    }
    file.close();
}

std::unordered_map<int, int>& ListGenerator::GetRandom_by_id(){
    return random_by_id;
}
 