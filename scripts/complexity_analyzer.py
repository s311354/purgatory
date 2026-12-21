#!/usr/bin/env python3
"""
Code Complexity Analyzer

Analyzes code complexity metrics using Lizard with cognitive complexity extension.
Displays cyclomatic complexity, cognitive complexity, lines, tokens, and function names.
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


def analyze_file(file_path, show_header=True):
    """
    Analyze a single file and display complexity metrics.
    
    Args:
        file_path: Path to the source file to analyze
        show_header: Whether to display the column header
    """
    try:
        with open(file_path, encoding="utf-8") as f:
            content = f.read()
    except (FileNotFoundError, IOError) as e:
        print(f"Error reading file {file_path}: {e}", file=sys.stderr)
        return False
    
    analyzer = FileAnalyzer(get_extensions([LizardExtension()]))
    result = analyzer.analyze_source_code(str(file_path), content)
    
    if show_header:
        print(f"\nFile: {file_path}")
        print(" CycC CogC Lines Tokens Name")
        print("-" * 70)
    
    if not result.function_list:
        print("  No functions found in file")
        return True
    
    for fn in result.function_list:
        print(
            f"{fn.cyclomatic_complexity:5}"
            f"{getattr(fn, 'cognitive_complexity', 0):6}"
            f"{fn.nloc:7}"
            f"{fn.token_count:8}  {fn.name}"
        )
    
    # Print summary
    if result.function_list:
        avg_cyc = sum(f.cyclomatic_complexity for f in result.function_list) / len(result.function_list)
        avg_cog = sum(getattr(f, 'cognitive_complexity', 0) for f in result.function_list) / len(result.function_list)
        print("-" * 70)
        print(f"Average: {avg_cyc:5.1f}{avg_cog:6.1f}")
        print(f"Functions: {len(result.function_list)}")
    
    return True


def analyze_directory(dir_path, pattern="*.*", recursive=False):
    """
    Analyze all matching files in a directory.
    
    Args:
        dir_path: Path to the directory
        pattern: Glob pattern for file matching
        recursive: Whether to search recursively
    """
    path = Path(dir_path)
    
    if not path.is_dir():
        print(f"Error: {dir_path} is not a directory", file=sys.stderr)
        return False
    
    # Get matching files
    if recursive:
        files = list(path.rglob(pattern))
    else:
        files = list(path.glob(pattern))
    
    if not files:
        print(f"No files matching '{pattern}' found in {dir_path}", file=sys.stderr)
        return False
    
    print(f"\nAnalyzing {len(files)} file(s)...")
    
    for i, file_path in enumerate(sorted(files)):
        if file_path.is_file():
            analyze_file(file_path, show_header=True)
            if i < len(files) - 1:
                print()  # Blank line between files
    
    return True


def main():
    parser = argparse.ArgumentParser(
        description="Analyze code complexity using Lizard with cognitive complexity metrics",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  %(prog)s file.c
  %(prog)s src/main.c
  %(prog)s --directory src --pattern "*.c"
  %(prog)s --directory . --pattern "*.py" --recursive
        """
    )
    
    parser.add_argument(
        "file",
        nargs="?",
        help="Source file to analyze"
    )
    
    parser.add_argument(
        "-d", "--directory",
        help="Analyze all matching files in a directory"
    )
    
    parser.add_argument(
        "-p", "--pattern",
        default="*.*",
        help="File pattern for directory analysis (default: *.*)"
    )
    
    parser.add_argument(
        "-r", "--recursive",
        action="store_true",
        help="Recursively search directories"
    )
    
    args = parser.parse_args()
    
    # Validate arguments
    if not args.file and not args.directory:
        parser.print_help()
        sys.exit(1)
    
    if args.file and args.directory:
        print("Error: Specify either a file or directory, not both", file=sys.stderr)
        sys.exit(1)
    
    # Analyze
    if args.file:
        success = analyze_file(args.file)
    else:
        success = analyze_directory(args.directory, args.pattern, args.recursive)
    
    sys.exit(0 if success else 1)


if __name__ == "__main__":
    main()
