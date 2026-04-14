#include<iostream>
#include<cassert>
#include<sstream>
#include<vector>
using namespace std;

// ==================== Node & Functions Under Test ====================

class Node {
    public:
    int data;
    Node* next;

    Node(int data) {
        this -> data = data;
        this -> next = NULL;
    }

    // Destructor without recursive delete to avoid double-free in tests
    ~Node() {
        // intentionally left simple for test safety
    }
};

void insertAtHead(Node* &head, int d) {
    Node* temp = new Node(d);
    temp -> next = head;
    head = temp;
}

void insertAtTail(Node* &tail, int d) {
    Node* temp = new Node(d);
    tail -> next = temp;
    tail  = temp;
}

void insertAtPosition(Node* &tail, Node* & head, int position, int d) {
    if(position == 1) {
        insertAtHead(head, d);
        return;
    }

    Node* temp  = head;
    int cnt = 1;

    while(cnt < position-1) {
        temp = temp->next;
        cnt++;
    }

    if(temp -> next == NULL) {
        insertAtTail(tail,d);
        return ;
    }

    Node* nodeToInsert = new Node(d);
    nodeToInsert -> next = temp -> next;
    temp -> next = nodeToInsert;
}

void deleteNode(int position, Node* & head) { 
    if(position == 1) {
        Node* temp = head;
        head = head -> next;
        temp -> next = NULL;
        delete temp;
    }
    else {
        Node* curr = head;
        Node* prev = NULL;

        int cnt = 1;
        while(cnt < position) {
            prev = curr;
            curr = curr -> next;
            cnt++;
        }

        prev -> next = curr -> next;
        curr -> next  = NULL;
        delete curr;
    }
}

bool isCircularList(Node* head) {
    if(head == NULL) {
        return true;
    }

    Node* temp = head -> next;
    while(temp != NULL && temp != head ) {
        temp = temp -> next;
    }

    if(temp == head ) {
        return true;
    }

    return false;
}

// ==================== Test Helpers ====================

// Collect list values into a vector for easy comparison
vector<int> toVector(Node* head) {
    vector<int> result;
    Node* temp = head;
    while(temp != NULL) {
        result.push_back(temp->data);
        temp = temp->next;
    }
    return result;
}

int listLength(Node* head) {
    int count = 0;
    Node* temp = head;
    while(temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

// Free list nodes without recursive destructor issues
void freeList(Node* head) {
    while(head != NULL) {
        Node* next = head->next;
        head->next = NULL;
        delete head;
        head = next;
    }
}

int passed = 0;
int failed = 0;

void check(bool condition, const string& testName) {
    if(condition) {
        cout << "  PASS: " << testName << endl;
        passed++;
    } else {
        cout << "  FAIL: " << testName << endl;
        failed++;
    }
}

// ==================== insertAtHead Tests ====================

void test_insertAtHead_singleElement() {
    cout << "[Test] insertAtHead - single element" << endl;
    Node* head = NULL;
    Node* node1 = new Node(10);
    head = node1;

    insertAtHead(head, 5);

    check(head->data == 5, "Head data should be 5");
    check(head->next->data == 10, "Second node data should be 10");
    check(listLength(head) == 2, "List length should be 2");
    freeList(head);
}

void test_insertAtHead_multipleElements() {
    cout << "[Test] insertAtHead - multiple elements" << endl;
    Node* head = NULL;
    Node* node1 = new Node(30);
    head = node1;

    insertAtHead(head, 20);
    insertAtHead(head, 10);

    vector<int> expected = {10, 20, 30};
    check(toVector(head) == expected, "List should be [10, 20, 30]");
    check(listLength(head) == 3, "List length should be 3");
    freeList(head);
}

void test_insertAtHead_intoEmptyLikeList() {
    cout << "[Test] insertAtHead - into a single-node list from scratch" << endl;
    Node* head = new Node(100);

    insertAtHead(head, 50);
    insertAtHead(head, 25);

    check(head->data == 25, "Head should be 25");
    check(head->next->data == 50, "Second node should be 50");
    check(head->next->next->data == 100, "Third node should be 100");
    check(head->next->next->next == NULL, "Last node next should be NULL");
    freeList(head);
}

void test_insertAtHead_negativeValues() {
    cout << "[Test] insertAtHead - negative values" << endl;
    Node* head = new Node(0);

    insertAtHead(head, -10);
    insertAtHead(head, -20);

    vector<int> expected = {-20, -10, 0};
    check(toVector(head) == expected, "List should be [-20, -10, 0]");
    freeList(head);
}

void test_insertAtHead_largeValue() {
    cout << "[Test] insertAtHead - large value" << endl;
    Node* head = new Node(1);

    insertAtHead(head, 999999);

    check(head->data == 999999, "Head data should be 999999");
    check(head->next->data == 1, "Second node should be 1");
    freeList(head);
}

// ==================== insertAtTail Tests ====================

void test_insertAtTail_singleAppend() {
    cout << "[Test] insertAtTail - single append" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);

    check(head->data == 10, "Head should still be 10");
    check(tail->data == 20, "Tail should be 20");
    check(head->next->data == 20, "Head->next should be 20");
    check(tail->next == NULL, "Tail->next should be NULL");
    freeList(head);
}

void test_insertAtTail_multipleAppends() {
    cout << "[Test] insertAtTail - multiple appends" << endl;
    Node* node1 = new Node(1);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 2);
    insertAtTail(tail, 3);
    insertAtTail(tail, 4);
    insertAtTail(tail, 5);

    vector<int> expected = {1, 2, 3, 4, 5};
    check(toVector(head) == expected, "List should be [1, 2, 3, 4, 5]");
    check(listLength(head) == 5, "List length should be 5");
    check(tail->data == 5, "Tail data should be 5");
    check(tail->next == NULL, "Tail next should be NULL");
    freeList(head);
}

