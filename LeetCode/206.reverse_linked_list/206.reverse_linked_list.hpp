namespace LC206 {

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
    [[nodiscard]] static ListNode* reverseList(ListNode* _head) noexcept
    {
        auto* curr_node = _head;
        ListNode* reversed_head = nullptr;

        if (curr_node == nullptr) {
            return nullptr;
        }

        while (curr_node != nullptr) {
            ListNode* new_head = new ListNode(curr_node->val);

            if (reversed_head == nullptr) {
                reversed_head = new_head;
            } else {
                new_head->next = reversed_head;
                reversed_head = new_head;
            }

            curr_node = curr_node->next;
        }

        return reversed_head;
    }
};

} // namespace LC206
