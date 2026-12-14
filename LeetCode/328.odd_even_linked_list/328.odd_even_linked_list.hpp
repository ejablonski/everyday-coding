namespace LC328 {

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
    [[nodiscard]] static ListNode* oddEvenList(ListNode* _head) noexcept
    {
        if (_head == nullptr) {
            return nullptr;
        }

        if (_head->next == nullptr) {
            return _head;
        }

        ListNode* odd_list_head = _head;
        auto* odd_list_tail = odd_list_head;
        ListNode* even_list_head = _head->next;
        auto* even_list_tail = even_list_head;

        auto* curr_node = _head->next->next;
        ListNode* next_node = nullptr;
        int it = 2; // 1 based index!

        while (curr_node != nullptr) {
            it++;
            next_node = curr_node->next;

            if (it % 2 == 0) {
                even_list_tail->next = curr_node;
                even_list_tail = even_list_tail->next;
            } else {
                odd_list_tail->next = curr_node;
                odd_list_tail = odd_list_tail->next;
            }

            curr_node = next_node;
        }

        even_list_tail->next = nullptr;
        odd_list_tail->next = even_list_head;

        return odd_list_head;
    }
};

} // namespace LC328