void test_insertAtTail_negativeValues() {
    cout << "[Test] insertAtTail - negative values" << endl;
    Node* node1 = new Node(-1);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, -2);
    insertAtTail(tail, -3);

    vector<int> expected = {-1, -2, -3};
    check(toVector(head) == expected, "List should be [-1, -2, -3]");
    freeList(head);
}

void test_insertAtTail_zeroValue() {
    cout << "[Test] insertAtTail - zero value" << endl;
    Node* node1 = new Node(0);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 0);
    insertAtTail(tail, 0);

    vector<int> expected = {0, 0, 0};
    check(toVector(head) == expected, "List should be [0, 0, 0]");
    check(listLength(head) == 3, "List length should be 3");
    freeList(head);
}

// ==================== insertAtPosition Tests ====================

void test_insertAtPosition_atStart() {
    cout << "[Test] insertAtPosition - at position 1 (head)" << endl;
    Node* node1 = new Node(20);
    Node* head = node1;
    Node* tail = node1;

    insertAtPosition(tail, head, 1, 10);

    check(head->data == 10, "Head should now be 10");
    check(head->next->data == 20, "Second node should be 20");
    check(listLength(head) == 2, "List length should be 2");
    freeList(head);
}

void test_insertAtPosition_atEnd() {
    cout << "[Test] insertAtPosition - at last position (tail)" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    // List: 10 -> 20, insert 30 at position 3 (end)
    insertAtPosition(tail, head, 3, 30);

    vector<int> expected = {10, 20, 30};
    check(toVector(head) == expected, "List should be [10, 20, 30]");
    check(tail->data == 30, "Tail should be 30");
    freeList(head);
}

void test_insertAtPosition_inMiddle() {
    cout << "[Test] insertAtPosition - in middle" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 30);
    // List: 10 -> 30, insert 20 at position 2
    insertAtPosition(tail, head, 2, 20);

    vector<int> expected = {10, 20, 30};
    check(toVector(head) == expected, "List should be [10, 20, 30]");
    check(listLength(head) == 3, "List length should be 3");
    freeList(head);
}

void test_insertAtPosition_multipleMiddleInserts() {
    cout << "[Test] insertAtPosition - multiple middle inserts" << endl;
    Node* node1 = new Node(1);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 5);
    // List: 1 -> 5
    insertAtPosition(tail, head, 2, 3);
    // List: 1 -> 3 -> 5
    insertAtPosition(tail, head, 2, 2);
    // List: 1 -> 2 -> 3 -> 5
    insertAtPosition(tail, head, 4, 4);
    // List: 1 -> 2 -> 3 -> 4 -> 5

    vector<int> expected = {1, 2, 3, 4, 5};
    check(toVector(head) == expected, "List should be [1, 2, 3, 4, 5]");
    check(listLength(head) == 5, "List length should be 5");
    freeList(head);
}

// ==================== deleteNode Tests ====================

void test_deleteNode_firstNode() {
    cout << "[Test] deleteNode - delete first node" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    insertAtTail(tail, 30);
    // List: 10 -> 20 -> 30

    deleteNode(1, head);

    check(head->data == 20, "Head should now be 20");
    vector<int> expected = {20, 30};
    check(toVector(head) == expected, "List should be [20, 30]");
    check(listLength(head) == 2, "List length should be 2");
    freeList(head);
}

void test_deleteNode_lastNode() {
    cout << "[Test] deleteNode - delete last node" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    insertAtTail(tail, 30);
    // List: 10 -> 20 -> 30

    deleteNode(3, head);

    vector<int> expected = {10, 20};
    check(toVector(head) == expected, "List should be [10, 20]");
    check(listLength(head) == 2, "List length should be 2");
    freeList(head);
}

