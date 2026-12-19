#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Utility.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

using std::cout;
using std::cin;
using std::string;
using std::endl;



const string cl0 = "\033[0m";
const string cl1 = "\033[38;2;120;200;255m";
const string cl2 = "\033[38;2;130;130;130m";
const string cl3 = "\033[38;2;25;162;136m";
const string cl4 = "\033[38;2;255;201;46m";
const string cl5 = "\033[38;2;255;255;255m";
const string cl6 = "\033[38;2;213;27;28m";
const string cl7 = "\033[38;2;227;123;123m";
const string cl8 = "\033[38;2;242;190;190m";
const string cl9 = "\033[38;2;92;173;157m";
const string clA = "\033[38;2;188;228;221m";
const string clB = "\033[38;2;253;225;141m";
const string clC = "\033[38;2;228;214;175m";
const string clD = "\033[38;2;54;123;240m";
const string clE = "\033[38;2;147;184;244m";
const string clF = "\033[38;2;177;194;224m";

void podgotovitKonsol() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE vyvod = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD rezhim = 0;
    if (GetConsoleMode(vyvod, &rezhim)) {
        SetConsoleMode(vyvod, rezhim | 0x0004);
    }
#endif
}

int shirinaKonsoli() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)) {
        return info.srWindow.Right - info.srWindow.Left + 1;
    }
    return 80;
#else
    winsize okno;
    if (ioctl(1, TIOCGWINSZ, &okno) == 0 && okno.ws_col > 0) {
        return okno.ws_col;
    }
    return 80;
#endif
}

int vysotaKonsoli() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)) {
        return info.srWindow.Bottom - info.srWindow.Top + 1;
    }
    return 24;
#else
    winsize okno;
    if (ioctl(1, TIOCGWINSZ, &okno) == 0 && okno.ws_row > 0) {
        return okno.ws_row;
    }
    return 24;
#endif
}

void pauza(int ms) {
    clock_t nachalo = clock();
    while (clock() - nachalo < (clock_t)ms * CLOCKS_PER_SEC / 1000) {}
}

void logo() {
    const string palitra[13] = {
        cl5, cl6, cl7, cl8, cl3, cl9, clA, cl4, clB, clC, clD, clE, clF
    };
    const string znaki[20] = {
        "MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM",
        "MMMMWXKKKKKKKKKKKKKWMXXXXXXXXXXXXXXWMMMM",
        "MMWd:,,,,,,,,,,,,,,NWlccccccccccccllOWMM",
        "MMk,,,,,,,,,,,,,,,,NWcccccccccccccccc0MM",
        "MMd,,,,,,,,,,,,,,,,NWcccccccccccccccckMM",
        "MMd,,,,,,,,,,,,,,,,NWcccccccccccccccckMM",
        "MMd,,,,,,,,,,,,,,,,NWcccccccccccccccckMM",
        "MMd,,,,,,,,,,,,,,,,NWcccccccccccccccckMM",
        "MMd,,,,,,,,,,,,,,,,NWcccccccccccccccckMM",
        "MMkllllllllllllllllWWdddddddddddddddd0MM",
        "MMNXXXXXXXXXXXXXXXXMWkkkkkkkkkkkkkkkkKMM",
        "MMX0000000000000000WWcccccccccccccccckMM",
        "MMX0000000000000000WWcccccccccccccccckMM",
        "MMX0000000000000000WWcccccccccccccccckMM",
        "MMX0000000000000000WWcccccccccccccccckMM",
        "MMX0000000000000000WWcccccccccccccccckMM",
        "MMX0000000000000000WWcccccccccccccccckMM",
        "MMW0OO0000000000000WWcccccccccccccc:xWMM",
        "MMMMWXXXKKKKKKKKKKKMW0000000000000KWMMMM",
        "MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM"
    };
    const string raskraska[20] = {
        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
        "AAAAADDDDDDDDDDDDDDAAGGGGGGGGGGGGGGAAAAA",
        "AAACBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEGAAA",
        "AACBBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEEGAA",
        "AACBBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEEFAA",
        "AACBBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEEFAA",
        "AACBBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEEFAA",
        "AACBBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEEFAA",
        "AACBBBBBBBBBBBBBBBBAAEEEEEEEEEEEEEEEEFAA",
        "AADCCCCCCCCCCCCCCCCAAFFFFFFFFFFFFFFFFGAA",
        "AAIIIIIIIIIIIIIIIIIAALLLLLLLLLLLLLLLLMAA",
        "AAIHHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKKLAA",
        "AAIHHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKKLAA",
        "AAIHHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKKLAA",
        "AAIHHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKKLAA",
        "AAIHHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKKLAA",
        "AAIHHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKKLAA",
        "AAAIHHHHHHHHHHHHHHHAAKKKKKKKKKKKKKKKLAAA",
        "AAAAAJJJJJJJJJJJJJJAAMMMMMMMMMMMMMMAAAAA",
        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    };

    for (int i = 0; i < 20; i++) {
        char predydushchiy = ' ';
        for (int j = 0; j < 40; j++) {
            char cvet = raskraska[i][j];
            if (cvet != predydushchiy) {
                cout << palitra[cvet - 'A'];
                predydushchiy = cvet;
            }
            cout << znaki[i][j];
        }
        cout << cl0 << endl;
    }
}

