#include <windows.h>
#include <conio.h>
#include <fstream>
#include <string>
#include <stdlib.h>
#include <algorithm>
#include <cstring>
#include <iostream>
#include <vector>
#include <ctime>

using namespace std;

enum Color
{
    Black,
    Blue,
    Green,
    Cyan,
    Red,
    Magenta,
    Brown,
    LightGray,
    DarkGray,
    LightBlue = 9,
    LightGreen,
    LightCyan,
    LightRed,
    LightMagenta,
    Yellow,
    White
};

enum Direction
{
    Up = 72,
    Left = 75,
    Right = 77,
    Down = 80,
    Enter = 13,
    Esc = 27
};

HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

void set_color(Color text, Color background)
{
    SetConsoleTextAttribute(hStdOut, (WORD)((background << 4) | text));
}

void set_cursor(int x, int y)
{
    COORD myCoords = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hStdOut, myCoords);
}

class Console
{
public:
    void clear()
    {
        system("cls");
    }

    void pause()
    {
        set_color(White, Black);
        cout << endl << endl;
        system("pause");
    }

    void clearLine(int y)
    {
        set_cursor(0, y);

        for (int i = 0; i < 120; i++)
        {
            cout << " ";
        }
    }

    void printHeader(string title)
    {
        clear();

        set_color(Yellow, Black);

        set_cursor(20, 2);
        cout << "==============================================";

        set_cursor(20, 3);
        cout << title;

        set_cursor(20, 4);
        cout << "==============================================";

        set_color(White, Black);
    }

    void printText(int x, int y, string text, Color color)
    {
        set_cursor(x, y);
        set_color(color, Black);
        cout << text;
        set_color(White, Black);
    }
};

class Menu
{
private:
    Console console;

public:
    void drawButtons(string variant[], int count, int selected, int x, int y)
    {
        system("color 07");

        for (int i = 0; i < count; i++)
        {
            set_cursor(x, y + 2 * i);

            if (i == selected)
            {
                set_color(Black, White);
            }
            else
            {
                set_color(White, Black);
            }

            cout << variant[i];

            set_color(White, Black);
        }
    }

    int showMenu(string title, string variant[], int count)
    {
        int key = 1;
        int change = 0;
        int exit = 0;
        int choice = 0;

        console.printHeader(title);
        drawButtons(variant, count, change, 25, 8);

        do
        {
            key = _getch();

            if (key == 224)
            {
                key = _getch();
            }

            switch (key)
            {
            case Up:
                if (change > 0)
                {
                    change--;
                    drawButtons(variant, count, change, 25, 8);
                }
                break;

            case Down:
                if (change < count - 1)
                {
                    change++;
                    drawButtons(variant, count, change, 25, 8);
                }
                break;

            case Enter:
                choice = change;
                exit++;
                break;
            }

        } while (exit < 1);

        set_color(White, Black);

        return choice;
    }
};

class NumberUtils
{
public:
    bool isCorrectNumber(string number)
    {
        if (number.length() != 4)
        {
            return false;
        }

        for (int i = 0; i < 4; i++)
        {
            if (number[i] < '0' || number[i] > '9')
            {
                return false;
            }
        }

        for (int i = 0; i < 4; i++)
        {
            for (int j = i + 1; j < 4; j++)
            {
                if (number[i] == number[j])
                {
                    return false;
                }
            }
        }

        return true;
    }

    string generateRandomNumber()
    {
        string digits = "0123456789";
        string result = "";

        for (int i = 0; i < 4; i++)
        {
            int position = rand() % digits.length();
            result += digits[position];
            digits.erase(position, 1);
        }

        return result;
    }

    void countBullsAndCows(string secret, string guess, int& bulls, int& cows)
    {
        bulls = 0;
        cows = 0;

        for (int i = 0; i < 4; i++)
        {
            if (guess[i] == secret[i])
            {
                bulls++;
            }
            else
            {
                for (int j = 0; j < 4; j++)
                {
                    if (guess[i] == secret[j])
                    {
                        cows++;
                    }
                }
            }
        }
    }
};

