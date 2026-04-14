#include<iostream>
#include<cassert>
#include<map>
#include<vector>
using namespace std;

// ==================== Node & Functions Under Test ====================

class Node {
    public:
    int data;
    Node* next;

    Node(int d) {
        this->data = d;
        this->next = NULL;
    }

    // Simple destructor for test safety
    ~Node() {
        // intentionally left simple to avoid recursive deletes
    }
};

void insertNode(Node* &tail, int element, int d) {
    // empty list
    if(tail == NULL) {
        Node* newNode = new Node(d);
        tail = newNode;
        newNode -> next = newNode;
    }
    else {
        // non-empty list
        // assuming that the element is present in the list
        Node* curr = tail;

        while(curr->data != element) {
            curr = curr -> next;
        }

        // element found -> curr is representing element wala node
        Node* temp = new Node(d);
        temp -> next = curr -> next;
        curr -> next = temp;
    }
}

void deleteNode(Node* &tail, int value) {
    // empty list
    if(tail == NULL) {
        cout << " List is empty, please check again" << endl;
        return;
    }
    else {
        // non-empty
        // assuming that "value" is present in the Linked List
        Node* prev = tail;
        Node* curr = prev -> next;

        while(curr -> data != value) {
            prev = curr;
            curr = curr -> next;
        }

        prev -> next = curr -> next;

        // 1 Node Linked List
        if(curr == prev) {
            tail = NULL;
        }
        // >=2 Node linked list
        else if(tail == curr) {
            tail = prev;
        }

        curr -> next = NULL;
        delete curr;
    }
}

bool isCircularList(Node* head) {
    // empty list
    if(head == NULL) {
        return true;
    }

    Node* temp = head -> next;
    while(temp != NULL && temp != head) {
        temp = temp -> next;
    }

    if(temp == head) {
        return true;
    }

    return false;
}

bool detectLoop(Node* head) {
    if(head == NULL)
        return false;

    map<Node*, bool> visited;

    Node* temp = head;

    while(temp != NULL) {
        // cycle is present
        if(visited[temp] == true) {
            return true;
        }

        visited[temp] = true;
        temp = temp -> next;
    }
    return false;
}

// ==================== Test Helpers ====================

// Collect circular list values into a vector starting from tail->next (head)
vector<int> circularToVector(Node* tail) {
    vector<int> result;
    if(tail == NULL) return result;

    Node* start = tail->next;
    Node* temp = start;
    do {
        result.push_back(temp->data);
        temp = temp->next;
    } while(temp != start);
    return result;
}

int circularLength(Node* tail) {
    if(tail == NULL) return 0;

    int count = 0;
    Node* start = tail->next;
    Node* temp = start;
    do {
        count++;
        temp = temp->next;
    } while(temp != start);
    return count;
}

// Free circular list nodes safely
void freeCircularList(Node* &tail) {
    if(tail == NULL) return;

    Node* start = tail->next;
    tail->next = NULL; // break the cycle

    Node* temp = start;
    while(temp != NULL) {
        Node* next = temp->next;
        temp->next = NULL;
        delete temp;
        temp = next;
    }
    tail = NULL;
}

// Verify the list is actually circular (last node points back to first)
bool verifyCircular(Node* tail) {
    if(tail == NULL) return true; // empty is considered OK
    Node* start = tail->next;
    Node* temp = start;
    int safety = 10000; // prevent infinite loop in broken lists
    do {
        temp = temp->next;
        safety--;
        if(safety <= 0) return false;
    } while(temp != start);
    return true;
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

// ==================== insertNode Tests ====================

void test_insertNode_emptyList() {
    cout << "[Test] insertNode - into empty list" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);

    check(tail != NULL, "Tail should not be NULL");
    check(tail->data == 10, "Tail data should be 10");
    check(tail->next == tail, "Single node should point to itself");
    check(verifyCircular(tail), "List should be circular");
    check(circularLength(tail) == 1, "List length should be 1");
    freeCircularList(tail);
}

