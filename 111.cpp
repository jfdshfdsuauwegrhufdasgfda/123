#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>

using namespace std;

// Reads an integer greater than or equal to minValue.
int readInt(const string& prompt, int minValue = 1) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= minValue) {
            return value;
        }

        cout << "Invalid input. Please enter an integer >= "
             << minValue << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a finite real number.
double readDouble(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value && isfinite(value)) {
            return value;
        }

        cout << "Invalid input. Please enter a finite real number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// TASK 1
// Individual variant: Table 1, variant 3.
// Count points in the yellow part of the triangle:
// x >= 0, y >= 0, x + y <= a,
// and outside the circle (x-r)^2 + y^2 <= r^2.
void task1() {
    cout << "\n===== TASK 1: TABLE 1, VARIANT 3 =====\n";

    double a = readDouble("Enter triangle side a (> 0): ");
    while (a <= 0) {
        cout << "The value of a must be positive.\n";
        a = readDouble("Enter triangle side a (> 0): ");
    }

    double r = readDouble("Enter circle radius r (> 0): ");
    while (r <= 0) {
        cout << "The value of r must be positive.\n";
        r = readDouble("Enter circle radius r (> 0): ");
    }

    int n = readInt("Enter the number of points n: ", 1);
    int count = 0;

    for (int i = 1; i <= n; ++i) {
        cout << "\nPoint " << i << ":\n";
        double x = readDouble("Enter x: ");
        double y = readDouble("Enter y: ");

        // Check whether the point belongs to the triangle.
        bool insideTriangle =
            (x >= 0.0 && y >= 0.0 && x + y <= a);

        // Check whether the point is outside or on the circle boundary.
        double dx = x - r;
        bool outsideCircle =
            (dx * dx + y * y >= r * r);

        // The yellow region is the part of the triangle outside the circle.
        if (insideTriangle && outsideCircle) {
            ++count;
        }
    }

    cout << "\nNumber of points in the yellow region: "
         << count << "\n";
}

// TASK 2
// Individual variant: Table 2, variant 4.
// P = product, k=1..n, of
// [((1-x)^(k+1) + 1) / (k-1)!].
// Since variant 4 is even, print every third element.
void task2() {
    cout << "\n===== TASK 2: TABLE 2, VARIANT 4 =====\n";

    double x = readDouble("Enter real number x: ");
    int n = readInt("Enter natural number n: ", 1);

    long double product = 1.0L;
    long double factorial = 1.0L; // (k-1)! for k=1 is 0! = 1.

    cout << setprecision(12) << scientific;
    cout << "\nEvery third element:\n";

    for (int k = 1; k <= n; ++k) {
        long double numerator =
            pow(1.0L - static_cast<long double>(x), k + 1) + 1.0L;

        long double element = numerator / factorial;

        // Multiply the current element by the accumulated product.
        product *= element;

        // For an even variant, output each third element.
        if (k % 3 == 0) {
            cout << "Element " << k << " = " << element << "\n";
        }

        // Prepare k! for the next iteration.
        factorial *= k;

        if (!isfinite(product) || !isfinite(factorial)) {
            cout << "The result is outside the numeric range.\n";
            return;
        }
    }

    cout << "\nProduct P = " << product << "\n";
}

// TASK 3
// Individual variant: Table 3, variant 10.
// Series: sum from n=1 to infinity of (n! - 3^n) / n^n.
//
// To avoid calculating huge factorials and powers directly, use:
// A_n = n! / n^n
// B_n = 3^n / n^n
// u_n = A_n - B_n
//
// Recurrences:
// A_(n+1) = A_n * (n/(n+1))^n
// B_(n+1) = B_n * 3/(n+1) * (n/(n+1))^n
void task3() {
    cout << "\n===== TASK 3: TABLE 3, VARIANT 10 =====\n";

    const long double epsilon = 1.0e-10L;
    const long double g = 1.0e5L;
    const int maxIterations = 1000000;
    const int outputStep = 1000;

    // Initial values for n=1:
    // A_1 = 1!/1^1 = 1; B_1 = 3^1/1^1 = 3.
    long double aTerm = 1.0L;
    long double bTerm = 3.0L;

    long double u = aTerm - bTerm;
    long double sum = 0.0L;

    int n = 1;
    bool stoppedByEpsilon = false;
    bool stoppedByG = false;

    cout << setprecision(12) << scientific;
    cout << "\nn\tElement u_n\t\tPartial sum\n";

    while (n <= maxIterations) {
        // Add the current element to the sum.
        sum += u;

        // Print the first element and then every outputStep elements.
        if (n == 1 || n % outputStep == 0) {
            cout << n << "\t" << u << "\t" << sum << "\n";
        }

        // Stop if the element becomes sufficiently small.
        if (fabsl(u) < epsilon) {
            stoppedByEpsilon = true;
            break;
        }

        // Stop if the element exceeds the divergence threshold.
        if (fabsl(u) > g) {
            stoppedByG = true;
            break;
        }

        // Calculate the common ratio for the next iteration.
        long double ratio =
            pow(static_cast<long double>(n) / (n + 1), n);

        // Calculate A_(n+1) and B_(n+1).
        aTerm *= ratio;
        bTerm *= (3.0L / (n + 1)) * ratio;

        ++n;
        u = aTerm - bTerm;
    }

    cout << "\nPartial sum = " << sum << "\n";

    if (stoppedByEpsilon) {
        cout << "Calculation stopped: |u_n| < epsilon.\n";
        cout << "The series converges (also confirmed by the ratio test).\n";
    }
    else if (stoppedByG) {
        cout << "Calculation stopped: |u_n| > g.\n";
        cout << "The divergence threshold was exceeded.\n";
    }
    else {
        cout << "The maximum number of iterations was reached.\n";
    }
}

// MAIN FUNCTION: program menu.
int main() {
    int menu;

    do {
        cout << "\n========== LABORATORY WORK 5 ==========\n";
        cout << "Individual variant: 4\n";
        cout << "Task 1: Table 1, variant 3\n";
        cout << "Task 2: Table 2, variant 4\n";
        cout << "Task 3: Table 3, variant 10\n";
        cout << "---------------------------------------\n";
        cout << "1 - Run task 1\n";
        cout << "2 - Run task 2\n";
        cout << "3 - Run task 3\n";
        cout << "0 - Exit\n";

        menu = readInt("Choose an option (0-3): ", 0);

        while (menu > 3) {
            cout << "There is no such menu item. Choose 0, 1, 2 or 3.\n";
            menu = readInt("Choose an option (0-3): ", 0);
        }

        switch (menu) {
        case 1:
            task1();
            break;

        case 2:
            task2();
            break;

        case 3:
            task3();
            break;

        case 0:
            cout << "Program finished.\n";
            break;
        }

    } while (menu != 0);

    return 0;
}