void nazvanie() {
    const string stroki[10] = {
        "    ,o888888o.    8 888888888o       ,o888888o. 8888888 8888888888  8 8888 8 8888888888 `8.`8888.      ,8' ",
        "   8888     `88.  8 8888    `88.  . 8888     `88.     8 8888        8 8888 8 8888        `8.`8888.    ,8'  ",
        ",8 8888       `8. 8 8888     `88 ,8 8888       `8b    8 8888        8 8888 8 8888         `8.`8888.  ,8'   ",
        "88 8888           8 8888     ,88 88 8888        `8b   8 8888        8 8888 8 8888          `8.`8888.,8'    ",
        "88 8888           8 8888.   ,88' 88 8888         88   8 8888        8 8888 8 888888888888   `8.`88888'     ",
        "88 8888           8 8888888888   88 8888         88   8 8888        8 8888 8 8888            `8. 8888      ",
        "88 8888           8 8888    `88. 88 8888        ,8P   8 8888        8 8888 8 8888             `8 8888      ",
        "`8 8888       .8' 8 8888      88 `8 8888       ,8P    8 8888        8 8888 8 8888              8 8888      ",
        "   8888     ,88'  8 8888    ,88'  ` 8888     ,88'     8 8888        8 8888 8 8888              8 8888      ",
        "    `8888888P'    8 888888888P       `8888888P'       8 8888        8 8888 8 8888              8 8888      "
    };
    cout << cl1;
    for (int i = 0; i < 10; i++) {
        cout << stroki[i] << endl;
    }
    cout << cl0;
}

void zastavka() {
    int shirina = shirinaKonsoli();
    int vysota = vysotaKonsoli();

    if (shirina < 110 || vysota < 33) {
        cout << cl1 << "Cbotify" << cl0 << " -- CB Spotify implementation" << endl;
        cout << cl2 << "Консоль " << shirina << "x" << vysota
             << " мала для лого (нужно 110x33)" << cl0 << endl;
        return;
    }

    logo();
    cout << endl;
    nazvanie();
    cout << cl2 << "                CB Spotify implementation" << cl0 << endl;
}
//TODO: Pofiksit` dlinu proigrivanyja
void animaciyaPlejera() {
    const string bloki[8] = {"▁", "▂", "▃", "▄", "▅", "▆", "▇", "█"};

    int stolbikov = shirinaKonsoli() - 6;
    if (stolbikov > 60) stolbikov = 60;
    if (stolbikov < 10) stolbikov = 10;

    int vysoty[60];
    for (int i = 0; i < stolbikov; i++) {
        vysoty[i] = rand() % 8;
    }

    for (int kadr = 0; kadr < 25; kadr++) {
        cout << "\r  ";
        for (int i = 0; i < stolbikov; i++) {
            vysoty[i] = vysoty[i] + (rand() % 3 - 1);
            if (vysoty[i] < 0) vysoty[i] = 0;
            if (vysoty[i] > 7) vysoty[i] = 7;

            if (vysoty[i] < 3)      cout << cl1;
            else if (vysoty[i] < 6) cout << cl3;
            else                    cout << cl4;

            cout << bloki[vysoty[i]];
        }
        cout << cl0;
        cout.flush();
        pauza(70);
    }

    cout << "\r";
    for (int i = 0; i < stolbikov + 4; i++) cout << " ";
    cout << "\r";
    cout.flush();
}