void test_insertNode_afterElement_twoNodes() {
    cout << "[Test] insertNode - insert second node after first" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);   // tail=10, 10->10
    insertNode(tail, 10, 20);  // tail=10, 10->20->10

    check(circularLength(tail) == 2, "List length should be 2");
    vector<int> expected = {20, 10};
    check(circularToVector(tail) == expected, "Traversal from tail->next should be [20, 10]");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_insertNode_buildChain() {
    cout << "[Test] insertNode - build chain of 5 nodes" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 3);    // tail=3, 3->3
    insertNode(tail, 3, 5);    // tail=3, 3->5->3
    insertNode(tail, 5, 7);    // tail=3, 3->5->7->3
    insertNode(tail, 7, 9);    // tail=3, 3->5->7->9->3
    insertNode(tail, 9, 11);   // tail=3, 3->5->7->9->11->3

    check(circularLength(tail) == 5, "List length should be 5");
    // tail->next = 5, so traversal: [5, 7, 9, 11, 3]
    vector<int> expected = {5, 7, 9, 11, 3};
    check(circularToVector(tail) == expected, "Traversal from tail->next should be [5, 7, 9, 11, 3]");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_insertNode_insertInMiddle() {
    cout << "[Test] insertNode - insert in the middle" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);    // tail=10, 10->10
    insertNode(tail, 10, 30);   // tail=10, 10->30->10
    insertNode(tail, 10, 20);   // insert 20 after 10: 10->20->30->10

    // tail->next = 20, traversal: [20, 30, 10]
    vector<int> expected = {20, 30, 10};
    check(circularToVector(tail) == expected, "Traversal from tail->next should be [20, 30, 10]");
    check(circularLength(tail) == 3, "List length should be 3");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_insertNode_insertAfterTail() {
    cout << "[Test] insertNode - insert after the tail node" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    insertNode(tail, 20, 30);
    // tail is still the first node (10), list goes: 10 -> 20 -> 30 -> back to 10
    // Now insert after 30 (which is the last inserted but not tail)
    insertNode(tail, 30, 40);

    check(circularLength(tail) == 4, "List length should be 4");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_insertNode_negativeValues() {
    cout << "[Test] insertNode - negative values" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, -10);   // tail=-10, -10->-10
    insertNode(tail, -10, -20); // tail=-10, -10->-20->-10
    insertNode(tail, -20, -30); // tail=-10, -10->-20->-30->-10

    check(circularLength(tail) == 3, "List length should be 3");
    // tail->next = -20, traversal: [-20, -30, -10]
    vector<int> expected = {-20, -30, -10};
    check(circularToVector(tail) == expected, "Traversal from tail->next should be [-20, -30, -10]");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_insertNode_duplicateValues() {
    cout << "[Test] insertNode - duplicate data values" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 5);
    insertNode(tail, 5, 5); // insert another 5 after the first 5

    check(circularLength(tail) == 2, "List length should be 2");
    vector<int> expected = {5, 5};
    check(circularToVector(tail) == expected, "List should be [5, 5]");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

// ==================== deleteNode Tests ====================

void test_deleteNode_emptyList() {
    cout << "[Test] deleteNode - from empty list" << endl;
    Node* tail = NULL;

    // Should print "List is empty" and not crash
    deleteNode(tail, 10);

    check(tail == NULL, "Tail should still be NULL");
}

void test_deleteNode_singleNode() {
    cout << "[Test] deleteNode - single node list" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 42);
    // List: [42] (circular, points to itself)

    deleteNode(tail, 42);

    check(tail == NULL, "Tail should be NULL after deleting only node");
}

