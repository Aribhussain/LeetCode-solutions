/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* merge_sort(ListNode* head){
        if(head == nullptr || head->next == nullptr)
            return head;
        
        ListNode* fast = head->next;
        ListNode* slow = head;

        while(fast != nullptr && fast->next != nullptr){
            fast = fast->next->next;
                slow = slow->next;
            }

        ListNode* trail = slow->next;
        slow->next = nullptr;
        ListNode* start = merge_sort(head);
        ListNode* end = merge_sort(trail);
        ListNode* mrg = merge(start,end);
        return mrg; 
    }
    ListNode* merge(ListNode* ls1 , ListNode* ls2){
        if(ls1 == nullptr)
            return ls2;
        if(ls2 == nullptr)
            return ls1;

        ListNode* result = nullptr;
        if(ls1->val >= ls2->val){
            result = ls2;
            ls2 = ls2->next;
        }
        else{
            result = ls1;
            ls1 = ls1->next;
        }

        ListNode* temp = result;

        while(ls1 != nullptr && ls2 != nullptr){
            if(ls1->val >= ls2->val){
                temp->next = ls2;
                temp = temp->next;
                ls2 = ls2->next;
            }
            else{
                temp->next = ls1;
                temp = temp->next;
                ls1 = ls1->next;
            }
        }

        if(ls1 == nullptr)
            temp->next = ls2;
        else
            temp->next = ls1;

        return result;
    }

    ListNode* sortList(ListNode* head) {
        return merge_sort(head);
    }
};