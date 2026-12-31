#include "purgatory.h"

namespace purgatory {

/*
 *  using two pointers algorithm here because we can break the problem into
 * simulates two runners on a track, if the track loops, they'll meet eventually
 *  T: O(n), S: O(1)
 */
bool Purgatory::hasCycle(ListNode *head) {
  if (!head)
    return false;

  ListNode *slow = head;
  ListNode *fast = head->next;

  size_t power = 1;
  size_t length = 1;

  while (fast) {
    if (slow == fast)
      return true;

    if (length == power) {
      slow = fast;
      power *= 2;
      length = 0;
    }

    fast = fast->next;
    ++length;
  }

  return false;
}

/*
 *  using two pointer traversal + carry propagation approach here because we can
 * break the problem into repeated single-digit additions, each iteration
 * depends only on the previous carry. T: O(max(m, n)), S: O(max(m, n))
 */
ListNode *Purgatory::addTwoNumber(ListNode *l1, ListNode *l2) {
  ListNode dummy(0);
  ListNode *tail = &dummy;

  int carry = 0;

  while (l1 || l2 || carry) {
    int sum = carry;

    if (l1) {
      sum += l1->val;
      l1 = l1->next;
    }

    if (l2) {
      sum += l2->val;
      l2 = l2->next;
    }

    carry = (sum >= 10);
    sum -= carry * 10;

    ListNode *node = new ListNode(sum);
    tail->next = node;
    tail = node;
  }

  return dummy.next;
}

/*
 *  using the dummy-node + two-pointer pattern here because we can break the
 * problem into ... two parts
 *  - maintain a fixed gap of n between two pointers
 *  - use that gap to locate the node before the target in one pass.
 *  T: O(n), S: O(1)
 */
ListNode *Purgatory::removeNthFromEnd(ListNode *head, int n) {
  if (n <= 0)
    return head;

  ListNode dummy(0);
  dummy.next = head;

  ListNode *fast = &dummy;
  ListNode *slow = &dummy;

  for (int i = 0; i <= n; ++i) {
    if (!fast)
      return head;

    fast = fast->next;
  }

  // cpu pipeline
  while (fast) {
    fast = fast->next;
    slow = slow->next;
  }

  // cpu pipeline
  ListNode *toDelete = slow->next;
  slow->next = toDelete->next;
  delete toDelete;

  return dummy.next;
}

/*
 *  using dummy node and iterative reversal here because we can break the list
 * into chunks of k nodes and reverse pointers in-place T: O(n), S: O(1)
 */
ListNode *Purgatory::reverseKGroup(ListNode *head, int k) {
  if (!head || k <= 1)
    return head;

  ListNode dummy(0);
  dummy.next = head;

  ListNode *groupPrev = &dummy;
  ListNode *groupTail = head;

  // branch prediction
  while (groupTail) {
    ListNode *groupNext = groupTail;
    int count = 0;

    for (; count < k && groupNext; ++count) {
      groupNext = groupNext->next;
    }

    if (count != k)
      break;

    // register vs memory
    ListNode *prev = groupNext;
    ListNode *curr = groupTail;

    for (int i = 0; i < k; ++i) {
      ListNode *next = curr->next;
      curr->next = prev;
      prev = curr;
      curr = next;
    }

    // cpu pipeline
    groupPrev->next = prev;
    groupPrev = groupTail;
    groupTail = groupNext;
  }

  return dummy.next;
}

bool Purgatory::isPalindromeLinkedList(ListNode *head) {
  if (!head || !head->next)
    return true;

  // register vs memory
  ListNode *slow = head, *fast = head;

  while (fast->next && fast->next->next) {
    slow = slow->next;
    fast = fast->next->next;
  }

  ListNode *second = slow->next;
  ListNode *prev = nullptr;

  while (second) {
    ListNode *next = second->next;
    second->next = prev;
    prev = second;
    second = next;
  }

  // register vs memory
  ListNode *left = head;
  second = prev;
  prev = nullptr;

  bool result = true;

  while (second) {
    result &= (left->val == second->val);

    ListNode *next = second->next;
    second->next = prev;

    prev = second;
    second = next;
    left = left->next;
  }

  return result;
}

ListNode *Purgatory::swapPairs(ListNode *head) {
  ListNode dummy(0);
  ListNode *prev = &dummy;
  ListNode *first = head;

  while (first && first->next) {
    // branch prediction
    ListNode *second = first->next;
    ListNode *nextPair = second->next;

    prev->next = second;
    second->next = first;

    prev = first;
    first = nextPair;
  }

  prev->next = first;

  return dummy.next;
}

ListNode *Purgatory::reorderList(ListNode *head) {
  if (!head || !head->next)
    return head;

  // register vs memory
  ListNode *slow = head, *fast = head;

  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
  }