void menu() {
    cout << endl;
    cout << cl1 << "\[===========" << cl3 << "CBO" << cl1 << "TIFY ===========\]" << cl0 << endl;
    cout << "1  - добавить трек в плейлист" << endl;
    cout << "2  - показать плейлист" << endl;
    cout << "3  - включить трек с номером N" << endl;
    cout << "4  - перемотать на N треков вперёд" << endl;
    cout << "5  - перемотать на N треков назад" << endl;
    cout << "6  - поменять треки местами" << endl;
    cout << "7  - добавить трек в начало очереди" << endl;
    cout << "8  - добавить трек в конец очереди" << endl;
    cout << "9  - показать очередь" << endl;
    cout << "10 - играть далее" << endl;
    cout << "11 - показать историю" << endl;
    cout << "12 - удалить трек из истории" << endl;
    cout << "0  - выход" << endl;
}

int main() {
    podgotovitKonsol();
    srand((unsigned)time(0));
    zastavka();

    int m, k;
    cout << "Размер истории M: ";
    cin >> m;
    cout << "Сохранять историю каждые K треков: ";
    cin >> k;

    MenedzherMuzyki menedzher(m, k);

    int komanda = -1;
    while (komanda != 0) {
        menu();
        cout << cl1 << "Команда: " << cl0;
        cin >> komanda;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Нужно ввести число!" << endl;
            continue;
        }

        if (komanda == 1) {
            int id, dlitelnost;
            string nazvanieTreka, ispolniteli;
            cout << "id: ";
            cin >> id;
            cin.ignore(1000, '\n');
            cout << "Название: ";
            getline(cin, nazvanieTreka);
            cout << "Исполнители: ";
            getline(cin, ispolniteli);
            cout << "Длительность (в секундах): ";
            cin >> dlitelnost;
            menedzher.dobavitTrek(Trek(id, nazvanieTreka, ispolniteli, dlitelnost));
        }
        else if (komanda == 2) {
            menedzher.pechatPlejlist();
        }
        else if (komanda == 3) {
            int n;
            cout << "Номер трека: ";
            cin >> n;
            if (menedzher.vklyuchitPoNomeru(n)) animaciyaPlejera();
        }
        else if (komanda == 4) {
            int n;
            cout << "На сколько вперёд: ";
            cin >> n;
            menedzher.peremotatVpered(n);
            animaciyaPlejera();
        }
        else if (komanda == 5) {
            int n;
            cout << "На сколько назад: ";
            cin >> n;
            menedzher.peremotatNazad(n);
            animaciyaPlejera();
        }
        else if (komanda == 6) {
            int n1, n2;
            cout << "Номера двух треков: ";
            cin >> n1 >> n2;
            menedzher.pomenyatMestami(n1, n2);
        }
        else if (komanda == 7) {
            int id;
            cout << "id трека: ";
            cin >> id;
            menedzher.dobavitVOchered(id, true);
        }
        else if (komanda == 8) {
            int id;
            cout << "id трека: ";
            cin >> id;
            menedzher.dobavitVOchered(id, false);
        }
        else if (komanda == 9) {
            menedzher.pechatOchered();
        }
        else if (komanda == 10) {
            menedzher.igratDalshe();
            animaciyaPlejera();
        }
        else if (komanda == 11) {
            menedzher.pechatIstorii();
        }
        else if (komanda == 12) {
            int id;
            cout << "id трека: ";
            cin >> id;
            menedzher.udalitIzIstorii(id);
        }
        else if (komanda == 0) {
            cout << cl1 << "Cbotify выключен. See Ya!" << cl0 << endl;
        }
        else {
            cout << cl2 << "Нет такой команды" << cl0 << endl;
        }
    }
    return 0;
}
