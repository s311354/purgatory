#!/usr/bin/env python3
"""
Complexity Threshold Checker for CI

Analyzes algorithm source files and enforces complexity thresholds.
Exits with error code if any function exceeds the defined limits.
"""

import sys
import argparse
from pathlib import Path

try:
    from lizard import FileAnalyzer, get_extensions
    from lizard_ext.lizardcognitive import LizardExtension
except ImportError:
    print("Error: Required dependencies not found.", file=sys.stderr)
    print("Install with: pip install lizard lizard-cognitive-complexity", file=sys.stderr)
    sys.exit(1)


class ComplexityThresholds:
    """Define complexity thresholds for code quality checks."""
    
    def __init__(self, max_cyclomatic=15, max_cognitive=15, max_lines=50):
        self.max_cyclomatic = max_cyclomatic
        self.max_cognitive = max_cognitive
        self.max_lines = max_lines


def analyze_file_with_threshold(file_path, thresholds):
    """
    Analyze a file and check if any function exceeds complexity thresholds.
    
    Args:
        file_path: Path to the source file
        thresholds: ComplexityThresholds instance
        
    Returns:
        Tuple of (violations_found, violation_messages)
    """
    try:
        with open(file_path, encoding="utf-8") as f:
            content = f.read()
    except (FileNotFoundError, IOError) as e:
        print(f"Error reading file {file_path}: {e}", file=sys.stderr)
        return True, [str(e)]
    
    analyzer = FileAnalyzer(get_extensions([LizardExtension()]))
    result = analyzer.analyze_source_code(str(file_path), content)
    
    violations = []
    
    for fn in result.function_list:
        cyclomatic = fn.cyclomatic_complexity
        cognitive = getattr(fn, 'cognitive_complexity', 0)
        lines = fn.nloc
        
        if cyclomatic > thresholds.max_cyclomatic:
            violations.append(
                f"  {fn.name}: Cyclomatic complexity {cyclomatic} "
                f"exceeds threshold {thresholds.max_cyclomatic}"
            )
        
        if cognitive > thresholds.max_cognitive:
            violations.append(
                f"  {fn.name}: Cognitive complexity {cognitive} "
                f"exceeds threshold {thresholds.max_cognitive}"
            )
        
        if lines > thresholds.max_lines:
            violations.append(
                f"  {fn.name}: Function length {lines} lines "
                f"exceeds threshold {thresholds.max_lines}"
            )
    
    return len(violations) > 0, violations


def analyze_directory(dir_path, pattern, thresholds, verbose=False):
    """
    Analyze all matching files in directory and check thresholds.
    
    Args:
        dir_path: Directory to scan
        pattern: Glob pattern for files
        thresholds: ComplexityThresholds instance
        verbose: Show details for passing files
        
    Returns:
        Exit code (0 for success, 1 for violations found)
    """
    path = Path(dir_path)
    
    if not path.is_dir():
        print(f"Error: {dir_path} is not a directory", file=sys.stderr)
        return 1
    
    files = sorted(path.glob(pattern))
    
    if not files:
        print(f"No files matching '{pattern}' found in {dir_path}", file=sys.stderr)
        return 1
    
    print(f"Analyzing {len(files)} file(s) with thresholds:")
    print(f"  Max Cyclomatic Complexity: {thresholds.max_cyclomatic}")
    print(f"  Max Cognitive Complexity: {thresholds.max_cognitive}")
    print(f"  Max Function Lines: {thresholds.max_lines}")
    print()
    
    total_violations = 0
    files_with_violations = []
    
    for file_path in files:
        if not file_path.is_file():
            continue
        
        has_violations, violations = analyze_file_with_threshold(file_path, thresholds)
        
        if has_violations:
            total_violations += len(violations)
            files_with_violations.append(file_path.name)
            print(f"✗ {file_path.name}")
            for violation in violations:
                print(violation)
            print()
        elif verbose:
            print(f"✓ {file_path.name}")
    
    # Print summary
    print("=" * 70)
    if total_violations > 0:
        print(f"❌ FAILED: {total_violations} violation(s) found in {len(files_with_violations)} file(s)")
        print(f"\nFiles with violations:")
        for filename in files_with_violations:
            print(f"  - {filename}")
        return 1
    else:
        print(f"✅ PASSED: All {len(files)} files meet complexity thresholds")
        return 0


def main():
    parser = argparse.ArgumentParser(
        description="Check code complexity thresholds for CI/CD pipelines",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  %(prog)s --directory src --pattern "*.cc"
  %(prog)s --directory src --pattern "*.cc" --max-cyclomatic 20
  %(prog)s -d src -p "*.cc" --max-cognitive 20 --max-lines 100 --verbose
        """
    )
    
    parser.add_argument(
        "-d", "--directory",
        required=True,
        help="Directory containing source files to analyze"
    )
    
    parser.add_argument(
        "-p", "--pattern",
        default="*.cc",
        help="File pattern to match (default: *.cc)"
    )
    
    parser.add_argument(
        "--max-cyclomatic",
        type=int,
        default=15,
        help="Maximum cyclomatic complexity (default: 15)"
    )
    
    parser.add_argument(
        "--max-cognitive",
        type=int,
        default=15,
        help="Maximum cognitive complexity (default: 15)"
    )
    
    parser.add_argument(
        "--max-lines",
        type=int,
        default=50,
        help="Maximum function lines (default: 50)"
    )
    
    parser.add_argument(
        "-v", "--verbose",
        action="store_true",
        help="Show details for files that pass checks"
    )
    
    args = parser.parse_args()
    
    thresholds = ComplexityThresholds(
        max_cyclomatic=args.max_cyclomatic,
        max_cognitive=args.max_cognitive,
        max_lines=args.max_lines
    )
    
    exit_code = analyze_directory(
        args.directory,
        args.pattern,
        thresholds,
        args.verbose
    )
    
    sys.exit(exit_code)


if __name__ == "__main__":
    main()