void test_deleteNode_headNode() {
    cout << "[Test] deleteNode - delete head (non-tail) node" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    insertNode(tail, 20, 30);
    // tail = 10, list: 10 -> 20 -> 30 -> 10
    // Head (tail->next) = 20 for the original structure
    // Actually tail is the first inserted node pointing to itself initially,
    // then 20 was inserted after 10, so: 10 -> 20 -> 10
    // then 30 after 20: 10 -> 20 -> 30 -> 10
    // tail = 10

    deleteNode(tail, 20);
    // List: 10 -> 30 -> 10

    check(circularLength(tail) == 2, "List length should be 2");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_deleteNode_tailNode() {
    cout << "[Test] deleteNode - delete the tail node" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    insertNode(tail, 20, 30);
    // tail = 10, list: 10 -> 20 -> 30 -> 10

    deleteNode(tail, 10); // delete the tail itself
    // tail should now point to 30 (the prev node)

    check(tail != NULL, "Tail should not be NULL");
    check(circularLength(tail) == 2, "List length should be 2");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_deleteNode_middleNode() {
    cout << "[Test] deleteNode - delete middle node from 4-node list" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    insertNode(tail, 20, 30);
    insertNode(tail, 30, 40);
    // tail = 10, list: 10 -> 20 -> 30 -> 40 -> 10

    deleteNode(tail, 30);
    // List: 10 -> 20 -> 40 -> 10

    check(circularLength(tail) == 3, "List length should be 3");
    check(verifyCircular(tail), "List should be circular");
    freeCircularList(tail);
}

void test_deleteNode_twoNodes_deleteNonTail() {
    cout << "[Test] deleteNode - two nodes, delete non-tail" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    // tail = 10, list: 10 -> 20 -> 10

    deleteNode(tail, 20);

    check(tail != NULL, "Tail should not be NULL");
    check(tail->data == 10, "Remaining node should be 10");
    check(tail->next == tail, "Single node should point to itself");
    check(circularLength(tail) == 1, "List length should be 1");
    freeCircularList(tail);
}

void test_deleteNode_twoNodes_deleteTail() {
    cout << "[Test] deleteNode - two nodes, delete tail" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    // tail = 10, list: 10 -> 20 -> 10

    deleteNode(tail, 10);

    check(tail != NULL, "Tail should not be NULL");
    check(tail->data == 20, "Remaining node should be 20");
    check(tail->next == tail, "Single node should point to itself");
    check(circularLength(tail) == 1, "List length should be 1");
    freeCircularList(tail);
}

void test_deleteNode_multipleDeletes() {
    cout << "[Test] deleteNode - successive deletes until empty" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 1);
    insertNode(tail, 1, 2);
    insertNode(tail, 2, 3);
    // tail = 1, list: 1 -> 2 -> 3 -> 1

    deleteNode(tail, 2); // 1 -> 3 -> 1
    check(circularLength(tail) == 2, "After first delete: length 2");
    check(verifyCircular(tail), "Should be circular after first delete");

    deleteNode(tail, 3); // 1 -> 1
    check(circularLength(tail) == 1, "After second delete: length 1");
    check(tail->next == tail, "Single node should point to itself");

    deleteNode(tail, 1); // empty
    check(tail == NULL, "After third delete: tail should be NULL");
}

// ==================== isCircularList Tests ====================

void test_isCircularList_emptyList() {
    cout << "[Test] isCircularList - empty (NULL) list" << endl;
    Node* head = NULL;
    check(isCircularList(head) == true, "Empty list should return true");
}

void test_isCircularList_singleNode_circular() {
    cout << "[Test] isCircularList - single node, circular" << endl;
    Node* head = new Node(10);
    head->next = head;

    check(isCircularList(head) == true, "Single circular node should return true");

    head->next = NULL;
    delete head;
}

void test_isCircularList_singleNode_notCircular() {
    cout << "[Test] isCircularList - single node, not circular" << endl;
    Node* head = new Node(10);

    check(isCircularList(head) == false, "Single non-circular node should return false");
    delete head;
}

void test_isCircularList_multipleNodes_circular() {
    cout << "[Test] isCircularList - 3 nodes, circular" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    insertNode(tail, 20, 30);
    // This is a proper circular list by construction

    Node* head = tail->next; // head of the circular list
    check(isCircularList(head) == true, "Circular list should return true");
    freeCircularList(tail);
}

void test_isCircularList_multipleNodes_notCircular() {
    cout << "[Test] isCircularList - 3 nodes, not circular (broken)" << endl;
    Node* node1 = new Node(10);
    Node* node2 = new Node(20);
    Node* node3 = new Node(30);
    node1->next = node2;
    node2->next = node3;
    node3->next = NULL; // not circular

    check(isCircularList(node1) == false, "Non-circular list should return false");

    // clean up
    delete node3;
    delete node2;
    delete node1;
}

void test_isCircularList_twoNodes_circular() {
    cout << "[Test] isCircularList - 2 nodes, circular" << endl;
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    node1->next = node2;
    node2->next = node1;

    check(isCircularList(node1) == true, "Two-node circular list should return true");

    node2->next = NULL;
    delete node2;
    delete node1;
}

void test_isCircularList_afterInsertAndDelete() {
    cout << "[Test] isCircularList - after insert and delete operations" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);
    insertNode(tail, 10, 20);
    insertNode(tail, 20, 30);
    deleteNode(tail, 20);
    // Should still be circular: 10 -> 30 -> 10

    Node* head = tail->next;
    check(isCircularList(head) == true, "List should still be circular after delete");
    freeCircularList(tail);
}

// ==================== Combined / Integration Tests ====================

