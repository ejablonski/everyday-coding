#include <unordered_map>

namespace LC138 {

class Node
{
  public:
    int val;
    Node* next;
    Node* random;

    Node(int _val) : val(_val), next(nullptr), random(nullptr) {}
};

struct Solution
{
    [[nodiscard]] static Node* copyRandomList(Node* _head)
    {
        if (_head == nullptr) {
            return nullptr;
        }

        // Original node -> Copied node
        std::unordered_map<Node*, Node*> nodes_map;

        auto* curr_source_tail = _head;

        while (curr_source_tail != nullptr) {
            nodes_map.insert({curr_source_tail, new Node(curr_source_tail->val)});

            curr_source_tail = curr_source_tail->next;
        }

        for (const auto [orig, copied] : nodes_map) {
            auto* orig_next = orig->next;
            auto* orig_random = orig->random;

            if (orig_next != nullptr) {
                copied->next = nodes_map[orig_next];
            }

            if (orig_random != nullptr) {
                copied->random = nodes_map[orig_random];
            }
        }

        return nodes_map[_head];
    }
};

} // namespace LC138