void test_deleteNode_middleNode() {
    cout << "[Test] deleteNode - delete middle node" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    insertAtTail(tail, 30);
    // List: 10 -> 20 -> 30

    deleteNode(2, head);

    vector<int> expected = {10, 30};
    check(toVector(head) == expected, "List should be [10, 30]");
    check(listLength(head) == 2, "List length should be 2");
    freeList(head);
}

void test_deleteNode_singleNodeList() {
    cout << "[Test] deleteNode - single node list" << endl;
    Node* head = new Node(42);

    deleteNode(1, head);

    check(head == NULL, "Head should be NULL after deleting only node");
}

void test_deleteNode_multipleDeletes() {
    cout << "[Test] deleteNode - successive deletes" << endl;
    Node* node1 = new Node(1);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 2);
    insertAtTail(tail, 3);
    insertAtTail(tail, 4);
    insertAtTail(tail, 5);
    // List: 1 -> 2 -> 3 -> 4 -> 5

    deleteNode(3, head); // delete 3 => 1 -> 2 -> 4 -> 5
    vector<int> exp1 = {1, 2, 4, 5};
    check(toVector(head) == exp1, "After deleting pos 3: [1, 2, 4, 5]");

    deleteNode(1, head); // delete 1 => 2 -> 4 -> 5
    vector<int> exp2 = {2, 4, 5};
    check(toVector(head) == exp2, "After deleting pos 1: [2, 4, 5]");

    deleteNode(3, head); // delete 5 => 2 -> 4
    vector<int> exp3 = {2, 4};
    check(toVector(head) == exp3, "After deleting pos 3: [2, 4]");

    freeList(head);
}

void test_deleteNode_twoNodeList_deleteFirst() {
    cout << "[Test] deleteNode - two-node list, delete first" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    // List: 10 -> 20

    deleteNode(1, head);

    check(head->data == 20, "Head should be 20");
    check(head->next == NULL, "Only one node left");
    check(listLength(head) == 1, "List length should be 1");
    freeList(head);
}

void test_deleteNode_twoNodeList_deleteSecond() {
    cout << "[Test] deleteNode - two-node list, delete second" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    // List: 10 -> 20

    deleteNode(2, head);

    check(head->data == 10, "Head should be 10");
    check(head->next == NULL, "Only one node left");
    check(listLength(head) == 1, "List length should be 1");
    freeList(head);
}

// ==================== isCircularList Tests ====================

void test_isCircularList_nullList() {
    cout << "[Test] isCircularList - NULL list" << endl;
    Node* head = NULL;
    check(isCircularList(head) == true, "Empty list should be considered circular");
}

void test_isCircularList_singleNode_notCircular() {
    cout << "[Test] isCircularList - single node, not circular" << endl;
    Node* head = new Node(10);
    check(isCircularList(head) == false, "Single non-circular node should return false");
    delete head;
}

void test_isCircularList_singleNode_circular() {
    cout << "[Test] isCircularList - single node, circular" << endl;
    Node* head = new Node(10);
    head->next = head;
    check(isCircularList(head) == true, "Single circular node should return true");
    head->next = NULL; // break cycle before free
    delete head;
}

void test_isCircularList_multipleNodes_notCircular() {
    cout << "[Test] isCircularList - multiple nodes, not circular" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 20);
    insertAtTail(tail, 30);

    check(isCircularList(head) == false, "Non-circular list should return false");
    freeList(head);
}

void test_isCircularList_multipleNodes_circular() {
    cout << "[Test] isCircularList - multiple nodes, circular" << endl;
    Node* node1 = new Node(10);
    Node* node2 = new Node(20);
    Node* node3 = new Node(30);
    node1->next = node2;
    node2->next = node3;
    node3->next = node1; // make circular

    check(isCircularList(node1) == true, "Circular list should return true");

    // break cycle before free
    node3->next = NULL;
    freeList(node1);
}

void test_isCircularList_twoNodes_circular() {
    cout << "[Test] isCircularList - two nodes, circular" << endl;
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    node1->next = node2;
    node2->next = node1;

    check(isCircularList(node1) == true, "Two-node circular list should return true");

    node2->next = NULL;
    freeList(node1);
}

// ==================== Combined / Integration Tests ====================

