namespace LC83 {

struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int _x) : val(_x), next(nullptr) {}
    ListNode(int _x, ListNode* _next) : val(_x), next(_next) {}
};

struct Solution
{
    [[nodiscard]] static ListNode* deleteDuplicates(ListNode* _head) noexcept
    {
        auto* curr_node = _head;

        if (curr_node == nullptr) {
            return nullptr;
        }

        while (curr_node->next != nullptr) {
            auto* next_node = curr_node->next;

            if (curr_node->val == next_node->val) {
                curr_node->next = next_node->next;
                delete next_node;
            } else {
                curr_node = curr_node->next;
            }
        }

        return _head;
    }
};

} // namespace LC83
