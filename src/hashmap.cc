#include "purgatory.h"

namespace purgatory {

/*
 *  using frequency array here because we can break the problem into how many
 * times each letter is available T: O(n), S: O(1)
 */
bool Purgatory::canConstruct(const string &ransomNot, const string &magazine) {
  if (ransomNot.size() > magazine.size())
    return false;

  int count[26] = {0};

  // register vs memory
  const char *p = magazine.data();
  const char *end = p + magazine.size();

  // cache behavior
  while (p != end) {
    ++count[*p++ - 'a'];
  }

  // register vs memory
  p = ransomNot.data();
  end = p + ransomNot.size();
  // cache behavior
  while (p != end) {
    if (--count[*p++ - 'a'] < 0)
      return false;
  }

  return true;
}

/*
 *  using hash map + sorting approach here because we can break the problem into
 *  - find a way to identify anagram groups -> use sorted string as group key
 *  - use a hash table to accumulate groups efficiently
 *  T: O(N * k log k), S: O(N*k)
 */
vector<vector<string>> Purgatory::groupAnagrams(vector<string> &strs) {
  unordered_map<string, vector<string>> groups;
  // cache behavior
  groups.reserve(strs.size());

  for (string &s : strs) {
    // cache behavior
    int freq[26] = {0};
    for (char &c : s) {
      freq[c - 'a']++;
    }

    // cache behavior
    string key(26, 0);
    for (int i = 0; i < 26; ++i)
      key[i] = freq[i];

    groups[key].push_back(move(s));
  }

  vector<vector<string>> result;
  result.reserve(groups.size());
  for (auto &entry : groups) {
    result.push_back(move(entry.second));
  }

  return result;
}

/*
 *  using hashSet-based algorithm here because we want
 *  - constant-time lookup
 *  - skip unnecessary checks by only starting from smallest elements
 *  T: O(n), S: O(n)
 */
int Purgatory::longestConsecutive(vector<int> &nums) {
  unordered_set<int> numSet;
  // cache behavior
  numSet.reserve(nums.size());
  numSet.insert(nums.begin(), nums.end());

  int longest = 0;

  for (int num : numSet) {
    if (num != INT_MIN && numSet.count(num - 1))
      continue;

    // register vs memory
    int currentNum = num;
    int length = 1;

    while (currentNum != INT_MAX && numSet.count(currentNum + 1)) {
      ++currentNum;
      ++length;
    }

    longest = max(longest, length);
  }

  return longest;
}

/*
 *  using sliding window here because we can break the problem into checking
 * fixed-length segments T: O(n), S: O(m)
 */
namespace {
// Helper: Build word to ID mapping and target frequency array
bool buildWordMapping(const vector<string> &words, size_t wordLen,
                      unordered_map<string, size_t> &wordToId,
                      vector<size_t> &targetFreq) {
  for (const auto &word : words) {
    if (word.size() != wordLen)
      return false;
  }

  wordToId.reserve(words.size());
  targetFreq.reserve(words.size());

  for (const auto &w : words) {
    const auto entry = wordToId.emplace(w, targetFreq.size());
    if (entry.second)
      targetFreq.push_back(0);
    ++targetFreq[entry.first->second];
  }

  return true;
}

// Helper: Process sliding window for substring matching
void processWindow(const string &s, size_t offset, size_t wordLen,
                   size_t numWords,
                   const unordered_map<string, size_t> &wordToId,
                   const vector<size_t> &targetFreq, vector<int> &result) {
  vector<size_t> seen(targetFreq.size(), 0);
  deque<size_t> window;
  string token(wordLen, '\0');
  int left = offset;

  const auto popLeft = [&]() {
    --seen[window.front()];
    window.pop_front();
    left += wordLen;
  };

  for (size_t right = offset; right + wordLen <= s.size(); right += wordLen) {
    memcpy(&token[0], s.data() + right, wordLen);

    auto it = wordToId.find(token);
    if (it == wordToId.end()) {
      while (!window.empty())
        popLeft();
      left = right + wordLen;
      continue;
    }

    size_t wid = it->second;
    window.push_back(wid);
    ++seen[wid];

    while (seen[wid] > targetFreq[wid]) {
      popLeft();
    }

    if (window.size() == numWords) {
      result.push_back(static_cast<int>(left));
      popLeft();
    }
  }
}
} // namespace

vector<int> Purgatory::findSubstring(const string &s, vector<string> &words) {
  vector<int> result;

  if (words.empty() || s.empty())
    return result;

  const size_t n = s.size();
  const size_t wordLen = words.front().size();
  const size_t numWords = words.size();

  if (wordLen == 0 || numWords > (n / wordLen))
    return result;

  unordered_map<string, size_t> wordToId;
  vector<size_t> targetFreq;

  if (!buildWordMapping(words, wordLen, wordToId, targetFreq))
    return result;

  const size_t lastStart = n - numWords * wordLen;

  for (size_t offset = 0; offset < wordLen && offset <= lastStart; ++offset) {
    processWindow(s, offset, wordLen, numWords, wordToId, targetFreq, result);
  }

  return result;
}

/*
 *  using a hash-set approach here because we can break the problem into a
 * membership detection. T: O(n), S: O(n)
 */
bool Purgatory::containsDuplicate(const vector<int> &nums) {
  const size_t n = nums.size();
  if (n < 2)
    return false;

  unordered_set<int> seen;
  seen.reserve(n);

  for (const auto &x : nums) {
    if (!seen.insert(x).second)
      return true;
  }

  return false;
}

/*
 *  using a hash map to record remainders here because we can break the problem
 * into
 *  - handling sign and integer division
 *  - generating fractional digits while tracking remainders
 *  - detecting repetition to insert parentheses
 *  T: O(k), S: O(k)
 */
string Purgatory::fractionToDecimal(int numerator, int denominator) {
  if (denominator == 0)
    return "0"; // or throw exception
  if (numerator == 0)
    return "0";

  long long n = numerator;
  long long d = denominator;

  string result;
  // cache behavior
  result.reserve(128);

  if ((n < 0) != (d < 0))
    // function call
    result.push_back('-');

  if (d < 0)
    d = -d;

  if (n < 0)
    n = -n;

  result += to_string(n / d);

  long long remainder = n % d;

  if (remainder == 0)
    return result;

  result.push_back('.');

  unordered_map<long long, string::size_type> seen;
  // cahce behavior
  seen.reserve(1024);

  while (remainder != 0) {
    const auto entry = seen.emplace(remainder, result.size());

    if (!entry.second) {
      result.insert(entry.first->second, 1, '(');
      result.push_back(')');
      return result;
    }

    const long long scaled = remainder * 10;
    const int digit = static_cast<int>(scaled / d);

    remainder = scaled % d;
    result.push_back(static_cast<char>('0' + digit));
  }

  return result;
}

/*
 *  using index mapping here because we can break the problem into an implicit
 * hash. The state we define is: each index I should ideally hold i + 1. The
 * first index that breaks this invariant gives the missing positive. T: O(n),
 * S: O(1)
 */
int Purgatory::firstMissingPositive(vector<int> &nums) {
  const int n = nums.size();

  for (int i = 0; i < n; ++i) {
    // cpu pipeline
    for (;;) {
      // register vs memory
      const int val = nums[i];

      if (val <= 0 || val > n)
        break;

      // register vs memory
      const int target = val - 1;
      const int correct = nums[target];

      if (correct == val)
        break;

      nums[target] = val;
      nums[i] = correct;
    }
  }

  for (int i = 0; i < n; ++i) {
    if (nums[i] != i + 1) {
      return i + 1;
    }
  }

  return n + 1;
}

vector<int> Purgatory::intersection(vector<int> &nums1, vector<int> &nums2) {
  vector<int> result;

  if (nums1.empty() || nums2.empty())
    return result;

  sort(nums1.begin(), nums1.end());
  sort(nums2.begin(), nums2.end());

  size_t i = 0, j = 0;

  // register vs memory
  size_t n1 = nums1.size(), n2 = nums2.size();

  while (i < n1 && j < n2) {
    // register vs memory
    const int a = nums1[i];
    const int b = nums2[j];

    if (a == b) {
      if (result.empty() || result.back() != a) {
        result.push_back(a);
      }

      ++i;
      ++j;
    } else if (a < b) {
      ++i;
    } else {
      ++j;
    }
  }

  return result;
}

vector<int> Purgatory::majorityElement(const vector<int> &nums) {
  int candidate1 = 0, candidate2 = 0;
  size_t count1 = 0, count2 = 0;

  for (int num : nums) {
    // branch prediction
    if (num == candidate1) {
      ++count1;
    } else if (num == candidate2) {
      ++count2;
    } else if (count1 == 0) {
      candidate1 = num;
      count1 = 1;
    } else if (count2 == 0) {
      candidate2 = num;
      count2 = 1;
    } else {
      --count1;
      --count2;
    }
  }

  count1 = count2 = 0;
  for (int num : nums) {
    if (num == candidate1)
      ++count1;
    else if (num == candidate2)
      ++count2;
  }

  vector<int> result;
  int n = nums.size();
  size_t threshold = n / 3;

  if (count1 > threshold)
    result.push_back(candidate1);

  if (count2 > threshold)
    result.push_back(candidate2);

  return result;
}

string Purgatory::getHint(const string &secret, const string &guess) {
  int bulls = 0, cows = 0;
  int balance[10] = {0};

  size_t n = secret.size();

  for (size_t i = 0; i < n; ++i) {
    // cpu pipeline
    const int si = secret[i] - '0';
    const int gi = guess[i] - '0';

    if (si == gi) {
      ++bulls;
      continue;
    }

    const int secretBalance = balance[si];
    const int guessBalance = balance[gi];

    // branch prediction
    cows += (secretBalance < 0) + (guessBalance > 0);

    balance[si] = secretBalance + 1;
    balance[gi] = guessBalance - 1;
  }

  return to_string(bulls) + 'A' + to_string(cows) + 'B';
}

int Purgatory::numberOfBoomeranges(const vector<vector<int>> &points) {
  const size_t n = points.size();
  if (n < 3)
    return 0;

  unordered_map<int, int> distCount;
  distCount.reserve(n - 1);

  int total = 0;

  for (size_t i = 0; i < n; ++i) {
    distCount.clear();

    const int x = points[i][0];
    const int y = points[i][1];

    for (size_t j = 0; j < n; ++j) {
      if (i == j)
        continue;

      const int dx = x - points[j][0];
      const int dy = y - points[j][1];

      const int dist = dx * dx + dy * dy;

      // cpu pipeline
      int &count = distCount[dist];
      total += 2 * count;
      ++count;
    }
  }

  return total;
}

char Purgatory::findTheDifference(string s, string t) {
  const size_t n = s.size();

  unsigned char diff = static_cast<unsigned char>(t[n]);

  // cahce behavior
  for (size_t i = 0; i < n; ++i) {
    diff ^= static_cast<unsigned char>(s[i]) ^ static_cast<unsigned char>(t[i]);
  }

  return static_cast<char>(diff);
}

vector<int> Purgatory::findAnagrams(string s, string p) {
  vector<int> result;

  const size_t n = s.size();
  const size_t m = p.size();

  if (m == 0 || m > n)
    return result;

  // cache behavior
  int balance[26] = {};

  for (char c : p)
    ++balance[c - 'a'];

  int missing = static_cast<int>(m);

  for (size_t i = 0; i < m; ++i) {
    missing -= (balance[s[i] - 'a']-- > 0);
  }

  if (missing == 0)
    result.push_back(0);

  for (size_t right = m; right < n; ++right) {
    const int outgoing = s[right - m] - 'a';
    const int ingoing = s[right] - 'a';

    missing += (++balance[outgoing] > 0);
    missing -= (balance[ingoing]-- > 0);

    if (missing == 0)
      result.push_back(static_cast<int>(right - m + 1));
  }

  return result;
}

int Purgatory::subarraySum(const vector<int> &nums, int k) {
  const size_t n = nums.size();

  if (n == 0)
    return 0;

  // cache behavior
  unordered_map<long long, int> prefixCount;
  prefixCount.reserve(n + 1);
  prefixCount.emplace(0LL, 1);

  long long prefix = 0;
  long long total = 0;

  for (int num : nums) {
    prefix += num;

    // branch prediction
    const auto match = prefixCount.find(prefix - k);
    if (match != prefixCount.end()) {
      total += match->second;
    }

    ++prefixCount[prefix];
  }

  return static_cast<int>(total);
}

string Purgatory::longestWord(vector<string> &words) {
  if (words.empty())
    return {};

  sort(words.begin(), words.end());

  // cache behavior
  unordered_set<string> valid;
  valid.reserve(words.size());

  string prefix;
  const string *best = nullptr;

  for (const string &word : words) {
    const size_t length = word.size();

    if (length == 0)
      continue;

    if (length > 1) {
      prefix.assign(word.data(), length - 1);

      if (valid.find(prefix) == valid.end())
        continue;
    }

    valid.insert(word);

    if (best == nullptr || length > best->size()) {
      best = &word;
      ;
      ;
      ;
    }
  }

  return best == nullptr ? string{} : *best;
}

int Purgatory::deleteAndEarn(const vector<int> &nums) {
  if (nums.empty())
    return 0;

  constexpr int kMaxValue = 10000;
  int points[kMaxValue] = {};
  int maxValue = 0;

  for (int num : nums) {
    points[num] += num;
    maxValue = max(maxValue, num);
  }

  int prev2 = 0, prev1 = 0;

  for (int value = 1; value <= maxValue; ++value) {
    // branch prediction
    const int take = prev2 + points[value];
    const int current = max(prev1, take);

    prev2 = prev1;
    prev1 = current;
  }

  return prev1;
}

// cache behavior
struct TrieNode {
  int children[26];

