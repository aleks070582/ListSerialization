#include<catch2/catch_test_macros.hpp>
#include<unordered_map>
#include"ListGenerator.h"
#include"utility.h"

TEST_CASE("List serialization"){
    const size_t NUM_NODES = 10000000;
    ListGenerator generator;
    auto path = GetCurrentPath();
    path = path.parent_path().parent_path() / "test/million_nodes.in";
    generator.generateList(NUM_NODES);
    generator.saveToFile(path);
    REQUIRE(std::filesystem::exists(path));
    ListNode* node = GetListNodeFromFile(path);
    auto check_random = [](ListNode* head, const std::unordered_map<int,int>& expected){
    std::unordered_map<ListNode*, int> id_by_ptr;
    ListNode* cur = head;
    int id = 0;
    while(cur){
        id_by_ptr[cur] = id++;
        cur = cur->next;
    }
    cur = head;
    id = 0;
    while(cur){
        int rand_id = -1;
        if(cur->rand)
            rand_id = id_by_ptr.at(cur->rand);
        REQUIRE(rand_id == expected.at(id));
        cur = cur->next;
        ++id;
    }
};

    SECTION("original list random pointers"){
        check_random(node, generator.GetRandom_by_id());
    }
    SECTION("serialization/deserialization"){
        auto w_path = path.parent_path() / "out.in";
        Serialisation(node, w_path);
        ListNode* deserilised = Deserialisation(w_path);
        ListNode* a = node;
        ListNode* b = deserilised;
        while(a && b){
            REQUIRE(a->data == b->data);
            a = a->next;
            b = b->next;
        }
        REQUIRE(a == nullptr);
        REQUIRE(b == nullptr);
        check_random(deserilised, generator.GetRandom_by_id());
    }
}