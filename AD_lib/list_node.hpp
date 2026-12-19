#pragma once

template <typename T>
struct ListNode {
    T value;
    ListNode *prev;
    ListNode *next;
    ListNode(const T& val, ListNode* pr, ListNode *nxt) : value(val), prev(pr), next(nxt) {}
};