class FileManager
{
public:
    void createFilesIfNotExist()
    {
        ifstream rulesCheck("rules.txt");

        if (!rulesCheck.good())
        {
            ofstream rulesFile("rules.txt");

            rulesFile << "ПРАВИЛА ГРИ БИКИ ТА КОРОВИ" << endl;
            rulesFile << endl;
            rulesFile << "Комп'ютер загадує чотиризначне число без повторення цифр." << endl;
            rulesFile << "Гравець повинен вгадати це число за обмежену кількість кроків." << endl;
            rulesFile << "Після кожної спроби програма показує кількість биків і корів." << endl;
            rulesFile << "Бик — правильна цифра стоїть на правильному місці." << endl;
            rulesFile << "Корова — правильна цифра є у числі, але стоїть не на своєму місці." << endl;
            rulesFile << "У програмі також є режим, де комп'ютер вгадує число користувача." << endl;
            rulesFile << "Для цього користувач після кожної спроби комп'ютера вводить кількість биків і корів." << endl;

            rulesFile.close();
        }

        rulesCheck.close();

        ifstream resultsCheck("results.txt");

        if (!resultsCheck.good())
        {
            ofstream resultsFile("results.txt");

            resultsFile << "ІСТОРІЯ РЕЗУЛЬТАТІВ" << endl;
            resultsFile << "===================" << endl;

            resultsFile.close();
        }

        resultsCheck.close();
    }

    void showRules()
    {
        Console console;
        console.printHeader("ПРАВИЛА ГРИ");

        ifstream file("rules.txt");
        string line;
        int y = 7;

        if (file.is_open())
        {
            while (getline(file, line))
            {
                set_cursor(5, y);
                cout << line;
                y++;
            }

            file.close();
        }
        else
        {
            set_cursor(5, 7);
            cout << "Не вдалося відкрити файл rules.txt";
        }

        console.pause();
    }

    void showResults()
    {
        Console console;
        console.printHeader("IСТОРIЯ РЕЗУЛЬТАТIВ");

        ifstream file("results.txt");
        string line;
        int y = 7;

        if (file.is_open())
        {
            while (getline(file, line))
            {
                set_cursor(5, y);
                cout << line;
                y++;

                if (y > 27)
                {
                    cout << endl;
                }
            }

            file.close();
        }
        else
        {
            set_cursor(5, 7);
            cout << "Не вдалося відкрити файл results.txt";
        }

        console.pause();
    }

    void saveResult(string mode, string playerName, int steps, bool win)
    {
        ofstream file("results.txt", ios::app);

        if (file.is_open())
        {
            file << endl;
            file << "Режим: " << mode << endl;
            file << "Гравець: " << playerName << endl;
            file << "Кiлькiсть крокiв: " << steps << endl;

            if (win)
            {
                file << "Результат: перемога" << endl;
            }
            else
            {
                file << "Результат: поразка" << endl;
            }

            file << "-------------------" << endl;

            file.close();
        }
    }
};

class ComputerStrategy
{
private:
    NumberUtils utils;
    vector<string> candidates;

public:
    void createAllCandidates()
    {
        candidates.clear();

        for (int i = 0; i <= 9; i++)
        {
            for (int j = 0; j <= 9; j++)
            {
                for (int k = 0; k <= 9; k++)
                {
                    for (int m = 0; m <= 9; m++)
                    {
                        if (i != j && i != k && i != m && j != k && j != m && k != m)
                        {
                            string number = "";

                            number += char('0' + i);
                            number += char('0' + j);
                            number += char('0' + k);
                            number += char('0' + m);

                            candidates.push_back(number);
                        }
                    }
                }
            }
        }
    }

    string getGuess()
    {
        if (candidates.size() == 0)
        {
            return "";
        }

        return candidates[0];
    }

