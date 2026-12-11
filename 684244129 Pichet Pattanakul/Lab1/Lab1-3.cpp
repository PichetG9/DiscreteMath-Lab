// Lab 1 - Activities 4 and 5: Logical equivalences and classification
//
// Every law from the lab is checked exhaustively over all assignments.
// A law is accepted only when the LHS and RHS columns match on every row.
//
// Activity 5 then classifies complete truth tables as a tautology
// (always true), a contradiction (always false), or a contingency.

#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <string>

using namespace std;

char tf(bool value) { return value ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

// ----------------------------------------------------------------------
// Exhaustive equivalence checkers for one, two, and three variables.
// Each returns true only when LHS == RHS on every assignment.
// ----------------------------------------------------------------------

template <typename LHS, typename RHS>
bool verify1(const string& law, const string& lhsName, const string& rhsName,
             LHS lhs, RHS rhs) {
    cout << law << "  [" << lhsName << " == " << rhsName << "]\n";
    cout << setw(2) << "p" << " | " << setw(5) << "LHS" << ' ' << setw(5) << "RHS"
         << ' ' << setw(5) << "Equal" << '\n';

    bool equivalent = true;
    for (bool p : {true, false}) {
        const bool left = lhs(p);
        const bool right = rhs(p);
        equivalent = equivalent && (left == right);
        cout << setw(2) << tf(p) << " | " << setw(5) << tf(left) << ' '
             << setw(5) << tf(right) << ' ' << setw(5)
             << (left == right ? "yes" : "no") << '\n';
    }

    cout << "Equivalent: " << boolalpha << equivalent << "\n\n";
    return equivalent;
}

template <typename LHS, typename RHS>
bool verify2(const string& law, const string& lhsName, const string& rhsName,
             LHS lhs, RHS rhs) {
    cout << law << "  [" << lhsName << " == " << rhsName << "]\n";
    cout << setw(2) << "p" << ' ' << setw(2) << "q" << " | " << setw(5) << "LHS"
         << ' ' << setw(5) << "RHS" << ' ' << setw(5) << "Equal" << '\n';

    bool equivalent = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool left = lhs(p, q);
            const bool right = rhs(p, q);
            equivalent = equivalent && (left == right);
            cout << setw(2) << tf(p) << ' ' << setw(2) << tf(q) << " | "
                 << setw(5) << tf(left) << ' ' << setw(5) << tf(right) << ' '
                 << setw(5) << (left == right ? "yes" : "no") << '\n';
        }
    }

    cout << "Equivalent: " << boolalpha << equivalent << "\n\n";
    return equivalent;
}

template <typename LHS, typename RHS>
bool verify3(const string& law, const string& lhsName, const string& rhsName,
             LHS lhs, RHS rhs) {
    cout << law << "  [" << lhsName << " == " << rhsName << "]\n";
    cout << setw(2) << "p" << ' ' << setw(2) << "q" << ' ' << setw(2) << "r"
         << " | " << setw(5) << "LHS" << ' ' << setw(5) << "RHS" << ' '
         << setw(5) << "Equal" << '\n';

    bool equivalent = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                const bool left = lhs(p, q, r);
                const bool right = rhs(p, q, r);
                equivalent = equivalent && (left == right);
                cout << setw(2) << tf(p) << ' ' << setw(2) << tf(q) << ' '
                     << setw(2) << tf(r) << " | " << setw(5) << tf(left) << ' '
                     << setw(5) << tf(right) << ' ' << setw(5)
                     << (left == right ? "yes" : "no") << '\n';
            }
        }
    }

    cout << "Equivalent: " << boolalpha << equivalent << "\n\n";
    return equivalent;
}

// Classify a complete truth table from whether it contains true and/or false.
string classify(bool anyTrue, bool anyFalse) {
    if (anyTrue && !anyFalse) return "Tautology";
    if (!anyTrue && anyFalse) return "Contradiction";
    return "Contingency";
}