  TrieNode() { fill(children, children + 26, -1); }
};

int Purgatory::minimumLengthEncoding(vector<string> &words) {
  sort(words.begin(), words.end(),
       [](const string &a, const string &b) { return a.size() > b.size(); });

  vector<TrieNode> trie(1);
  int totalLength = 0;

  for (const string &word : words) {
    // register vs memory
    int node = 0;
    bool isNew = false;

    // cpu pipeline
    for (int i = word.size(); i > 0; --i) {
      // register vs memory
      int idx = word[i - 1] - 'a';
      int next = trie[node].children[idx];

      // branch prediction
      if (next == -1) {
        next = static_cast<int>(trie.size());
        trie[node].children[idx] = next;
        trie.emplace_back();
        isNew = true;
      }

      node = next;
    }

    if (isNew)
      totalLength += word.size() + 1;
  }

  return totalLength;
}

vector<string> Purgatory::wordSubsets(const vector<string> &words1,
                                      const vector<string> &words2) {
  // cache behavior
  int maxFreq[26] = {0};

  for (const string &b : words2) {
    int freq[26] = {0};

    for (char c : b) {
      const int idx = c - 'a';
      const int count = ++freq[idx];

      if (count > maxFreq[idx])
        maxFreq[idx] = count;
    }
  }

  int requireIdx[26];
  int requireCount = 0;
  int minLength = 0;

  for (int i = 0; i < 26; ++i) {
    if (maxFreq[i] != 0) {
      requireIdx[requireCount++] = i;
      minLength += static_cast<int>(maxFreq[i]);
    }
  }

  // cache behavior
  vector<string> result;
  result.reserve(words1.size());

  for (const string &a : words1) {
    if (a.size() < minLength) {
      continue;
    }

    // cache behavior
    int freq[26] = {0};

    for (char c : a)
      ++freq[c - 'a'];

    bool isValid = true;

    for (int i = 0; i < requireCount; ++i) {
      const int idx = requireIdx[i];

      if (freq[idx] < maxFreq[idx]) {
        isValid = false;
        break;
      }
    }
    if (isValid)
      result.push_back(a);
  }

  return result;
}

vector<int> Purgatory::findErrorNums(const vector<int> &nums) {
  const int n = static_cast<int>(nums.size());

  if (n == 0)
    return {};

  vector<uint8_t> freq(n + 1, 0);

  int duplicate = 0;
  int missing = 0;

  for (const int value : nums) {
    if (freq[value])
      duplicate = value;
    else
      freq[value] = 1;
  }

  for (int value = 1; value <= n; ++value) {
    if (!freq[value]) {
      missing = value;
      break;
    }
  }

  return {duplicate, missing};
}

int Purgatory::longestPalindrome(string s) {
  // cache behavior
  uint8_t odd[256] = {};

  int pairLength = 0;

  for (unsigned char c : s) {
    pairLength += 2 * odd[c];

    odd[c] ^= 1U;
  }

  return pairLength + (pairLength < static_cast<int>(s.size()));
}

int Purgatory::findMaxLength(const vector<int> &nums) {
  const int n = static_cast<int>(nums.size());

  if (n < 2)
    return 0;

  int prefix = 0;
  int maxPrefix = 0;
  int minPrefix = 0;

  for (int value : nums) {
    prefix += value == 1 ? 1 : -1;

    maxPrefix = max(maxPrefix, prefix);
    minPrefix = min(minPrefix, prefix);
  }

  const size_t tableSize = static_cast<size_t>(maxPrefix - minPrefix + 1);

  // cache behavior
  vector<int> firstIndex(tableSize, -2);
  firstIndex[static_cast<size_t>(-minPrefix)] = -1;

  prefix = 0;
  int result = 0;

  for (int i = 0; i < n; ++i) {
    prefix += (nums[i] == 1 ? 1 : -1);

    const size_t idx = static_cast<size_t>(prefix - minPrefix);
    const int first = firstIndex[idx];

    if (first != -2) {
      result = max(result, i - first);
    } else {
      firstIndex[idx] = i;
    }
  }

  return result;
}

vector<int> Purgatory::fairCandySwap(const vector<int> &aliceSizes,
                                     const vector<int> &bobSizes) {

  if (aliceSizes.empty() || bobSizes.empty())
    return {};

  int64_t sumA = 0, sumB = 0;

  unordered_set<int> set;
  // cache behavior
  set.reserve(bobSizes.size());

  for (const int a : aliceSizes)
    sumA += a;
  for (const int b : bobSizes) {
    sumB += b;
    set.insert(b);
  }

  const int64_t diff = (sumA - sumB);
  if (diff % 2 != 0)
    return {};

  const int64_t halfDiff = diff >> 1;

  for (const int a : aliceSizes) {
    const int64_t target = static_cast<int64_t>(a) - halfDiff;

    // register vs memory
    const int b = static_cast<int>(target);

    // cache behavior
    if (set.find(b) != set.end())
      return {a, b};
  }

  return {};
}

bool Purgatory::checkSubarraySum(const vector<int> &nums, int k) {
  const int n = static_cast<int>(nums.size());

  if (n < 2)
    return false;

  unordered_map<int64_t, int> mp;
  // cache behavior
  mp.reserve(nums.size() + 1);
  mp.emplace(0, -1);

  const int64_t mod = k < 0 ? -static_cast<int64_t>(k) : k;

  if (mod == 1)
    return true;

  int64_t sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += nums[i];

    if (mod != 0) {
      sum %= mod;

      if (sum < 0)
        sum += mod;
    }

    // cahce behavior
    const auto it = mp.find(sum);
    if (it != mp.end()) {
      if (i - it->second >= 2)
        return true;
    } else {
      mp.emplace(sum, i);
    }
  }

  return false;
}

vector<vector<string>> Purgatory::findDuplicate(const vector<string> &paths) {
  unordered_map<string, vector<string>> buckets;
  // cache behavior
  buckets.reserve(paths.size());

  for (const string &path : paths) {
    const size_t dirEnd = path.find(' ');

    if (dirEnd == string::npos)
      continue;

    const string directory = path.substr(0, dirEnd);

    size_t pos = dirEnd + 1;

    while (pos < path.size()) {
      const size_t open = path.find('(', pos);

      if (open == string::npos)
        break;

      const size_t close = path.find(')', open + 1);

      if (close == string::npos)
        break;

      const string content = path.substr(open + 1, close - open - 1);

      string fullPath;
      fullPath.reserve(directory.size() + 1 + open - pos);

      fullPath.append(directory);
      fullPath.push_back('/');
      fullPath.append(path, pos, open - pos);

      buckets[content].push_back(std::move(fullPath));

      pos = close + 1;
      if (pos < path.size() && path[pos] == ' ')
        ++pos;
    }
  }

  vector<vector<string>> result;

  for (auto &bucket : buckets) {
    if (bucket.second.size() > 1)
      result.push_back(move(bucket.second));
  }

  return result;
}

} // namespace purgatory