    void filterCandidates(string guess, int bulls, int cows)
    {
        vector<string> newCandidates;

        for (int i = 0; i < candidates.size(); i++)
        {
            int b = 0;
            int c = 0;

            utils.countBullsAndCows(candidates[i], guess, b, c);

            if (b == bulls && c == cows)
            {
                newCandidates.push_back(candidates[i]);
            }
        }

        candidates = newCandidates;
    }

    int getCandidatesCount()
    {
        return candidates.size();
    }
};

class BullsAndCowsGame
{
private:
    Console console;
    Menu menu;
    NumberUtils utils;
    FileManager files;

    int chooseAttempts()
    {
        string variant[4] =
        {
            "ЛЕГКИЙ РIВЕНЬ - 15 СПРОБ",
            "СЕРЕДНIЙ РIВЕНЬ - 10 СПРОБ",
            "СКЛАДНИЙ РIВЕНЬ - 7 СПРОБ",
            "ВВЕСТИ КIЛЬКIСТЬ СПРОБ САМОСТIЙНО"
        };

        int choice = menu.showMenu("ВИБIР КIЛЬКОСТI СПРОБ", variant, 4);

        if (choice == 0)
        {
            return 15;
        }

        if (choice == 1)
        {
            return 10;
        }

        if (choice == 2)
        {
            return 7;
        }

        console.printHeader("ВВЕДЕННЯ КIЛЬКОСТI СПРОБ");

        int attempts;

        set_cursor(5, 7);
        cout << "Введiть кiлькiсть спроб: ";
        cin >> attempts;

        if (attempts <= 0)
        {
            attempts = 10;
        }

        return attempts;
    }

    string inputPlayerName()
    {
        string name;

        console.printHeader("ВВЕДЕННЯ IМЕНI");

        set_cursor(5, 7);
        cout << "Введiть ваше iм'я: ";
        cin >> name;

        return name;
    }

    bool inputWithEsc(string message, string& value)
    {
        char ch;
        value = "";

        cout << message;

        while (true)
        {
            ch = _getch();

            if (ch == Esc)
            {
                cout << endl;
                return false;
            }

            if (ch == Enter)
            {
                cout << endl;
                return true;
            }

            if (ch == 8)
            {
                if (value.length() > 0)
                {
                    value.erase(value.length() - 1, 1);
                    cout << "\b \b";
                }
            }
            else
            {
                value += ch;
                cout << ch;
            }
        }
    }

public:
    void playerGuessesMode()
    {
        string playerName = inputPlayerName();
        int maxAttempts = chooseAttempts();

        string secret = utils.generateRandomNumber();
        string guess;

        int bulls = 0;
        int cows = 0;
        int usedSteps = 0;

        bool win = false;
        bool surrendered = false;

        string indent = "     ";

        console.printHeader("ГРАВЕЦЬ ВГАДУЄ ЧИСЛО");

        set_cursor(5, 7);
        cout << "Комп'ютер загадав чотиризначне число без повторення цифр.";

        set_cursor(5, 8);
        cout << "Вам потрiбно вгадати його за " << maxAttempts << " спроб.";

        set_cursor(5, 9);
        cout << "Щоб здатися, натиснiть Esc пiд час введення числа.";

        set_cursor(5, 11);
        set_color(Yellow, Black);
        cout << "------------------------------------------------------------";
        set_color(White, Black);

        set_cursor(0, 13);

        for (int step = 1; step <= maxAttempts; step++)
        {
            usedSteps = step;

            bool inputResult = inputWithEsc(indent + "Спроба " + to_string(step) + " з " + to_string(maxAttempts) + ". Введiть число: ", guess);

            if (!inputResult)
            {
                surrendered = true;
                break;
            }

            if (!utils.isCorrectNumber(guess))
            {
                set_color(LightRed, Black);
                cout << indent << "Помилка. Число повинно мати 4 рiзнi цифри." << endl;
                set_color(White, Black);

                cout << indent << "------------------------------------------------------------" << endl;

                step--;
                usedSteps--;

                continue;
            }

            utils.countBullsAndCows(secret, guess, bulls, cows);

            set_color(LightCyan, Black);
            cout << indent << "Результат: бики = " << bulls << ", корови = " << cows << endl;
            set_color(White, Black);

            cout << indent << "------------------------------------------------------------" << endl;

            if (bulls == 4)
            {
                win = true;
                break;
            }
        }

        cout << endl;

        if (surrendered)
        {
            set_color(LightRed, Black);
            cout << indent << "Ви здалися. Загадане число було: " << secret << endl;
        }
        else if (win)
        {
            set_color(LightGreen, Black);
            cout << indent << "Вiтаємо! Ви вгадали число." << endl;
        }
        else
        {
            set_color(LightRed, Black);
            cout << indent << "Ви програли. Загадане число було: " << secret << endl;
        }

        set_color(White, Black);

        files.saveResult("Гравець вгадує число", playerName, usedSteps, win);

        console.pause();
    }