void classificationDemo(const string& expression, bool anyTrue, bool anyFalse) {
    cout << "  " << setw(16) << left << expression << " : "
         << classify(anyTrue, anyFalse) << '\n';
}

int main() {
    bool allEquivalent = true;

    cout << "Activity 4 - Logical equivalences\n\n";

    // Identity laws
    allEquivalent &= verify1("Identity (AND)", "p && T", "p",
                             [](bool p) { return p && true; },
                             [](bool p) { return p; });
    allEquivalent &= verify1("Identity (OR)", "p || F", "p",
                             [](bool p) { return p || false; },
                             [](bool p) { return p; });

    // Domination laws
    allEquivalent &= verify1("Domination (OR)", "p || T", "T",
                             [](bool p) { return p || true; },
                             [](bool) { return true; });
    allEquivalent &= verify1("Domination (AND)", "p && F", "F",
                             [](bool p) { return p && false; },
                             [](bool) { return false; });

    // Idempotent laws
    allEquivalent &= verify1("Idempotent (AND)", "p && p", "p",
                             [](bool p) { return p && p; },
                             [](bool p) { return p; });
    allEquivalent &= verify1("Idempotent (OR)", "p || p", "p",
                             [](bool p) { return p || p; },
                             [](bool p) { return p; });

    // Double negation
    allEquivalent &= verify1("Double negation", "!!p", "p",
                             [](bool p) { return !!p; },
                             [](bool p) { return p; });

    // Commutative laws
    allEquivalent &= verify2("Commutative (AND)", "p && q", "q && p",
                             [](bool p, bool q) { return p && q; },
                             [](bool p, bool q) { return q && p; });
    allEquivalent &= verify2("Commutative (OR)", "p || q", "q || p",
                             [](bool p, bool q) { return p || q; },
                             [](bool p, bool q) { return q || p; });

    // Associative laws
    allEquivalent &= verify3("Associative (AND)", "(p && q) && r",
                             "p && (q && r)",
                             [](bool p, bool q, bool r) {
                                 return (p && q) && r;
                             },
                             [](bool p, bool q, bool r) {
                                 return p && (q && r);
                             });
    allEquivalent &= verify3("Associative (OR)", "(p || q) || r",
                             "p || (q || r)",
                             [](bool p, bool q, bool r) {
                                 return (p || q) || r;
                             },
                             [](bool p, bool q, bool r) {
                                 return p || (q || r);
                             });

    // Distributive laws
    allEquivalent &= verify3("Distributive (AND over OR)",
                             "p && (q || r)", "(p && q) || (p && r)",
                             [](bool p, bool q, bool r) {
                                 return p && (q || r);
                             },
                             [](bool p, bool q, bool r) {
                                 return (p && q) || (p && r);
                             });
    allEquivalent &= verify3("Distributive (OR over AND)",
                             "p || (q && r)", "(p || q) && (p || r)",
                             [](bool p, bool q, bool r) {
                                 return p || (q && r);
                             },
                             [](bool p, bool q, bool r) {
                                 return (p || q) && (p || r);
                             });

    // De Morgan's laws
    allEquivalent &= verify2("De Morgan (AND)", "!(p && q)", "!p || !q",
                             [](bool p, bool q) { return !(p && q); },
                             [](bool p, bool q) { return !p || !q; });
    allEquivalent &= verify2("De Morgan (OR)", "!(p || q)", "!p && !q",
                             [](bool p, bool q) { return !(p || q); },
                             [](bool p, bool q) { return !p && !q; });

    // Absorption laws
    allEquivalent &= verify2("Absorption (OR)", "p || (p && q)", "p",
                             [](bool p, bool q) { return p || (p && q); },
                             [](bool p, bool) { return p; });
    allEquivalent &= verify2("Absorption (AND)", "p && (p || q)", "p",
                             [](bool p, bool q) { return p && (p || q); },
                             [](bool p, bool) { return p; });

    // Negation laws
    allEquivalent &= verify1("Negation (OR)", "p || !p", "T",
                             [](bool p) { return p || !p; },
                             [](bool) { return true; });
    allEquivalent &= verify1("Negation (AND)", "p && !p", "F",
                             [](bool p) { return p && !p; },
                             [](bool) { return false; });

    // Implication laws
    allEquivalent &= verify2("Implication", "p -> q", "!p || q",
                             [](bool p, bool q) { return implies(p, q); },
                             [](bool p, bool q) { return !p || q; });
    allEquivalent &= verify2("Negated implication", "!(p -> q)", "p && !q",
                             [](bool p, bool q) { return !implies(p, q); },
                             [](bool p, bool q) { return p && !q; });

    // Contraposition
    allEquivalent &= verify2("Contraposition", "p -> q", "!q -> !p",
                             [](bool p, bool q) { return implies(p, q); },
                             [](bool p, bool q) { return implies(!q, !p); });

    // Biconditional
    allEquivalent &= verify2("Biconditional (expansion 1)", "p <-> q",
                             "(p -> q) && (q -> p)",
                             [](bool p, bool q) { return p == q; },
                             [](bool p, bool q) {
                                 return implies(p, q) && implies(q, p);
                             });
    allEquivalent &= verify2("Biconditional (expansion 2)", "p <-> q",
                             "(p && q) || (!p && !q)",
                             [](bool p, bool q) { return p == q; },
                             [](bool p, bool q) {
                                 return (p && q) || (!p && !q);
                             });

    // XOR
    allEquivalent &= verify2("XOR (expansion 1)", "p != q",
                             "(p || q) && !(p && q)",
                             [](bool p, bool q) { return p != q; },
                             [](bool p, bool q) {
                                 return (p || q) && !(p && q);
                             });
    allEquivalent &= verify2("XOR (expansion 2)", "p != q", "!(p <-> q)",
                             [](bool p, bool q) { return p != q; },
                             [](bool p, bool q) { return !(p == q); });

    cout << "All equivalences verified: " << boolalpha << allEquivalent << "\n\n";

    // ------------------------------------------------------------------
    // Activity 5 - Classification of complete truth tables
    // ------------------------------------------------------------------
    cout << "Activity 5 - Classification\n";
    cout << setw(2) << "p" << ' ' << setw(2) << "q" << " | " << setw(7)
         << "p||!p" << ' ' << setw(7) << "p&&!p" << ' ' << setw(5) << "p&&q"
         << '\n';

    bool tautologyAnyTrue = false, tautologyAnyFalse = false;
    bool contradictionAnyTrue = false, contradictionAnyFalse = false;
    bool contingencyAnyTrue = false, contingencyAnyFalse = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool tautology = p || !p;
            const bool contradiction = p && !p;
            const bool contingency = p && q;

            tautologyAnyTrue = tautologyAnyTrue || tautology;
            tautologyAnyFalse = tautologyAnyFalse || !tautology;
            contradictionAnyTrue = contradictionAnyTrue || contradiction;
            contradictionAnyFalse = contradictionAnyFalse || !contradiction;
            contingencyAnyTrue = contingencyAnyTrue || contingency;
            contingencyAnyFalse = contingencyAnyFalse || !contingency;

            cout << setw(2) << tf(p) << ' ' << setw(2) << tf(q) << " | "
                 << setw(7) << tf(tautology) << ' ' << setw(7)
                 << tf(contradiction) << ' ' << setw(5) << tf(contingency)
                 << '\n';
        }
    }

    cout << "\nClassification:\n";
    classificationDemo("p || !p", tautologyAnyTrue, tautologyAnyFalse);
    classificationDemo("p && !p", contradictionAnyTrue, contradictionAnyFalse);
    classificationDemo("p && q", contingencyAnyTrue, contingencyAnyFalse);

    return allEquivalent ? 0 : 1;
}
