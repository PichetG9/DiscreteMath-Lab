// Lab 1 - Activities 2 and 3
//   Activity 2: Conditional, converse, inverse, and contrapositive.
//   Activity 3: Compound propositions with three variables.
//
// Definitions used here:
//   conditional    p -> q   ==  !p || q
//   converse       q -> p   ==  !q || p
//   inverse        !p -> !q ==  p || !q
//   contrapositive !q -> !p ==  q || !p
//
// A conditional is false in exactly one case: p is true and q is false.

#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <string>

using namespace std;

char tf(bool value) { return value ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

// Classify an expression from its complete truth table.
string classify(bool anyTrue, bool anyFalse) {
    if (anyTrue && !anyFalse) return "Tautology";
    if (!anyTrue && anyFalse) return "Contradiction";
    return "Contingency";
}

int main() {
    // ------------------------------------------------------------------
    // Activity 2 - Conditional variants
    // ------------------------------------------------------------------
    cout << "Activity 2 - Conditional variants\n";
    cout << setw(2) << "p" << ' ' << setw(2) << "q" << " | " << setw(5) << "p->q"
         << ' ' << setw(5) << "q->p" << ' ' << setw(7) << "!p->!q" << ' '
         << setw(7) << "!q->!p" << " | " << setw(11) << "cond==contra"
         << ' ' << setw(11) << "conv==inv" << '\n';
    cout << string(2 + 1 + 2 + 3 + 6 + 1 + 6 + 1 + 8 + 1 + 8 + 3 + 12 + 1 + 12, '-')
         << '\n';

    bool conditionalMatchesContrapositive = true;
    bool converseMatchesInverse = true;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool conditional = implies(p, q);
            const bool converse = implies(q, p);
            const bool inverse = implies(!p, !q);
            const bool contrapositive = implies(!q, !p);

            conditionalMatchesContrapositive =
                conditionalMatchesContrapositive && (conditional == contrapositive);
            converseMatchesInverse = converseMatchesInverse && (converse == inverse);

            cout << setw(2) << tf(p) << ' ' << setw(2) << tf(q) << " | "
                 << setw(5) << tf(conditional) << ' ' << setw(5) << tf(converse)
                 << ' ' << setw(7) << tf(inverse) << ' ' << setw(7)
                 << tf(contrapositive) << " | " << setw(11)
                 << (conditional == contrapositive ? "yes" : "no") << ' '
                 << setw(11) << (converse == inverse ? "yes" : "no") << '\n';
        }
    }

    cout << boolalpha;
    cout << "Conditional == contrapositive on every row: "
         << conditionalMatchesContrapositive << '\n';
    cout << "Converse == inverse on every row: " << converseMatchesInverse
         << "\n\n";

    // ------------------------------------------------------------------
    // Activity 3 - Compound propositions with three variables
    // ------------------------------------------------------------------
    cout << "Activity 3 - Compound propositions\n";
    cout << setw(2) << "p" << ' ' << setw(2) << "q" << ' ' << setw(2) << "r"
         << " | " << setw(7) << "pANDq" << ' ' << setw(4) << "!r" << ' '
         << setw(15) << "(pANDq)OR!r" << ' ' << setw(12) << "!(pORq)" << ' '
         << setw(12) << "(pANDq)->r" << '\n';
    cout << string(2 + 1 + 2 + 1 + 2 + 3 + 8 + 1 + 5 + 1 + 16 + 1 + 13 + 1 + 13,
                   '-')
         << '\n';

    bool expr1AnyTrue = false, expr1AnyFalse = false;
    bool expr3AnyTrue = false, expr3AnyFalse = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                const bool first = (p && q) || !r;
                const bool second = !(p || q);
                const bool third = implies(p && q, r);

                expr1AnyTrue = expr1AnyTrue || first;
                expr1AnyFalse = expr1AnyFalse || !first;
                expr3AnyTrue = expr3AnyTrue || third;
                expr3AnyFalse = expr3AnyFalse || !third;

                cout << setw(2) << tf(p) << ' ' << setw(2) << tf(q) << ' '
                     << setw(2) << tf(r) << " | " << setw(7) << tf(p && q) << ' '
                     << setw(4) << tf(!r) << ' ' << setw(15) << tf(first) << ' '
                     << setw(12) << tf(second) << ' ' << setw(12) << tf(third)
                     << '\n';
            }
        }
    }

    cout << "\nClassification:\n";
    cout << "  (p && q) || !r      : " << classify(expr1AnyTrue, expr1AnyFalse)
         << '\n';
    cout << "  (p && q) -> r       : " << classify(expr3AnyTrue, expr3AnyFalse)
         << '\n';

    return 0;
}