    void computerGuessesMode()
    {
        string playerName = inputPlayerName();
        int maxAttempts = chooseAttempts();

        ComputerStrategy strategy;
        strategy.createAllCandidates();

        string guess;
        string inputValue;

        int bulls = 0;
        int cows = 0;
        int usedSteps = 0;

        bool win = false;
        bool exitToMenu = false;

        string indent = "     ";

        console.printHeader("КОМП'ЮТЕР ВГАДУЄ ЧИСЛО");

        set_cursor(5, 7);
        cout << "Загадайте чотиризначне число без повторення цифр.";

        set_cursor(5, 8);
        cout << "Пiсля кожної спроби комп'ютера введiть кiлькiсть бикiв i корiв.";

        set_cursor(5, 9);
        cout << "Щоб повернутися в меню без запису результату, натиснiть Esc.";

        set_cursor(5, 11);
        set_color(Yellow, Black);
        cout << "------------------------------------------------------------";
        set_color(White, Black);

        do
        {
            set_cursor(5, 13);
            cout << "Введiть ваше загадане число з 4 рiзних цифр: ";
            cin >> inputValue;

            if (!utils.isCorrectNumber(inputValue))
            {
                set_color(LightRed, Black);
                set_cursor(5, 14);
                cout << "Помилка. Число повинно мати 4 рiзнi цифри.";
                set_color(White, Black);

                console.clearLine(13);
            }

        } while (!utils.isCorrectNumber(inputValue));

        console.clearLine(14);
        set_cursor(0, 15);

        for (int step = 1; step <= maxAttempts; step++)
        {
            usedSteps = step;

            guess = strategy.getGuess();

            if (guess == "")
            {
                set_color(LightRed, Black);
                cout << indent << "Немає можливих варiантiв. Можливо, була помилка у пiдказках." << endl;
                set_color(White, Black);

                cout << indent << "------------------------------------------------------------" << endl;

                break;
            }

            cout << indent << "Спроба комп'ютера " << step << " з " << maxAttempts << ": " << guess << endl;

            bool inputResult = inputWithEsc(indent + "Введiть кiлькiсть бикiв: ", inputValue);

            if (!inputResult)
            {
                exitToMenu = true;
                break;
            }

            bulls = atoi(inputValue.c_str());

            inputResult = inputWithEsc(indent + "Введiть кiлькiсть корiв: ", inputValue);

            if (!inputResult)
            {
                exitToMenu = true;
                break;
            }

            cows = atoi(inputValue.c_str());

            if (bulls < 0 || bulls > 4 || cows < 0 || cows > 4 || bulls + cows > 4)
            {
                set_color(LightRed, Black);
                cout << indent << "Помилка. Кiлькiсть бикiв i корiв введена неправильно." << endl;
                set_color(White, Black);

                cout << indent << "------------------------------------------------------------" << endl;

                step--;
                usedSteps--;

                continue;
            }

            if (bulls == 4)
            {
                win = true;
                break;
            }

            strategy.filterCandidates(guess, bulls, cows);

            set_color(LightCyan, Black);
            cout << indent << "Можливих варiантiв залишилось: " << strategy.getCandidatesCount() << endl;
            set_color(White, Black);

            cout << indent << "------------------------------------------------------------" << endl;
        }

        if (exitToMenu)
        {
            return;
        }

        cout << endl;

        if (win)
        {
            set_color(LightGreen, Black);
            cout << indent << "Комп'ютер вгадав ваше число." << endl;
        }
        else
        {
            set_color(LightRed, Black);
            cout << indent << "Комп'ютер не встиг вгадати число." << endl;
        }

        set_color(White, Black);

        files.saveResult("Комп'ютер вгадує число", playerName, usedSteps, win);

        console.pause();
    }

