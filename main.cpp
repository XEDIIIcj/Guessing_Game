#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>
#include <limits>

using namespace std;



namespace Color {
    const string None  = "\033[0m";
    const string Pul   = "\033[31m";
    const string Berde = "\033[32m";
    const string Ice   = "\033[33m";
    const string Ass   = "\033[34m";
    const string Purp  = "\033[35m";
    const string Yan   = "\033[36m";
    const string Wally = "\033[1m";


    const string Blink = "\033[5m";
    const string Dim   = "\033[2m";
    const string Underline = "\033[4m";
}


struct Player {
    string Name;
    int Score;
    int Tries;
};


class GuessingGame {
private:

    vector<Player> Leaderboard;
    string FileName = "highscores.txt";

    mt19937 RandomEngine{ random_device{}() };


    void ClearScreen() {
        cout << "\033[2J\033[H";
    }

    void Line() {
        cout << Color::Purp
             << "=================================================="
             << Color::None << endl;
    }

    int GetInteger(string Message, int Min, int Max) {
        int Value;

        while (true) {
            cout << Message;

            if (cin >> Value && Value >= Min && Value <= Max) {
                return Value;
            }

            cout << Color::Pul
                 << "\nInvalid input! Enter a number from "
                 << Min << " to " << Max << ".\n"
                 << Color::None;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }


    void LoadScores() {
        ifstream File(FileName);
        Player CurrentPlayer;

        while (File >> quoted(CurrentPlayer.Name)
                    >> CurrentPlayer.Score
                    >> CurrentPlayer.Tries) {

            Leaderboard.push_back(CurrentPlayer);
        }

        File.close();
    }

    void SaveScores() {
        ofstream File(FileName);

        for (const auto& PlayerData : Leaderboard) {
            File << quoted(PlayerData.Name) << " "
                 << PlayerData.Score << " "
                 << PlayerData.Tries << endl;
        }

        File.close();
    }



    void SortLeaderboard() {
        sort(Leaderboard.begin(), Leaderboard.end(),
            [](const Player& A, const Player& B) {
                return A.Score > B.Score;
            });
    }

    void DisplayLeaderboard() {
        ClearScreen();
        DisplayHeader();

        cout << Color::Ice << Color::Wally
             << "\n              TOP 10 LEADERBOARD\n"
             << Color::None;

        Line();

        if (Leaderboard.empty()) {
            cout << Color::Pul
                 << "\nNo records available yet.\n"
                 << Color::None;
            return;
        }

        cout << left
             << setw(8) << "RANK"
             << setw(20) << "PLAYER"
             << setw(12) << "SCORE"
             << "TRIES\n";

        Line();

        int Limit = min(10, (int)Leaderboard.size());

        for (int I = 0; I < Limit; I++) {

            string RankColor = Color::None;

            if (I == 0) RankColor = Color::Ice;
            else if (I == 1) RankColor = Color::Yan;
            else if (I == 2) RankColor = Color::Purp;

            cout << RankColor
                 << left
                 << setw(8) << (to_string(I + 1) + ".")
                 << setw(20) << Leaderboard[I].Name
                 << setw(12) << Leaderboard[I].Score
                 << Leaderboard[I].Tries
                 << Color::None << endl;
        }

        Line();
    }



    void DisplayHeader() {

        cout << Color::Yan << Color::Wally;

        cout << R"(
  _   _ _   _ __  __ ____  _____ ____
 | \ | | | | |  \/  | __ )| ____|  _ \
 |  \| | | | | |\/| |  _ \|  _| | |_) |
 | |\  | |_| | |  | | |_) | |___|  _ <
 |_| \_|\___/|_|  |_|____/|_____|_| \_\

)";

        cout << Color::Ice << Color::Blink
             << "             NUMBER GUESSING SYSTEM"
             << Color::None << endl;

        Line();
    }



    void PlayGame() {

        ClearScreen();
        DisplayHeader();

        string PlayerName;

        cout << Color::Berde
             << "\nEnter your player name: "
             << Color::None;

        cin >> ws;
        getline(cin, PlayerName);

        if (PlayerName.empty()) {
            PlayerName = "Unknown";
        }

        cout << Color::Ice << Color::Wally
             << "\nSELECT DIFFICULTY\n"
             << Color::None;

        cout << Color::Berde << "[1] Easy   (1 - 50)\n";
        cout << Color::Ice << "[2] Medium (1 - 100)\n";
        cout << Color::Pul << "[3] Hard   (1 - 500)\n"
             << Color::None;

        int Difficulty = GetInteger("\nChoose: ", 1, 3);

        int MaxNumber;

        switch (Difficulty) {
            case 1: MaxNumber = 50; break;
            case 2: MaxNumber = 100; break;
            default: MaxNumber = 500;
        }

        uniform_int_distribution<int> Distribution(1, MaxNumber);

        int SecretNumber = Distribution(RandomEngine);
        int Guess;
        int Tries = 0;

        ClearScreen();
        DisplayHeader();

        cout << Color::Yan
             << "\nPLAYER: " << PlayerName
             << "\nRANGE: 1 - " << MaxNumber
             << Color::None << endl;

        Line();

        cout << Color::None
             << "\nA secret number has been generated."
             << "\nCan you find it?\n"
             << Color::None;

        while (true) {

            Guess = GetInteger(
                Color::Ice + "\nEnter your guess: " + Color::None,
                1, MaxNumber
            );

            Tries++;

            if (Guess == SecretNumber) {
                break;
            }

            if (Guess < SecretNumber) {

                cout << Color::Ass << Color::Wally
                     << "\nToo LOW! Try a higher number."
                     << Color::None << endl;

            } else {

                cout << Color::Pul << Color::Wally
                     << "\nToo HIGH! Try a lower number."
                     << Color::None << endl;
            }

            cout << Color::Purp
                 << "Attempts: " << Tries
                 << Color::None << endl;
        }


        int Score = max(100, 1000 - (Tries - 1) * 100);

        ClearScreen();
        DisplayHeader();

        cout << Color::Berde << Color::Wally
             << Color::Blink
             << "\n       *** CORRECT! YOU WIN! ***\n"
             << Color::None;

        Line();

        cout << Color::Yan
             << "\nPlayer: " << PlayerName
             << "\nSecret Number: " << SecretNumber
             << Color::None;

        cout << Color::Ice
             << "\nTotal Attempts: " << Tries
             << "\nFinal Score: " << Score
             << Color::None << endl;

        Line();


        Leaderboard.push_back({PlayerName, Score, Tries});

        SortLeaderboard();
        SaveScores();

        cout << Color::Berde << Color::Wally
             << "\nYour result has been saved!"
             << Color::None << endl;

        cout << "\nPress ENTER to continue...";

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

public:



    GuessingGame() {
        LoadScores();
    }

    // ================= MAIN MENU =================

    void Run() {

        int Choice;

        while (true) {

            ClearScreen();
            DisplayHeader();

            cout << Color::Berde << Color::Wally
                 << "\n[1] START GAME\n";

            cout << Color::Yan
                 << "[2] LEADERBOARD\n";

            cout << Color::Pul << Color::Blink
                 << "[3] EXIT GAME\n"
                 << Color::None;

            Line();

            Choice = GetInteger("\nSelect an option: ", 1, 3);

            switch (Choice) {

                case 1:
                    PlayGame();
                    break;

                case 2:
                    DisplayLeaderboard();

                    cout << "\nPress ENTER to return...";

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                    break;

                case 3:

                    ClearScreen();

                    cout << Color::Purp << Color::Wally
                         << Color::Blink
                         << "\n       THANKS FOR PLAYING!\n"
                         << Color::None;

                    return;
            }
        }
    }
};


int main() {

    GuessingGame Game;

    Game.Run();

    return 0;
}