  ListNode *prev = nullptr, *curr = slow;
  while (curr) {
    ListNode *next = curr->next;
    curr->next = prev;
    prev = curr;
    curr = next;
  }

  // register vs memory
  ListNode *left = head, *right = prev;

  while (right && right->next) {
    ListNode *leftNext = left->next;
    ListNode *rightNext = right->next;

    left->next = right;
    right->next = leftNext;

    left = leftNext;
    right = rightNext;
  }

  return head;
}

int Purgatory::numComponents(ListNode *head, const vector<int> &nums) {
  if (!head || nums.empty())
    return 0;

  constexpr int MAX_NODES = 10000;
  uint8_t selected[MAX_NODES] = {};

  for (int num : nums) {
    selected[num] = 1;
  }

  int componentCount = 0;
  unsigned int prev = 0;

  for (ListNode *curr = head; curr; curr = curr->next) {
    const unsigned int currSelected = selected[curr->val];

    componentCount += currSelected & (prev ^ 1U);
    prev = currSelected;
  }

  return componentCount;
}

vector<int> Purgatory::nodesBetweenCriticalPoints(ListNode *head) {
  if (!head || !head->next)
    return {-1, -1};

  int index = 2;
  int first = -1;
  int last = -1;
  int minDistance = INT_MAX;

  ListNode *curr = head->next;
  int currVal = curr->val;
  const int headVal = head->val;

  int prevSlope = (currVal > headVal) - (currVal < headVal);

  for (ListNode *next = curr->next; next; next = next->next) {
    const int nextVal = next->val;

    const int slope = (nextVal > currVal) - (nextVal < currVal);

    if ((prevSlope * slope) < 0) {
      if (last == -1)
        first = index;
      else
        minDistance = min(minDistance, index - last);

      last = index;
    }

    prevSlope = slope;
    currVal = nextVal;
    ++index;
  }

  if (first == last)
    return {-1, -1};

  return {minDistance, last - first};
}

ListNode *Purgatory::removeNodes(ListNode *head) {
  if (!head || !head->next)
    return head;

  ListNode *prev = nullptr;
  ListNode *curr = head;

  while (curr) {
    ListNode *next = curr->next;
    curr->next = prev;
    prev = curr;
    curr = next;
  }

  ListNode *result = prev;
  if (!result)
    return nullptr;

  int maxValue = result->val;

  curr = result->next;
  result->next = nullptr;

  while (curr) {
    // register vs memory
    ListNode *next = curr->next;
    const int value = curr->val;

    if (value >= maxValue) {
      maxValue = value;
      curr->next = result;
      result = curr;
    }

    curr = next;
  }

  return result;
}

ListNode *Purgatory::doubleIt(ListNode *head) {
  if (!head)
    return nullptr;

  ListNode *curr = head;
  int value = curr->val;

  if (value >= 5)
    head = new ListNode(0, head);

  ListNode *next = curr->next;

  while (next) {
    const int nextValue = next->val;

    // register vs memory
    int doubleValue = (value << 1) + (nextValue >= 5);

    curr->val = doubleValue - ((value >= 5) ? 10 : 0);

    value = nextValue;
    curr = next;
    next = curr->next;
  }

  curr->val = (value << 1) - ((value >= 5) ? 10 : 0);

  return head;
}

ListNode *Purgatory::middleNode(ListNode *head) {
  // register vs memory
  ListNode *first = head;
  ListNode *second = head;
  ListNode *next = nullptr;

  while (second && (next = second->next)) {
    first = first->next;
    second = next->next;
  }

  return first;
}

ListNode *Purgatory::mergeNodes(ListNode *head) {
  // register vs memory
  ListNode *result = head->next;
  ListNode *write = head;
  ListNode *curr = result;

  int sum = 0;

  while (curr) {
    const int value = curr->val;
    ListNode *next = curr->next;

    if (value != 0) {
      sum += value;
    } else {
      write = write->next;
      write->val = sum;
      sum = 0;
    }

    curr = next;
  }

  write->next = nullptr;
  return result;
}

ListNode *Purgatory::insertGreatestCommonDivisors(ListNode *head) {
  if (!head)
    return nullptr;

  ListNode *curr = head;

  while (ListNode *next = curr->next) {
    // register vs memory
    int a = curr->val;
    int b = next->val;

    while (b) {
      int remainder = a % b;
      a = b;
      b = remainder;
    }

    curr->next = new ListNode(a, next);
    curr = next;
  }

  return head;
}