    void duelMode()
    {
        string playerName = inputPlayerName();
        int maxAttempts = chooseAttempts();

        string computerSecret = utils.generateRandomNumber();

        ComputerStrategy strategy;
        strategy.createAllCandidates();

        string playerGuess;
        string computerGuess;
        string inputValue;

        int playerBulls = 0;
        int playerCows = 0;

        int computerBulls = 0;
        int computerCows = 0;

        int usedSteps = 0;

        bool playerWin = false;
        bool computerWin = false;
        bool surrendered = false;

        string indent = "     ";

        console.printHeader("ОДНОЧАСНА ГРА");

        set_cursor(5, 7);
        cout << "Комп'ютер загадав число для вас.";

        set_cursor(5, 8);
        cout << "Ви також подумайте про своє число для комп'ютера.";

        set_cursor(5, 9);
        cout << "Кожен раунд ви вгадуєте число комп'ютера, а комп'ютер вгадує ваше.";

        set_cursor(5, 10);
        cout << "Щоб здатися, натиснiть Esc пiд час введення.";

        set_cursor(5, 12);
        set_color(Yellow, Black);
        cout << "------------------------------------------------------------";
        set_color(White, Black);

        do
        {
            set_cursor(5, 14);
            cout << "Введiть ваше загадане число з 4 рiзних цифр: ";
            cin >> inputValue;

            if (!utils.isCorrectNumber(inputValue))
            {
                set_color(LightRed, Black);
                set_cursor(5, 15);
                cout << "Помилка. Число повинно мати 4 рiзнi цифри.";
                set_color(White, Black);

                console.clearLine(14);
            }

        } while (!utils.isCorrectNumber(inputValue));

        console.clearLine(15);
        set_cursor(0, 16);

        for (int step = 1; step <= maxAttempts; step++)
        {
            usedSteps = step;

            set_color(Yellow, Black);
            cout << indent << "Раунд " << step << " з " << maxAttempts << endl;
            set_color(White, Black);

            bool inputResult = inputWithEsc(indent + "Ваше припущення: ", playerGuess);

            if (!inputResult)
            {
                surrendered = true;
                break;
            }

            if (!utils.isCorrectNumber(playerGuess))
            {
                set_color(LightRed, Black);
                cout << indent << "Неправильний формат числа. Спробу не зараховано." << endl;
                set_color(White, Black);

                cout << indent << "------------------------------------------------------------" << endl;

                step--;
                usedSteps--;

                continue;
            }

            utils.countBullsAndCows(computerSecret, playerGuess, playerBulls, playerCows);

            set_color(LightCyan, Black);
            cout << indent << "Ваш результат: бики = " << playerBulls << ", корови = " << playerCows << endl;
            set_color(White, Black);

            if (playerBulls == 4)
            {
                playerWin = true;
                break;
            }

            computerGuess = strategy.getGuess();

            if (computerGuess == "")
            {
                set_color(LightRed, Black);
                cout << indent << "Комп'ютер не має можливих варiантiв." << endl;
                set_color(White, Black);

                cout << indent << "------------------------------------------------------------" << endl;

                break;
            }

            cout << indent << "Спроба комп'ютера: " << computerGuess << endl;

            inputResult = inputWithEsc(indent + "Введiть бики для комп'ютера: ", inputValue);

            if (!inputResult)
            {
                surrendered = true;
                break;
            }

            computerBulls = atoi(inputValue.c_str());

            inputResult = inputWithEsc(indent + "Введiть корови для комп'ютера: ", inputValue);

            if (!inputResult)
            {
                surrendered = true;
                break;
            }

            computerCows = atoi(inputValue.c_str());

            if (computerBulls < 0 || computerBulls > 4 || computerCows < 0 || computerCows > 4 || computerBulls + computerCows > 4)
            {
                set_color(LightRed, Black);
                cout << indent << "Помилка. Кiлькiсть бикiв i корiв введена неправильно." << endl;
                set_color(White, Black);

                cout << indent << "------------------------------------------------------------" << endl;

                step--;
                usedSteps--;

                continue;
            }

            if (computerBulls == 4)
            {
                computerWin = true;
                break;
            }

            strategy.filterCandidates(computerGuess, computerBulls, computerCows);

            set_color(LightCyan, Black);
            cout << indent << "Можливих варiантiв для комп'ютера залишилось: " << strategy.getCandidatesCount() << endl;
            set_color(White, Black);

            cout << indent << "------------------------------------------------------------" << endl;
        }

        cout << endl;

        if (surrendered)
        {
            set_color(LightRed, Black);
            cout << indent << "Ви здалися. Загадане комп'ютером число було: " << computerSecret << endl;

            files.saveResult("Одночасна гра", playerName, usedSteps, false);
        }
        else if (playerWin && !computerWin)
        {
            set_color(LightGreen, Black);
            cout << indent << "Ви перемогли! Ви швидше вгадали число комп'ютера." << endl;

            files.saveResult("Одночасна гра", playerName, usedSteps, true);
        }
        else if (computerWin && !playerWin)
        {
            set_color(LightRed, Black);
            cout << indent << "Перемiг комп'ютер. Вiн швидше вгадав ваше число." << endl;

            files.saveResult("Одночасна гра", playerName, usedSteps, false);
        }
        else
        {
            set_color(Yellow, Black);
            cout << indent << "Кiлькiсть спроб завершилась. Загадане комп'ютером число: " << computerSecret << endl;

            files.saveResult("Одночасна гра", playerName, usedSteps, false);
        }

        set_color(White, Black);

        console.pause();
    }
};