void test_insertAndDelete_combined() {
    cout << "[Test] Combined - insert at head/tail then delete" << endl;
    Node* node1 = new Node(50);
    Node* head = node1;
    Node* tail = node1;

    insertAtHead(head, 40);
    insertAtHead(head, 30);
    insertAtTail(tail, 60);
    insertAtTail(tail, 70);
    // List: 30 -> 40 -> 50 -> 60 -> 70

    vector<int> expected1 = {30, 40, 50, 60, 70};
    check(toVector(head) == expected1, "List should be [30, 40, 50, 60, 70]");

    deleteNode(1, head); // 40 -> 50 -> 60 -> 70
    deleteNode(4, head); // 40 -> 50 -> 60

    vector<int> expected2 = {40, 50, 60};
    check(toVector(head) == expected2, "After deletes: [40, 50, 60]");
    check(listLength(head) == 3, "List length should be 3");

    freeList(head);
}

void test_insertAtPosition_andDelete_combined() {
    cout << "[Test] Combined - insertAtPosition and deleteNode" << endl;
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    insertAtTail(tail, 40);
    // 10 -> 40
    insertAtPosition(tail, head, 2, 20);
    // 10 -> 20 -> 40
    insertAtPosition(tail, head, 3, 30);
    // 10 -> 20 -> 30 -> 40

    vector<int> expected = {10, 20, 30, 40};
    check(toVector(head) == expected, "List should be [10, 20, 30, 40]");

    deleteNode(2, head); // 10 -> 30 -> 40
    vector<int> expected2 = {10, 30, 40};
    check(toVector(head) == expected2, "After deleting pos 2: [10, 30, 40]");

    insertAtPosition(tail, head, 2, 25);
    // 10 -> 25 -> 30 -> 40
    vector<int> expected3 = {10, 25, 30, 40};
    check(toVector(head) == expected3, "After re-insert at pos 2: [10, 25, 30, 40]");

    freeList(head);
}

void test_buildLargeList() {
    cout << "[Test] Stress - build a list of 100 elements" << endl;
    Node* node1 = new Node(0);
    Node* head = node1;
    Node* tail = node1;

    for(int i = 1; i < 100; i++) {
        insertAtTail(tail, i);
    }

    check(listLength(head) == 100, "List length should be 100");
    check(head->data == 0, "Head should be 0");
    check(tail->data == 99, "Tail should be 99");

    // Verify sequential order
    Node* temp = head;
    bool ordered = true;
    for(int i = 0; i < 100; i++) {
        if(temp->data != i) {
            ordered = false;
            break;
        }
        temp = temp->next;
    }
    check(ordered, "All 100 elements should be in order 0..99");
    check(temp == NULL, "After traversing 100 nodes, next should be NULL");

    freeList(head);
}

// ==================== Main ====================

int main() {
    cout << "========================================" << endl;
    cout << " Singly Linked List - Comprehensive Tests" << endl;
    cout << "========================================" << endl;
    cout << endl;

    // insertAtHead tests
    cout << "--- insertAtHead ---" << endl;
    test_insertAtHead_singleElement();
    test_insertAtHead_multipleElements();
    test_insertAtHead_intoEmptyLikeList();
    test_insertAtHead_negativeValues();
    test_insertAtHead_largeValue();
    cout << endl;

    // insertAtTail tests
    cout << "--- insertAtTail ---" << endl;
    test_insertAtTail_singleAppend();
    test_insertAtTail_multipleAppends();
    test_insertAtTail_negativeValues();
    test_insertAtTail_zeroValue();
    cout << endl;

    // insertAtPosition tests
    cout << "--- insertAtPosition ---" << endl;
    test_insertAtPosition_atStart();
    test_insertAtPosition_atEnd();
    test_insertAtPosition_inMiddle();
    test_insertAtPosition_multipleMiddleInserts();
    cout << endl;

    // deleteNode tests
    cout << "--- deleteNode ---" << endl;
    test_deleteNode_firstNode();
    test_deleteNode_lastNode();
    test_deleteNode_middleNode();
    test_deleteNode_singleNodeList();
    test_deleteNode_multipleDeletes();
    test_deleteNode_twoNodeList_deleteFirst();
    test_deleteNode_twoNodeList_deleteSecond();
    cout << endl;

    // isCircularList tests
    cout << "--- isCircularList ---" << endl;
    test_isCircularList_nullList();
    test_isCircularList_singleNode_notCircular();
    test_isCircularList_singleNode_circular();
    test_isCircularList_multipleNodes_notCircular();
    test_isCircularList_multipleNodes_circular();
    test_isCircularList_twoNodes_circular();
    cout << endl;

    // Combined / Integration tests
    cout << "--- Combined / Integration ---" << endl;
    test_insertAndDelete_combined();
    test_insertAtPosition_andDelete_combined();
    test_buildLargeList();
    cout << endl;

    // Summary
    cout << "========================================" << endl;
    cout << " Results: " << passed << " passed, " << failed << " failed" << endl;
    cout << "========================================" << endl;

    return (failed > 0) ? 1 : 0;
}
