# CSE 208 Algorithm Lab - Lab Report 04: String Matching (KMP)

Course: CSE 208 (Algorithm Lab), Section 250_D2, Green University of Bangladesh
Student: Md. Nayem Hasan (ID: 250002030)

## About

This program finds all occurrences of a pattern in a DNA sequence (characters A, C, G and T) using the Knuth-Morris-Pratt (KMP) algorithm. It does two kinds of matching:

- **Linear matching:** the sequence is read from the first character to the last one.
- **Circular matching:** the last character is joined with the first character, so a match can start near the end and continue from the beginning. Example: the pattern `TAC` is not in the linear sequence `ACGT`, but it is in the circular sequence `ACGT` starting at index 3.

All starting indices are printed in ascending order (0-based). Overlapping matches are included. If there is no match, the program prints `Not Found`.

## Files

| File | Description |
|------|-------------|
| `main.c` | The C program |
| `input.txt` | Input file read by the program (currently Test Case 1) |
| `test_cases/` | Input and expected output of the two sample test cases |

## Input format

`input.txt` has two lines:

```
<DNA sequence>
<pattern>
```

Both lines contain only the characters A, C, G and T. The pattern is not longer than the sequence.

## How to compile and run

Keep `main.c` and `input.txt` in the same folder.

```
gcc main.c -o main
./main
```

On Windows (Command Prompt) run `main.exe` instead of `./main`.

To try the second test case, copy `test_cases/case2_input.txt` into `input.txt` and run the program again.

## Sample test cases

**Test Case 1**

Input:
```
ATATAT
ATA
```
Output:
```
Linear Matching: 0 2
Circular Matching: 0 2 4
```

**Test Case 2**

Input:
```
ACGT
TAC
```
Output:
```
Linear Matching: Not Found
Circular Matching: 3
```

## How it works

1. The program builds the `lps` array of the pattern (longest proper prefix which is also a suffix).
2. KMP scans the text. When a mismatch happens, the pattern index goes back using the `lps` array, and the text index never goes back.
3. For circular matching, the same function scans `n + m - 1` characters and reads the text with `i % n`, so no new string is created.

## Complexity

Here n is the length of the sequence and m is the length of the pattern.

- Time: O(n + m)
- Space: O(m) for the `lps` array (plus the list of result indices)

## Rabin-Karp (comparison only)

Rabin-Karp compares hash values of the pattern and of each window of the text (using a rolling hash) and checks the characters only when the hashes are equal. It takes O(n + m) time on average, O(n * m) in the worst case, and O(1) extra space. KMP always takes O(n + m) time but needs O(m) extra space. Rabin-Karp was not implemented in this lab.
