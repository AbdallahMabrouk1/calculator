# Test cases and expected results

Source: `tests/CalculatorTests.cpp`. Actual output of the last run (g++ 13, Linux):

Key letters used in the tests: r = 1/x, s = square, q = square root, n = +/-, C, E = CE, M = MS, P = M+, S = M-, R = MR, L = MC.

| Test | Result | Status |
|---|---|---|
| **Basic arithmetic** | | |
| 7 + 5 = | 12 | PASS |
| 9 - 12 = | -3 | PASS |
| 6 x 7 = | 42 | PASS |
| 20 / 8 = | 2.5 | PASS |
| **Chain operations** | | |
| 5 + 3 x shows the running result | 8 | PASS |
| 5 + 3 x 2 = | 16 | PASS |
| 10 - 4 / 3 + 1 = | 3 | PASS |
| changing the operator | 15 | PASS |
| 5 + = uses 5 twice | 10 | PASS |
| repeated = | 14 | PASS |
| new number then = | 13 | PASS |
| operator after = | 20 | PASS |
| **Unary operations** | | |
| reciprocal of 4 | 0.25 | PASS |
| square of 12 | 144 | PASS |
| square root of 81 | 9 | PASS |
| negate while typing | -7 | PASS |
| negate twice | 7 | PASS |
| negate a result | -5 | PASS |
| unary inside a chain | 8 | PASS |
| 200 + 10% = | 220 | PASS |
| 200 - 10% = | 180 | PASS |
| 50 x 10% = | 5 | PASS |
| % with no operator | 0 | PASS |
| **Decimal numbers** | | |
| 0.1 + 0.2 = | 0.3 | PASS |
| 1.1 - 1 = | 0.1 | PASS |
| only one decimal point | 1.25 | PASS |
| point first | 0.5 | PASS |
| 2.5 x 4 = | 10 | PASS |
| **Editing keys** | | |
| backspace | 12 | PASS |
| backspace to zero | 0 | PASS |
| backspace keeps a result | 5 | PASS |
| CE keeps the operation | 10 | PASS |
| C resets everything | 2 | PASS |
| 15 digit limit | 123456789012345 | PASS |
| **Division by zero** | | |
| 8 / 0 = | Cannot divide by zero | PASS |
| 0 / 0 = | Result is undefined | PASS |
| 1/x of 0 | Cannot divide by zero | PASS |
| in the middle of a chain | Cannot divide by zero | PASS |
| a digit recovers | 7 | PASS |
| operators ignored after error | Cannot divide by zero | PASS |
| **Invalid operations** | | |
| square root of -9 | Invalid input | PASS |
| unknown key is ignored | 12 | PASS |
| overflow | Overflow | PASS |
| polymorphism: binary | 5 | PASS |
| polymorphism: unary | 16 | PASS |
| wrong number of arguments | Invalid operation | PASS |
| wrong number of arguments | Invalid operation | PASS |
| **Memory** | | |
| MS then MR | 42 | PASS |
| M+ and M- | 12 | PASS |
| MC empties memory | 0 | PASS |
| MR as second number | 14 | PASS |
| **Expression line** | | |
| running expression | 5 + 3 × | PASS |
| finished expression | 5 + 3 × 2 = | PASS |
| unary expression | √(9) | PASS |

**54 passed, 0 failed**
