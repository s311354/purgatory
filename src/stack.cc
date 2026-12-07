#include "purgatory.h"

namespace purgatory {

/*
 *  using a stack-based solution here because parentheses matching is naturally
 * Last In First Out T: O(n), S: O(n)
 */
bool Purgatory::isValid(string s) {
  const size_t n = s.size();

  if (n & 1U)
    return false;

  size_t top = 0;

  for (size_t i = 0; i < n; ++i) {
    const char c = s[i];
    char expected;

    switch (c) {
    case '(':
    case '[':
    case '{':
      s[top++] = c;
      continue;

    case ')':
      expected = '(';
      break;
    case ']':
      expected = '[';
      break;
    case '}':
      expected = '{';
      break;

    default:
      return false;
    }

    if (top == 0 || s[--top] != expected)
      return false;
  }

  return top == 0;
}

/*
 *  using a stack-based solution here because it naturally models directory
 * traversal. This problem can be broken down into tokenizing by /, then
 * applying rules for ".", "..", and normal names. T: O(n), S: O(n)
 */
string Purgatory::simplifyPath(string path) {

  const size_t n = path.size();
  size_t read = 0;
  size_t write = 0;

  // cpu pipeline
  while (read < n) {
    while (read < n && path[read] == '/')
      ++read;
    const size_t start = read;

    while (read < n && path[read] != '/')
      ++read;
    const size_t len = read - start;

    if (len == 0 || (len == 1 && path[start] == '.'))
      continue;

    // branch prediction
    if (len == 2 && path[start] == '.' && path[start + 1] == '.') {
      while (write > 0 && path[write - 1] != '/')
        --write;

      if (write > 0)
        --write;

      continue;
    }

    path[write++] = '/';
    memmove(&path[write], &path[start], len);
    write += len;
  }

  if (write == 0)
    return "/";

  path.resize(write);
  return path;
}

/*
 *  using a stack-based evaluation here because RPN naturally maps to push/pop
 * operations T: O(n), S: O(n)
 */
int Purgatory::evalRPN(const vector<string> &tokens) {
  // cache behavior
  vector<int> st;
  st.reserve(tokens.size() / 2 + 1);

  for (const string &tok : tokens) {
    // branch prediction
    if (tok.size() == 1) {
      const char op = tok[0];

      if (op == '+' || op == '-' || op == '*' || op == '/') {
        const int rhs = st.back();
        st.pop_back();
        int &lhs = st.back();

        switch (op) {
        case '+':
          lhs += rhs;
          break;
        case '-':
          lhs -= rhs;
          break;
        case '*':
          lhs *= rhs;
          break;
        default:
          lhs /= rhs;
          break;
        }

        continue;
      }
    }

    const char *p = tok.data();
    const char *end = p + tok.size();

    const bool negative = (*p == '-');
    p += negative;

    int value = 0;

    while (p != end) {
      value = value * 10 - (*p++ - '0');
    }

    st.push_back(negative ? value : -value);
  }

  return st.back();
}

/*
 *  using a stack to store cotext when entering parentheses here because this
 * allows linear traversal. T: O(n), S: O(n)
 */
int Purgatory::calculate(const string &s) {
  // cache behavior
  vector<int> signs;
  signs.reserve(64);
  signs.push_back(1);

  long long result = 0;
  int sign = 1;

  // cpu pipeline
  const char *p = s.data();
  const char *end = p + s.size();

  while (p < end) {
    const char c = *p;

    // branch prediction
    if (c >= '0' && c <= '9') {
      long long number = 0;

      do {
        number = number * 10 + (*p - '0');
        ++p;
      } while (p < end && *p >= '0' && *p <= '9');

      result += static_cast<long long>(sign) * number;
      continue;
    }

    if (c == '+') {
      sign = signs.back();
    } else if (c == '-') {
      sign = -signs.back();
    } else if (c == '(') {
      signs.push_back(sign);
    } else if (c == ')') {
      signs.pop_back();
    }

    ++p;
  }

  return static_cast<int>(result);
}

/*
 *  using a monotonic decreasing stack here because we can break the problem
 * into computing next greater element in linear time T: O(m + n), S: O(n)
 */
vector<int> Purgatory::nextGreaterElement(const vector<int> &nums1,
                                          const vector<int> &nums2) {
  constexpr int MAX_VALUE = 10000;
  // cache behavior
  vector<int16_t> next(MAX_VALUE + 1, -1);
  vector<int16_t> st;
  st.reserve(nums2.size());

  for (const int x : nums2) {
    // register vs memory
    while (!st.empty()) {
      const int smaller = st.back();

      if (smaller >= x)
        break;

      next[smaller] = static_cast<uint16_t>(x);
      st.pop_back();
    }

    st.push_back(static_cast<uint16_t>(x));
  }

  vector<int> result;
  result.reserve(nums1.size());

  for (int x : nums1) {
    result.push_back(next[x]);
  }

  return result;
}

/*
 *  using a greedy + monotonic stack approach here because we can break the
 * problem into pop a character if it reapears later and would lead to a smaller
 * lexicographical result. T: O(n), S: O(1)
 */
string Purgatory::removeDuplicateLetters(string s) {
  size_t n = s.size();

  // cache behavior
  size_t last[26] = {};

  for (size_t i = 0; i < n; ++i)
    last[s[i] - 'a'] = i;

  uint32_t used = 0;
  size_t write = 0;

  for (size_t read = 0; read < n; ++read) {
    const char c = s[read];
    const unsigned int index = c - 'a';
    const uint32_t bit = 1U << index;

    if (used & bit)
      continue;

    // branch prediction
    while (write != 0) {
      const char top = s[write - 1];

      if (top <= c)
        break;

      const unsigned int topIndex = top - 'a';
      if (last[topIndex] <= read)
        break;

      used &= ~(1U << topIndex);
      --write;
    }

    s[write++] = c;
    used |= bit;
  }

  s.resize(write);
  return s;
}

/*
 *  using a single pass + stack approach here becuase we cn break the expression
 * into terms. This handles operator precedence naturally. T: O(n), S: O(n)
 */
int Purgatory::calculateII(const string &s) {
  const char *p = s.data();
  const char *const end = p + s.size();

  long long result = 0;
  long long last = 0;
  char op = '+';

  while (p != end) {
    const char c = *p;

    if (c == ' ') {
      ++p;
      continue;
    }

    if (static_cast<unsigned>(c - '0') >= 10U) {
      op = c;
      ++p;
      continue;
    }

    long long number = 0;

    do {
      number = number * 10 + (*p++ - '0');
    } while (p != end && static_cast<unsigned>(*p - '0') < 10U);

    // branch prediction
    switch (op) {
    case '+':
      result += last;
      last = number;
      break;
    case '-':
      result += last;
      last = -number;
      break;
    case '*':
      last = last * number;
      break;
    case '/':
      last = last / number;
      break;
    }
  }

  return static_cast<int>(result + last);
}

/*
 *  using two-pass counter scan here
 *  T: O(n), S: O(1)
 */
int Purgatory::longestValidParentheses(string s) {
  // register vs memory
  const int n = s.size();
  int maxLen = 0;

  int balance = 0;
  int start = 0;
  for (int i = 0; i < n; ++i) {
    // register vs memory
    balance += (s[i] == '(') ? 1 : -1;

    if (balance < 0) {
      balance = 0;
      start = i + 1;
    } else if (balance == 0) {
      const int len = i - start + 1;
      if (len > maxLen)
        maxLen = len;
    }
  }

  balance = 0;
  int end = n;
  for (int i = n - 1; i >= 0; --i) {
    balance += (s[i] == ')') ? 1 : -1;

    if (balance < 0) {
      balance = 0;
      end = i;
    } else if (balance == 0) {
      const int len = end - i;
      if (len > maxLen)
        maxLen = len;
    }
  }

  return maxLen;
}

inline static int nextVisible(const char *&cursor, const char *begin) {
  size_t skip = 0;

  while (cursor != begin) {
    const unsigned char c = static_cast<unsigned char>(*--cursor);

    if (c == '#') {
      ++skip;
    } else if (skip != 0) {
      --skip;
    } else {
      return c;
    }
  }

  return -1;
}

bool Purgatory::backspaceCompare(string &s, string &t) {
  const char *const s_begin = s.data();
  const char *const t_begin = t.data();

  const char *p = s_begin + s.size();
  const char *q = t_begin + t.size();

  for (;;) {
    const int a = nextVisible(p, s_begin);
    const int b = nextVisible(q, t_begin);

    if (a != b) {
      return false;
    }

    if (a == -1)
      return true;
  }
}

int Purgatory::findUnsortedSubarray(const vector<int> &nums) {
  const int n = static_cast<int>(nums.size());

  if (n < 2)
    return 0;

  int left = n, right = -1;

  int curMax = nums[0];
  int curMin = nums[n - 1];

  for (int i = 1, j = n - 2; i < n; ++i, --j) {
    const int forward = nums[i];
    const int backward = nums[j];

    const bool leftViolation = backward > curMin;
    const bool rightViolation = forward < curMax;

    left = leftViolation ? j : left;
    right = rightViolation ? i : right;

    curMax = rightViolation ? curMax : forward;
    curMin = leftViolation ? curMin : backward;
  }

  return (right < 0) ? 0 : right - left + 1;
}

int Purgatory::carFleet(int target, vector<int> &position, vector<int> &speed) {
  const size_t n = position.size();

  if (n == 0)
    return 0;

  // cache behavior
  vector<pair<int, int>> cars;
  cars.reserve(n);

  for (int i = 0; i < n; ++i) {
    cars.emplace_back(position[i], speed[i]);
  }

  sort(cars.begin(), cars.end(),
       [](const pair<int, int> &a, const pair<int, int> &b) {
         return a.first < b.first;
       });

  int fleets = 0;
  int64_t maxDis = 0;
  int64_t maxSpeed = 1;

  const pair<int, int> *const begin = cars.data();
  const pair<int, int> *cursor = begin + n;

  while (cursor != begin) {
    --cursor;

    const int64_t distance = static_cast<int64_t>(target) - cursor->first;
    const int64_t velocity = cursor->second;

    // branch prediction
    if (fleets == 0 || distance * maxSpeed > maxDis * velocity) {
      maxDis = distance;
      maxSpeed = velocity;
      ++fleets;
    }
  }

  return fleets;
}

int Purgatory::sumSubarrayMins(vector<int> &arr) {
  const long long MOD = 1e9 + 7;

  struct Entry {
    int value;
    int count;
  };

  // cache behavior
  vector<Entry> st;
  st.reserve(arr.size());
  st.push_back({0, 0});

  int currentSum = 0;
  int64_t result = 0;

  for (const int value : arr) {
    int count = 1;

    while (st.back().value >= value) {
      const Entry top = st.back();
      st.pop_back();

      count += top.count;
      currentSum -= top.value * top.count;
    }

    st.push_back({value, count});

    currentSum += value * count;
    result += currentSum;
  }

  return static_cast<int>(result % MOD);
}

string Purgatory::removeOccurrences(const string &s, const string &part) {
  const size_t n = s.size();
  const size_t m = part.size();

  if (m == 0 || m > n)
    return s;

  vector<size_t> lps(m, 0);

  for (size_t i = 1, matched = 0; i < m; ++i) {
    while (matched != 0 && part[i] != part[matched])
      matched = lps[matched - 1];

    matched += (part[i] == part[matched]);
    lps[i] = matched;
  }

  string result;
  result.reserve(n);

  vector<size_t> states;
  states.reserve(n + 1);
  states.push_back(0);

  size_t matched = 0;

  for (const char c : s) {
    while (matched != 0 && c != part[matched])
      matched = lps[matched - 1];

    matched += (c == part[matched]);

    if (matched == m) {
      size_t size = result.size() - (m - 1);
      result.resize(size);
      states.resize(size + 1);
      matched = states.back();
    } else {
      result.push_back(c);
      states.push_back(matched);
    }
  }

  return result;
}

int Purgatory::maximumGain(string s, int x, int y) {
  const bool abFirst = x >= y;

  const char first = abFirst ? 'a' : 'b';
  const char second = abFirst ? 'b' : 'a';

  const int high = abFirst ? x : y;
  const int low = abFirst ? y : x;

  int firstCount = 0;
  int secondCount = 0;

  int highPairs = 0;
  int lowPairs = 0;

  for (const char c : s) {
    if (c == first) {
      ++firstCount;
    } else if (c == second) {
      const int matched = firstCount != 0;

      firstCount -= matched;
      secondCount += 1 - matched;
      highPairs += matched;
    } else {
      lowPairs += min(firstCount, secondCount);

      firstCount = 0;
      secondCount = 0;
    }
  }

  lowPairs += min(firstCount, secondCount);
  return highPairs * high + lowPairs * low;
}

int Purgatory::addMinimum(string word) {
  int groups = 0;
  char prev = 'c';

  for (const char current : word) {
    groups += (current <= prev);
    prev = current;
  }

  return groups * 3 - static_cast<int>(word.size());
}

long long Purgatory::calculateScore(string s) {
  const int n = static_cast<int>(s.size());

  if (n < 2)
    return 0;

  // cache behavior
  constexpr int EMPTY = -1;
  int head[26];
  fill_n(head, 26, EMPTY);

  unique_ptr<int[]> prev(new int[n]);

  long long score = 0;
  int i = 0;

  for (const char c : s) {
    const int cur = c - 'a';
    const int mirror = 25 - cur;

    // register vs memory
    const int index = head[mirror];
    if (index != EMPTY) {
      head[mirror] = prev[index];

      score += static_cast<long long>(i - index);
    } else {
      prev[i] = head[cur];
      head[cur] = i;
    }
    ++i;
  }

  return score;
}

int Purgatory::minLengthAfterRemovals(string s) {
  int balance = 0;

  for (const char c : s) {
    balance += (c == 'a');
  }

  return abs(balance - (static_cast<int>(s.size()) - balance));
}

int Purgatory::minLength(string s) {
  size_t top = 0;

  // cpu pipelie
  for (const char c : s) {
    if (top != 0) {
      const char prev = s[top - 1];

      // branch prediction
      if (((prev == 'A') && (c == 'B')) | ((prev == 'C') && (c == 'D'))) {
        --top;
        continue;
      }
    }
    s[top++] = c;
  }

  return static_cast<int>(top);
}

vector<int> Purgatory::exclusiveTime(int n, const vector<string> &logs) {
  vector<int> result(n, 0);

  vector<int> st;
  st.reserve(logs.size() / 2);
  int prevTime = 0;

  for (const string &log : logs) {
    const char *p = log.c_str();
    int id = 0, time = 0;

    // cpu pipeline
    while (*p != ':')
      id = id * 10 + (*p++ - '0');
    ++p;

    const bool isStart = (*p == 's');
    p += isStart ? 6 : 4;

    while (*p != '\0')
      time = time * 10 + (*p++ - '0');

    const int endOffset = !isStart;

    // branch prediction
    if (!st.empty()) {
      result[st.back()] += time - prevTime + endOffset;
    }

    if (isStart) {
      st.push_back(id);
    } else {
      st.pop_back();
    }

    prevTime = time + endOffset;
  }
  return result;
}

vector<string> Purgatory::buildArray(const vector<int> &target, int n) {
  // cache behavior
  vector<string> st;

  if (target.empty())
    return st;

  const size_t last = target.back();
  st.reserve(last + (last - target.size()));

  int prev = 0;

  for (const int goal : target) {
    for (int gap = goal - prev - 1; gap > 0; --gap) {
      st.emplace_back("Push");
      st.emplace_back("Pop");
    }

    st.emplace_back("Push");
    prev = goal;
  }

  return st;
}

long long Purgatory::subArrayRanges(const vector<int> &nums) {
  int n = nums.size();
  long long maxSum = 0, minSum = 0;

  // cache behavior
  stack<int> st;

  for (int i = 0; i <= n; ++i) {
    // register vs memory
    int current = (i == n) ? INT_MAX : nums[i];

    while (!st.empty() && current > nums[st.top()]) {
      int mid = st.top();
      st.pop();

      int left = st.empty() ? -1 : st.top();

      // register vs memory
      long long leftCount = mid - left;
      long long rightCount = i - mid;

      maxSum += 1LL * nums[mid] * leftCount * rightCount;
    }

    st.push(i);
  }

  while (!st.empty())
    st.pop();

  for (int i = 0; i <= n; ++i) {
    int current = (i == n) ? INT_MIN : nums[i];

    while (!st.empty() && current < nums[st.top()]) {
      int mid = st.top();
      st.pop();

      int left = st.empty() ? -1 : st.top();

      long long leftCount = mid - left;
      long long rightCount = i - mid;

      minSum += 1LL * nums[mid] * leftCount * rightCount;
    }

    st.push(i);
  }

  return maxSum - minSum;
}

string Purgatory::makeGood(string s) {
  // cache behavior
  string result;
  result.reserve(s.size());

  for (const char c : s) {
    if (!result.empty()) {
      const int diff = result.back() - c;

      // branch prediction
      if (diff == 32 || diff == -32) {
        result.pop_back();
        continue;
      }
    }

    result.push_back(c);
  }

  return result;
}

string Purgatory::reversePrefix(string word, char ch) {
  int targetIndex = -1;

  for (int i = 0; i < word.size(); ++i) {
    // branch prediction
    if (word[i] == ch) {
      targetIndex = i;
      break;
    }
  }

  if (targetIndex == -1)
    return word;

  // cpu pipelie
  for (int l = 0, r = targetIndex; l < r; ++l, --r) {
    char temp = word[l];
    word[l] = word[r];
    word[r] = temp;
  }

  return word;
}

bool Purgatory::checkValidString(string s) {
  int low = 0, high = 0;

  for (const char c : s) {
    // branch prediction
    switch (c) {
    case '(':
      ++low;
      ++high;
      break;
    case ')':
      --low;
      --high;
      break;
    default:
      --low;
      ++high;
    }

    if (high < 0)
      return false;
    if (low < 0)
      low = 0;
  }

  return low == 0;
}

string Purgatory::removeDuplicates(string s) {
  // cache behavior
  string stack;
  stack.reserve(s.size());

  for (const char c : s) {

    if (!stack.empty()) {
      const char letter = stack.back();
      // branch prediction
      if (letter == c) {
        stack.pop_back();
        continue;
      }
    }

    stack.push_back(c);
  }

  return stack;
}

bool Purgatory::find132pattern(const vector<int> &nums) {
  int n = nums.size();
  if (n < 3)
    return false;

  // cache behavior
  vector<int> st;
  st.reserve(n);
  int second = INT_MIN;

  for (int i = n - 1; i >= 0; --i) {
    // register vs memory
    int cur = nums[i];

    if (cur < second)
      return true;

    while (!st.empty()) {
      int top = st.back();

      // branch prediction
      if (top >= cur)
        break;

      second = top;
      st.pop_back();
    }

    st.push_back(cur);
  }

  return false;
}

int Purgatory::maxWidthRamp(const vector<int> &nums) {
  const int n = nums.size();
  if (n < 2)
    return 0;

  // cache behavior
  vector<int> st;
  st.reserve(n);

  for (int i = 0; i < n; ++i) {
    if (st.empty() || nums[i] < nums[st.back()]) {
      st.push_back(i);
    }
  }

  int result = 0;

  for (int j = n - 1; j >= 0; --j) {
    // register vs memory
    int val = nums[j];
    while (!st.empty()) {
      int i = st.back();

      // branch prediction
      if (val < nums[i])
        break;

      result = max(result, j - i);
      st.pop_back();
    }
  }

  return result;
}

string Purgatory::clearDigits(string s) {
  // cache behavior
  vector<char> st;
  st.reserve(s.size());

  for (const char c : s) {
    // branch prediction
    if (c >= '0' && c <= '9') {
      if (!st.empty())
        st.pop_back();
    } else {
      st.push_back(c);
    }
  }

  return string(st.begin(), st.end());
}

bool Purgatory::validateStackSequences(const vector<int> &pushed,
                                       const vector<int> &popped) {
  // cache behavior
  vector<int> stack;
  stack.reserve(pushed.size());
  int index = 0;

  for (const int val : pushed) {
    stack.push_back(val);
    while (!stack.empty() && stack.back() == popped[index]) {
      stack.pop_back();
      ++index;
    }
  }

  return stack.empty();
}

string Purgatory::minRemoveToMakeValid(string s) {
  int open = 0;
  // cache behavior
  string temp;
  temp.reserve(s.size());

  for (const char c : s) {
    if (c != '(' && c != ')') {
      temp.push_back(c);
    } else {
      if (c == '(') {
        ++open;
        temp.push_back(c);
      } else {
        // branch prediction
        if (open == 0)
          continue;

        temp.push_back(c);
        --open;
      }
    }
  }

  string result;
  result.reserve(temp.size());

  for (int i = temp.size() - 1; i >= 0; --i) {
    // branch prediction
    if (temp[i] == '(' && open > 0) {
      --open;
      continue;
    }

    result.push_back(temp[i]);
  }

  reverse(result.begin(), result.end());

  return result;
}

int Purgatory::totalSteps(const vector<int> &nums) {
  // cache behavior
  vector<pair<int, int>> st;
  int result = 0;

  for (const int num : nums) {
    int step = 0;

    while (!st.empty() && num >= st.back().first) {
      step = max(step, st.back().second);
      st.pop_back();
    }

    // branch prediction
    step = st.empty() ? 0 : step + 1;

    result = max(result, step);
    st.emplace_back(num, step);
  }

  return result;
}

int Purgatory::minOperations(const vector<string> &logs) {
  int result = 0;

  for (const string &log : logs) {
    // register vs memory
    char c = log[0];

    if (c == '.') {
      if (log[1] == '.') {
        if (result > 0)
          --result;
      }
    } else {
      ++result;
    }
  }
  return result;
}

int Purgatory::scoreOfParentheses(string s) {
  // register vs memory
  int depth = 0, count = 0;

  // cpu pipelie
  for (int i = 0; i < s.size(); ++i) {
    if (s[i] == '(') {
      ++depth;
    } else {
      --depth;

      // branch prediction
      if (s[i - 1] == '(') {
        count += (1 << depth);
      }
    }
  }

  return count;
}

int Purgatory::maximumPossibleSize(const vector<int> &nums) {
  int n = nums.size();
  int count = 1;
  int last = nums[0];

  // cpu pipelie
  for (int i = 1; i < n; ++i) {
    int curr = nums[i];

    if (curr >= last) {
      ++count;
      last = curr;
    }
  }

  return count;
}

void dfsPreorderTraversal(TreeNode *node, vector<int> &result) {
  // branch prediction
  if (!node)
    return;

  result.push_back(node->val);

  dfsPreorderTraversal(node->left, result);
  dfsPreorderTraversal(node->right, result);
}

vector<int> Purgatory::preorderTraversal(TreeNode *root) {
  vector<int> result;

  dfsPreorderTraversal(root, result);

  return result;
}

int Purgatory::maxBalanceShipments(const vector<int> &weight) {
  int n = weight.size();
  int count = 0;

  for (int i = 0; i < n;) {
    // branch prediction
    const bool split = weight[i] < weight[i - 1];
    count += split;

    i += split ? 2 : 1;
  }

  return count;
}

long long Purgatory::bowlSubarrays(const vector<int> &nums) {
  int n = nums.size();

  // cache behavior
  vector<int> stack;
  stack.reserve(n);

  long long count = 0;
  for (const int val : nums) {
    while (!stack.empty() && val > stack.back()) {
      stack.pop_back();

      // branch prediction
      if (!stack.empty())
        ++count;
    }

    stack.push_back(val);
  }

  return count;
}

vector<long long> Purgatory::mergeAdjacent(const vector<int> &nums) {
  int n = nums.size();
  // cache behavior
  vector<long long> result;
  result.reserve(n);

  for (const int num : nums) {
    result.push_back(num);

    while (result.size() >= 2) {
      // register vs memory
      const size_t top = result.size() - 1;
      const long long right = result[top];
      const long long left = result[top - 1];

      if (right != left)
        break;

      result.pop_back();
      result.back() = right + left;
    }
  }

  return result;
}

void dfsPostorderTraversal(TreeNode *node, vector<int> &result) {
  if (!node)
    return;

  dfsPostorderTraversal(node->left, result);
  dfsPostorderTraversal(node->right, result);

  result.push_back(node->val);
}

vector<int> Purgatory::postorderTraversal(TreeNode *root) {
  vector<int> result;
  // cache behavior
  result.reserve(100);

  dfsPostorderTraversal(root, result);

  return result;
}

string Purgatory::decodeAtIndex(string s, int k) {
  long long size = 0;

  for (const char c : s) {
    if (!isdigit(c)) {
      size += 1;
    } else {
      size *= (c - '0');
    }
  }

  for (int i = s.size() - 1; i >= 0; --i) {
    char c = s[i];

    // cpu pipelie
    if (c >= '2' && c <= '9') {
      int d = c - '0';
      size /= d;
      if (k > size)
        k %= size;
    } else {
      // branch prediction
      if (k == 0 || k == size) {
        return string(1, c);
      }
      --size;
    }
  }
  return "";
}

bool Purgatory::isValidString(string s) {
  string st;
  // cache behavior
  st.reserve(s.size());

  for (char c : s) {
    st.push_back(c);
    int n = st.size();

    // branch prediction
    if (n >= 3 && st[n - 3] == 'a' && st[n - 2] == 'b' && st[n - 1] == 'c') {
      st.resize(n - 3);
    }
  }
  return st.empty();
}

} // namespace purgatory
