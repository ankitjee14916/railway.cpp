#include <iostream>
using namespace std;

class Coach {
public:
    int passengers;

    Coach() {
        passengers = 0;
    }

    void setData(int p) {
        if (p > 100 || p < 0)
            throw "Coach Overcrowded!";
        passengers = p;
    }
};

class Platform {
public:
    int trainNo;
    static int count;

    Platform() {
        trainNo = 0;
    }

    bool isFree() {
        return trainNo == 0;
    }

    void arrival(int t) {
        if (!isFree())
            throw "Platform Already Occupied!";

        trainNo = t;
        count++;
    }

    void departure() {
        if (isFree())
            throw "Platform Already Free!";

        trainNo = 0;
    }
};

int Platform::count = 0;

int main() {
    Platform p[3];
    Coach c[3][2];
    int ch, t, n, x;

    do {
        cout << "\n1.Arrival\n2.Departure";
        cout << "\n3.Display Status\n4.Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        try {
            if (ch == 1) {
                cout << "Train Number: ";
                cin >> t;

                int i;
                for (i = 0; i < 3; i++)
                    if (p[i].isFree()) break;

                if (i == 3)
                    throw "No Platform Available!";

                p[i].arrival(t);

                for (int j = 0; j < 2; j++) {
                    cout << "Passengers in Coach "
                         << j + 1 << ": ";
                    cin >> n;
                    c[i][j].setData(n);
                }

                cout << "Train Allocated!\n";
            }

            else if (ch == 2) {
                cout << "Enter Platform (1-3): ";
                cin >> x;

                if (x < 1 || x > 3)
                    throw "Invalid Platform!";

                p[x-1].departure();
                cout << "Train Departed!\n";
            }

            else if (ch == 3) {
                int free = 0;

                for (int i = 0; i < 3; i++) {
                    cout << "\nPlatform " << i+1 << ": ";

                    if (p[i].isFree()) {
                        cout << "FREE";
                        free++;
                    }
                    else {
                        cout << "Train " << p[i].trainNo;
                        cout << " Coach Loads: ";

                        for (int j = 0; j < 2; j++)
                            cout << c[i][j].passengers << " ";
                    }
                }

                cout << "\nFree Platforms: " << free;
                cout << "\nTotal Trains Handled: "
                     << Platform::count << endl;
            }
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }

    } while (ch != 4);

    return 0;
}