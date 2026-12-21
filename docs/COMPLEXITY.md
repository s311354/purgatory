# Code Complexity Analysis

This directory includes tools for analyzing and enforcing code complexity standards.

## Tools

### complexity_analyzer.py

Analyzes code complexity metrics using Lizard with cognitive complexity extension.

**Usage:**
```bash
# Analyze a single file
./scripts/complexity_analyzer.py src/array.cc

# Analyze all files in a directory
./scripts/complexity_analyzer.py --directory src --pattern "*.cc"

# Recursive analysis
./scripts/complexity_analyzer.py --directory src --pattern "*.cc" --recursive
```

**Output:**
- Cyclomatic complexity (CycC): Traditional complexity measure
- Cognitive complexity (CogC): How difficult code is to understand
- Lines of code (NLOC)
- Token count
- Function names

### complexity_check.py

Enforces complexity thresholds for CI/CD pipelines. Exits with error code if violations found.

**Usage:**
```bash
# Check with default thresholds
./scripts/complexity_check.py --directory src --pattern "*.cc"

# Check with custom thresholds
./scripts/complexity_check.py \
  --directory src \
  --pattern "*.cc" \
  --max-cyclomatic 20 \
  --max-cognitive 20 \
  --max-lines 80 \
  --verbose
```

**Default Thresholds:**
- Max Cyclomatic Complexity: 15
- Max Cognitive Complexity: 15
- Max Function Lines: 50

**CI Thresholds** (more lenient for algorithm implementations):
- Max Cyclomatic Complexity: 20
- Max Cognitive Complexity: 20
- Max Function Lines: 80

## Installation

Install required Python dependencies:

```bash
pip install -r scripts/requirements.txt
```

Or manually:
```bash
pip install lizard lizard-cognitive-complexity
```

## Complexity Metrics Explained

### Cyclomatic Complexity
Measures the number of linearly independent paths through code. Higher values indicate more complex control flow.

**Guidelines:**
- 1-10: Simple, low risk
- 11-20: Moderate complexity
- 21-50: High complexity, consider refactoring
- 50+: Very high risk, difficult to test

### Cognitive Complexity
Measures how difficult code is to understand, focusing on nested structures and breaks in linear flow.

**Guidelines:**
- 1-10: Easy to understand
- 11-20: Moderate mental overhead
- 21-30: Difficult to understand
- 30+: Very difficult, needs simplification

### Function Lines (NLOC)
Non-comment lines of code. Shorter functions are generally easier to test and maintain.

**Guidelines:**
- 1-20: Short, focused function
- 21-50: Moderate length
- 51-100: Long, consider breaking down
- 100+: Very long, refactor recommended

## CI Integration

The complexity check runs automatically in the CI pipeline:

```yaml
- name: Run complexity check
  run: |
    python3 scripts/complexity_check.py \
      --directory src \
      --pattern "*.cc" \
      --max-cyclomatic 20 \
      --max-cognitive 20 \
      --max-lines 80 \
      --verbose
```

The CI job will:
1. Run complexity threshold checks (fails on violations)
2. Generate a full complexity report (always runs)
3. Upload the report as an artifact (available for 30 days)

## Viewing Reports in CI

After a CI run:
1. Go to the GitHub Actions run
2. Scroll to the "Artifacts" section
3. Download `complexity-report.txt`

## Addressing Violations

When complexity checks fail:

1. **Review the violation**: Understand which function and metric failed
2. **Consider refactoring**:
   - Extract nested logic into helper functions
   - Use early returns to reduce nesting
   - Replace complex conditionals with descriptive variables
   - Break long functions into smaller, focused ones
3. **Document complexity**: If high complexity is unavoidable (e.g., state machines), add comments explaining the logic

## Example Output

```
Analyzing 19 file(s) with thresholds:
  Max Cyclomatic Complexity: 20
  Max Cognitive Complexity: 20
  Max Function Lines: 80

✓ array.cc
✓ binarysearch.cc
✗ twopointers.cc
  purgatory::Purgatory::circularArrayLoop: Cognitive complexity 45 exceeds threshold 20

======================================================================
❌ FAILED: 1 violation(s) found in 1 file(s)
```

## Best Practices

1. **Keep functions focused**: One function should do one thing well
2. **Limit nesting**: Try to keep nesting levels < 4
3. **Use early returns**: Reduce else branches and nesting
4. **Extract helper functions**: Break complex logic into named helpers
5. **Add comments**: Document unavoidably complex sections
6. **Review regularly**: Check complexity during code review

## References

- [Cognitive Complexity Paper](https://www.sonarsource.com/docs/CognitiveComplexity.pdf)
- [Cyclomatic Complexity (Wikipedia)](https://en.wikipedia.org/wiki/Cyclomatic_complexity)
- [Lizard Tool](https://github.com/terryyin/lizard)
