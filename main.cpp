#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Team {
    string name;
    int matches = 0, wins = 0, losses = 0, draws = 0;
    int runsFor = 0, runsAgainst = 0;
    double oversFor = 0, oversAgainst = 0;

public:
    void input() {
        cout << "Enter team name: ";
        getline(cin, name);
    }

    string getName() const { return name; }
    int getPoints() const { return wins * 2 + draws; }
    int getRuns() const { return runsFor; }

    double getNRR() const {
        if (oversFor == 0 || oversAgainst == 0) return 0;
        return runsFor / oversFor - runsAgainst / oversAgainst;
    }

    // Operator Overloading
    bool operator>(const Team &t) const {
        if (getPoints() != t.getPoints())
            return getPoints() > t.getPoints();
        return getNRR() > t.getNRR();
    }

    // Friend Function
    friend void updateMatch(Team &, Team &, int, int, double, double);

    void display() const {
        cout << left << setw(15) << name
             << setw(8) << matches
             << setw(8) << wins
             << setw(8) << losses
             << setw(8) << getPoints()
             << fixed << setprecision(2) << getNRR() << endl;
    }
};

// Friend function updates both teams
void updateMatch(Team &a, Team &b, int r1, int r2,
                 double o1, double o2) {
    a.matches++; b.matches++;
    a.runsFor += r1; a.runsAgainst += r2;
    b.runsFor += r2; b.runsAgainst += r1;
    a.oversFor += o1; a.oversAgainst += o2;
    b.oversFor += o2; b.oversAgainst += o1;

    if (r1 > r2) {
        a.wins++; b.losses++;
    }
    else if (r2 > r1) {
        b.wins++; a.losses++;
    }
    else {
        a.draws++; b.draws++;
    }
}

// Function Template
template <class T, class F>
int highestValue(T teams[], int n, F getValue) {
    int best = 0;
    for (int i = 1; i < n; i++)
        if (getValue(teams[i]) > getValue(teams[best]))
            best = i;
    return best;
}

int main() {
    Team teams[10];
    int n, choice;

    cout << "===== CRICKET TOURNAMENT =====\n";
    cout << "Enter number of teams (2-10): ";
    cin >> n;
    cin.ignore();

    if (n < 2 || n > 10) {
        cout << "Invalid number of teams!";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        cout << "Team " << i + 1 << endl;
        teams[i].input();
    }

    do {
        cout << "\n1. Update Match";
        cout << "\n2. Points Table";
        cout << "\n3. Highest Run Scorer";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        try {
            if (choice == 1) {
                int a, b, r1, r2;
                double o1, o2;

                cout << "Enter team numbers: ";
                cin >> a >> b;

                if (a < 1 || a > n || b < 1 || b > n || a == b)
                    throw "Invalid team numbers!";

                cout << "Enter runs and overs of first team: ";
                cin >> r1 >> o1;
                cout << "Enter runs and overs of second team: ";
                cin >> r2 >> o2;

                if (r1 < 0 || r2 < 0 || o1 <= 0 || o2 <= 0)
                    throw "Invalid match data!";

                if ((int)((o1 - (int)o1) * 10 + 0.5) > 5 ||
                    (int)((o2 - (int)o2) * 10 + 0.5) > 5)
                    throw "Invalid cricket overs!";

                o1 = (int)o1 + ((int)((o1 - (int)o1) * 10 + 0.5)) / 6.0;
                o2 = (int)o2 + ((int)((o2 - (int)o2) * 10 + 0.5)) / 6.0;

                updateMatch(teams[a-1], teams[b-1], r1, r2, o1, o2);
                cout << "Match Updated Successfully!\n";
            }

            else if (choice == 2) {
                for (int i = 0; i < n-1; i++)
                    for (int j = 0; j < n-i-1; j++)
                        if (teams[j+1] > teams[j]) {
                            Team temp = teams[j];
                            teams[j] = teams[j+1];
                            teams[j+1] = temp;
                        }

                cout << "\n===== POINTS TABLE =====\n";
                cout << left << setw(15) << "Team"
                     << setw(8) << "Match" << setw(8) << "Wins"
                     << setw(8) << "Loss" << setw(8) << "Points"
                     << "NRR\n";

                for (int i = 0; i < n; i++)
                    teams[i].display();
            }

            else if (choice == 3) {
                int best = highestValue(teams, n,
                    [](const Team &t) { return t.getRuns(); });

                cout << "Highest Run Scorer: "
                     << teams[best].getName()
                     << " (" << teams[best].getRuns() << " runs)\n";
            }

            else if (choice != 4)
                cout << "Invalid Choice!\n";
        }
        catch (const char *msg) {
            cout << "Error: " << msg << endl;
        }

    } while (choice != 4);

    cout << "Thank You!\n";
    return 0;
}