void test_insertAndDelete_combined() {
    cout << "[Test] Combined - insert multiple, delete multiple, verify circularity" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 5);
    insertNode(tail, 5, 10);
    insertNode(tail, 10, 15);
    insertNode(tail, 15, 20);
    insertNode(tail, 20, 25);
    // tail = 5, list: 5 -> 10 -> 15 -> 20 -> 25 -> 5

    check(circularLength(tail) == 5, "Initial length should be 5");
    check(verifyCircular(tail), "Should be circular initially");

    deleteNode(tail, 15);
    check(circularLength(tail) == 4, "After deleting 15: length 4");
    check(verifyCircular(tail), "Should be circular after deleting 15");

    deleteNode(tail, 5); // delete tail
    check(circularLength(tail) == 3, "After deleting 5 (tail): length 3");
    check(verifyCircular(tail), "Should be circular after deleting tail");

    deleteNode(tail, 25);
    check(circularLength(tail) == 2, "After deleting 25: length 2");
    check(verifyCircular(tail), "Should be circular after deleting 25");

    freeCircularList(tail);
}

void test_insertInMiddle_thenDeleteAll() {
    cout << "[Test] Combined - insert in middle, then delete all" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 10);    // tail=10, 10->10
    insertNode(tail, 10, 30);   // tail=10, 10->30->10
    insertNode(tail, 10, 20);   // insert 20 after 10: 10->20->30->10

    // tail->next = 20, traversal: [20, 30, 10]
    vector<int> expected = {20, 30, 10};
    check(circularToVector(tail) == expected, "Traversal from tail->next should be [20, 30, 10]");

    deleteNode(tail, 20);
    deleteNode(tail, 30);
    check(circularLength(tail) == 1, "After two deletes: length 1");
    check(tail->next == tail, "Single node should point to itself");

    deleteNode(tail, 10);
    check(tail == NULL, "After deleting all: tail should be NULL");
}

void test_stressTest_buildLargeCircularList() {
    cout << "[Test] Stress - build circular list of 100 elements" << endl;
    Node* tail = NULL;

    insertNode(tail, 0, 0);
    for(int i = 1; i < 100; i++) {
        // Insert each new element after the previously inserted one
        insertNode(tail, i - 1, i);
    }

    check(circularLength(tail) == 100, "List length should be 100");
    check(verifyCircular(tail), "List should be circular");

    // Verify all elements are present
    // tail=0, tail->next=1, traversal: [1, 2, ..., 99, 0]
    vector<int> values = circularToVector(tail);
    bool allPresent = (values.size() == 100);
    if(allPresent) {
        for(int i = 0; i < 99; i++) {
            if(values[i] != i + 1) {
                allPresent = false;
                break;
            }
        }
        if(values[99] != 0) allPresent = false;
    }
    check(allPresent, "All 100 elements should be present (traversal: [1..99, 0])");

    freeCircularList(tail);
}

// ==================== Main ====================

int main() {
    cout << "==========================================" << endl;
    cout << " Circular Linked List - Comprehensive Tests" << endl;
    cout << "==========================================" << endl;
    cout << endl;

    // insertNode tests
    cout << "--- insertNode ---" << endl;
    test_insertNode_emptyList();
    test_insertNode_afterElement_twoNodes();
    test_insertNode_buildChain();
    test_insertNode_insertInMiddle();
    test_insertNode_insertAfterTail();
    test_insertNode_negativeValues();
    test_insertNode_duplicateValues();
    cout << endl;

    // deleteNode tests
    cout << "--- deleteNode ---" << endl;
    test_deleteNode_emptyList();
    test_deleteNode_singleNode();
    test_deleteNode_headNode();
    test_deleteNode_tailNode();
    test_deleteNode_middleNode();
    test_deleteNode_twoNodes_deleteNonTail();
    test_deleteNode_twoNodes_deleteTail();
    test_deleteNode_multipleDeletes();
    cout << endl;

    // isCircularList tests
    cout << "--- isCircularList ---" << endl;
    test_isCircularList_emptyList();
    test_isCircularList_singleNode_circular();
    test_isCircularList_singleNode_notCircular();
    test_isCircularList_multipleNodes_circular();
    test_isCircularList_multipleNodes_notCircular();
    test_isCircularList_twoNodes_circular();
    test_isCircularList_afterInsertAndDelete();
    cout << endl;

    // Combined / Integration tests
    cout << "--- Combined / Integration ---" << endl;
    test_insertAndDelete_combined();
    test_insertInMiddle_thenDeleteAll();
    test_stressTest_buildLargeCircularList();
    cout << endl;

    // Summary
    cout << "==========================================" << endl;
    cout << " Results: " << passed << " passed, " << failed << " failed" << endl;
    cout << "==========================================" << endl;

    return (failed > 0) ? 1 : 0;
}
