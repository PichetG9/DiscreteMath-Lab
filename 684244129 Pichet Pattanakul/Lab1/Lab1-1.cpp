// Lab 1 - Activity 1: Fundamental Connectives
// Generates the truth table for p and q using loops. Rows are ordered T-first.
//
// Operator reference:
//   NOT            !p            negation
//   AND            p && q        conjunction
//   OR             p || q        inclusive disjunction
//   XOR            p != q        exclusive disjunction (^ is bitwise XOR in C++)
//   IMPLIES        !p || q       conditional p -> q (do not use -> in C++)
//   IFF            p == q        biconditional p <-> q
//   NAND           !(p && q)     negated conjunction
//   NOR            !(p || q)     negated disjunction
//
// Note: && and || use short-circuit evaluation, and '=' (assignment)
// must not be confused with '==' (equality comparison).

#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <string>

using namespace std;

// Convert a Boolean value to the characters T and F.
char tf(bool value) { return value ? 'T' : 'F'; }

// Mathematical implication: p -> q is equivalent to !p || q.
bool implies(bool p, bool q) { return !p || q; }

int main() {
    const char* headers[] = {"p",  "q",  "!p", "!q",     "AND",    "OR",
                             "XOR", "p->q", "p<->q", "NAND", "NOR"};

    for (const char* header : headers) {
        cout << setw(8) << header;
    }
    cout << '\n';
    cout << string(8 * 11, '-') << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool values[] = {p,
                                   q,
                                   !p,
                                   !q,
                                   p && q,
                                   p || q,
                                   p != q,
                                   implies(p, q),
                                   p == q,
                                   !(p && q),
                                   !(p || q)};
            for (bool value : values) {
                cout << setw(8) << tf(value);
            }
            cout << '\n';
        }
    }

    return 0;
}
