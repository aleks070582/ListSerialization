#include "utility.h"



ListNode *GetListNodeFromFile(const std::filesystem::path &path){
    std::ifstream file(path);
    if(!file){
        std::cout << "cannot open file";
    }
    FileParser file_parser(file);
    ListNode* prev = nullptr;
    int count = 0;
    std::unordered_map<int,ListNode*> ptr_by_id;
    std::unordered_map<int,int> random_by_id;
    while(true){
        std::optional<Data> data = file_parser.GetData();
        if(!data){
            break;
        }
        ListNode* current = new ListNode();
        current->data = data.value().data;
        if(prev != nullptr){
            current->prev = prev;
            prev->next = current;
            }
        ptr_by_id[count]=current;
        random_by_id[count] = data.value().index;
        prev = current;
        ++count;
        }
    for( auto [id,ptr]:ptr_by_id){
        int id_random = random_by_id.at(id);
        if(id_random==-1){
            ptr->rand = nullptr;
        }
        else{
            ptr->rand = ptr_by_id.at(id_random);
        }
    }
    return ptr_by_id.at(0);
}

FileParser::FileParser(std::ifstream &file):file_(file){
    pos_ = 0;
    current_buf_size_ = 0;
    FillBuff();
}

std::optional<Data> FileParser::GetData(){
    Data result;
    char ch;
    bool first_find = false;
    while(buff_[pos_] != '\n'){
        ch = buff_[pos_];
        if (ch == ';'){
            first_find = true;
        }
        else if (first_find == false && ch != ';'){
            result.data += ch;
        }
        else if (first_find == true){
            result.index = result.index * 10 + (ch - '0');
        }
        if(pos_ < current_buf_size_ - 1){
            ++pos_;
        }
        else{
            if(!FillBuff()){
                return std::nullopt;
            }
        }
    }
    ++pos_;
    return result;
}


bool FileParser::FillBuff(){
    if(file_end){
        return false;
    }
    file_.read(buff_,BUFFER_SIZE);
    pos_= 0;
    current_buf_size_ = file_.gcount();
    if(current_buf_size_ < BUFFER_SIZE){
        file_end = true;
    }
    return true;
}

std::filesystem::path GetCurrentPath(){
    char buffer[1024];
    ssize_t len = readlink("/proc/self/exe",buffer,1024);
    if(len != -1){
        buffer[len] = '\0';
        return std::filesystem::path(buffer);
    }
    return "";
}

int ListNodeToBin(char *buffer, int id, const Data *data)
{
    int n = data->data.size();
    std::memcpy(buffer + id, &n, sizeof(int));
    id += sizeof(int);
    for (char ch : data->data)
    {
        *(buffer + id) = ch;
        ++id;
    }
    n = data->index;
    std::memcpy(buffer + id, &n, sizeof(int));
    int check;
    id += sizeof(int);
    return id;
}

void WriteToFile(std::ofstream &file,char* buffer,int size,
                    std::condition_variable& cv, std::atomic_bool& buff_is_busy){
    buff_is_busy = true;
    file.write(buffer,size);
    buff_is_busy = false;
    cv.notify_all();
}

void Serialisation(ListNode *root, const std::filesystem::path& path){
    std::ofstream file(path, std::ios::binary);
    if(!file){
        std::cout << "cant open file";
        return;
    }
    
    std::unordered_map<ListNode*,int> id_by_ptr;
    std::vector<char> buffer1(W_BUFFER_SIZE);
    std::vector<char> buffer2(W_BUFFER_SIZE);
    std::atomic_bool buff_busy{false};
    std::mutex mtx;
    std::thread writer;
    std::condition_variable cv;
    ListNode* current = root;
    int count = 0;
    while(current != nullptr){
        id_by_ptr[current] = count;
        current = current->next;
        ++count;
    }
    current = root;
    std::vector<char>* current_buffer = &buffer1;
    int buffer_pos = 0;
    while(current != nullptr){
        Data data;
        data.data = current->data;
        data.index = (current->rand == nullptr) ? -1 : id_by_ptr.at(current->rand);
        int data_length = static_cast<int>(data.data.size()) + 2 * sizeof(int);
        if(buffer_pos + data_length >= W_BUFFER_SIZE){
            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [&]() { return !buff_busy; });
            }
            if(writer.joinable()){
                writer.join();
            }
            writer = std::thread(WriteToFile, std::ref(file), 
                                current_buffer->data(), buffer_pos,
                                std::ref(cv), std::ref(buff_busy));
            current_buffer = (current_buffer == &buffer1) ? &buffer2 : &buffer1;
            buffer_pos = 0;
        }
        buffer_pos = ListNodeToBin(current_buffer->data(), buffer_pos, &data);
        current = current->next;
    }
    if(buffer_pos > 0){
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&]() { return !buff_busy; });
        }
        
        if(writer.joinable()){
            writer.join();
        }
        writer = std::thread(WriteToFile, std::ref(file), 
                            current_buffer->data(), buffer_pos,
                            std::ref(cv), std::ref(buff_busy));
    }

    if(writer.joinable()){
        writer.join();
    }
    
    file.close();
}


ListNode* Deserialisation(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file)
    {
        std::cerr << "Cannot open file\n";
        return nullptr;
    }

    std::vector<ListNode*> nodes;
    std::vector<int> rand_indices;

    while (true)
    {
        int len;

        if (!file.read(reinterpret_cast<char*>(&len), sizeof(int)))
            break;

        std::string data(len, '\0');
        file.read(data.data(), len);

        int rand_idx;
        file.read(reinterpret_cast<char*>(&rand_idx), sizeof(int));

        ListNode* node = new ListNode();
        node->data = std::move(data);
        node->next = nullptr;
        node->prev = nullptr;
        node->rand = nullptr;

        nodes.push_back(node);
        rand_indices.push_back(rand_idx);
    }

    if (nodes.empty())
        return nullptr;

    // восстанавливаем next / prev
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        if (i > 0)
            nodes[i]->prev = nodes[i - 1];

        if (i + 1 < nodes.size())
            nodes[i]->next = nodes[i + 1];
    }

    // восстанавливаем rand
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        int idx = rand_indices[i];

        if (idx >= 0 && idx < (int)nodes.size())
            nodes[i]->rand = nodes[idx];
    }

    return nodes[0];
}