ListNode *Purgatory::deleteDuplicates(ListNode *head) {
  ListNode *start = head;

  while (start && start->next) {
    // register vs memory
    ListNode *nextNode = start->next;

    if (start->val == nextNode->val) {
      start->next = nextNode->next;
      delete nextNode;
    } else {
      start = nextNode;
    }
  }

  return head;
}

ListNode *Purgatory::mergeInBetween(ListNode *list1, int a, int b,
                                    ListNode *list2) {
  ListNode *before = list1;
  // branch prediction
  for (int i = 0; i < a - 1; ++i) {
    before = before->next;
  }

  ListNode *after = before;
  // branch prediction
  for (int i = 0; i < b - a + 2; ++i) {
    after = after->next;
  }

  ListNode *tail = list2;
  while (ListNode *next = tail->next)
    tail = next;

  before->next = list2;
  tail->next = after;

  return list1;
}

ListNode *Purgatory::modifiedList(const vector<int> &nums, ListNode *head) {

  // cache behavior
  vector<bool> remove(100001, false);

  for (const int num : nums)
    remove[num] = true;

  ListNode dummy(0, head);
  ListNode *tail = &dummy;
  ListNode *curr = head;

  while (curr != nullptr) {
    ListNode *next = curr->next;

    // register vs memory
    if (remove[curr->val]) {
      tail->next = next;
    } else {
      tail = curr;
    }

    curr = next;
  }

  return dummy.next;
}

vector<int> Purgatory::nextLargerNodes(ListNode *head) {
  // cache behavior
  vector<int> result;

  for (const ListNode *node = head; node != nullptr; node = node->next) {
    result.push_back(node->val);
  }

  // register vs memory
  vector<int> candidates;
  candidates.reserve(result.size());

  for (size_t remaining = result.size(); remaining != 0; --remaining) {
    const size_t i = remaining - 1;

    // register vs memory
    const int curr = result[i];

    while (!candidates.empty() && candidates.back() <= curr) {
      candidates.pop_back();
    }

    result[i] = candidates.empty() ? 0 : candidates.back();

    candidates.push_back(curr);
  }

  return result;
}

ListNode *Purgatory::removeElements(ListNode *head, int val) {
  ListNode dummy(0);
  dummy.next = head;
  ListNode *prev = &dummy;
  ListNode *curr = head;

  while (curr != nullptr) {
    // register vs memory
    ListNode *nextNode = curr->next;

    if (curr->val == val) {
      prev->next = nextNode;
      delete curr;
    } else {
      prev = curr;
    }

    curr = nextNode;
  }

  return dummy.next;
}

ListNode *Purgatory::reverseEvenLengthGroups(ListNode *head) {
  if (head == nullptr)
    return nullptr;

  ListNode *prevTail = head;
  ListNode *groupHead = head->next;

  // branch prediction
  for (size_t groupSize = 2; groupHead != nullptr; ++groupSize) {
    ListNode *groupTail = groupHead;
    ListNode *nextGroup = groupHead;

    int count = 0;

    while (nextGroup != nullptr && count < groupSize) {
      groupTail = nextGroup;
      nextGroup = nextGroup->next;
      ++count;
    }

    // branch prediction
    if ((count & 1U) == 0U) {
      ListNode *prev = nextGroup;
      ListNode *curr = groupHead;

      while (curr != nextGroup) {
        ListNode *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
      }

      prevTail->next = prev;
      prevTail = groupHead;
    } else {
      prevTail = groupTail;
    }
    groupHead = nextGroup;
  }
  return head;
}

int Purgatory::getDecimalValue(ListNode *head) {
  int result = 0;

  while (head) {
    result = (result << 1) | head->val;
    head = head->next;
  }

  return result;
}

ListNode *Purgatory::insertionSortList(ListNode *head) {
  if (head == nullptr || head->next == nullptr)
    return head;

  ListNode dummy(0);
  dummy.next = head;

  ListNode *sortedTail = head;

  ListNode *searchHint = &dummy;
  ListNode *curr = head->next;

  while (curr != nullptr) {
    ListNode *nextUnsorted = curr->next;
    const int value = curr->val;

    if (sortedTail->val <= value) {
      searchHint = sortedTail;
      sortedTail = curr;
    } else {
      // branch prediction
      ListNode *prev = searchHint;

      if (prev != &dummy || prev->val > value) {
        prev = &dummy;
      }

      ListNode *position = prev->next;

      while (position->val <= value) {
        prev = position;
        position = position->next;
      }

      sortedTail->next = nextUnsorted;
      curr->next = position;
      prev->next = curr;

      searchHint = prev;
    }

    curr = nextUnsorted;
  }

  return dummy.next;
}

} // namespace purgatory