class GameApplication
{
private:
    Menu menu;
    FileManager files;
    BullsAndCowsGame game;

public:
    void run()
    {
        srand((unsigned int)time(NULL));

       
        system("color 07");

        files.createFilesIfNotExist();

        int exitProgram = 0;

        do
        {
            string variant[6] =
            {
                "ГРАВЕЦЬ ВГАДУЄ ЧИСЛО",
                "КОМП'ЮТЕР ВГАДУЄ ЧИСЛО",
                "ОДНОЧАСНА ГРА",
                "ПРАВИЛА ГРИ",
                "IСТОРIЯ РЕЗУЛЬТАТIВ",
                "ВИЙТИ"
            };

            int choice = menu.showMenu("ГРА БИКИ ТА КОРОВИ (Войтенко Ігор КН-53)", variant, 6);

            switch (choice)
            {
            case 0:
                game.playerGuessesMode();
                break;

            case 1:
                game.computerGuessesMode();
                break;

            case 2:
                game.duelMode();
                break;

            case 3:
                files.showRules();
                break;

            case 4:
                files.showResults();
                break;

            case 5:
                exitProgram = 1;
                break;
            }

        } while (exitProgram == 0);
    }
};

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    system("mode con cols=100 lines=35");

    GameApplication app;
    app.run();

    return 0;
}
