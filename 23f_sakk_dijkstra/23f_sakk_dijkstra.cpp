// 23f_sakk_dijkstra.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <stack>
#include <queue>

using namespace std;

enum class Color {
    Default,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White
};

void kiir(const std::string& text, Color color) {
    auto color_code = [](Color color) {
        switch (color) {
        case Color::Red: return "\033[31m";
        case Color::Green: return "\033[32m";
        case Color::Yellow: return "\033[33m";
        case Color::Blue: return "\033[34m";
        case Color::Magenta: return "\033[35m";
        case Color::Cyan: return "\033[36m";
        case Color::White: return "\033[37m";
        default: return "\033[0m";
        }
        };
    std::cout << color_code(color) << text << "\033[0m";
}

// pelda
// kiir("valami", Color::Red);

vector<string> feldarabol(string sor, char elvalasztojel) {
    stringstream ss(sor);  // a sor stringbõl csinalunk egy stream-et, amin végig lehet majd menni.
    string mezo; // ebbe fogjuk tölteni a beolvasott dolgokat, ezek lesznek most a mezök.
    vector<string> mezok; // ide gyujtjuk a mezõket, ezt adjuk majd vissza.

    while (getline(ss, mezo, elvalasztojel)) { // Addig menjen az olvasas, amig lehet. A getline valójában ad vissza értéket: Azt, hogy van-e még értelme folytatni az olvasást. Hamisat ad vissza, ha a végére ért.
        mezok.push_back(mezo); // a beolvasott mezõt betesszük a mezõk közé.
    }
    return mezok;
}

vector<vector<string>> beolvas(string fajlnev) {
    ifstream file(fajlnev);
    string sor;

    vector<vector<string>> matrix;
    while (getline(file, sor))
    {
        vector<string> t = feldarabol(sor, '\t');
        matrix.push_back(t);
    }
    return matrix;
}

// Wazir lépése: fel, le, jobbra vagy balra, de mindig legfeljebb csak egyet!
// Le lehet-e jutni fentrõl vele


vector<vector<int>> wazir_szomszedai(int x, int y, vector<vector<string>> m) {
    // jobbra:  m[x][y + 1]
    // alatta:  m[x + 1][y]
    // felette: m[x - 1][y]
    // balra:   m[x][y - 1]
    vector<vector<int>> szomszedok;



    if (0 <= x - 1 && m[x - 1][y] == "0") // FEL
    {
        szomszedok.push_back({ x - 1, y });
    }

    if (0 <= y - 1 && m[x][y - 1] == "0") // BALRA
    {
        szomszedok.push_back({ x, y - 1 });
    }

    if (y + 1 < m[0].size() && m[x][y + 1] == "0") // JOBBRA
    {
        szomszedok.push_back({ x, y + 1 });
    }

    if (x + 1 < m.size() && m[x + 1][y] == "0") // LE
    {
        szomszedok.push_back({ x + 1, y});
    }

    return szomszedok;
}

bool wazir_le_tud_e_jutni(vector<vector<string>> m, int honnanx, int honnany, int hovax, int hovay) {
    // színek
    int zold = 1;
    int kek = 2;
    int fekete = 0;

    // szinezés

    vector<vector<int>> szin(m.size(), vector<int>(m[0].size(), fekete));

    // tennivalók

    //stack<vector<int>> tennivalok;    // egy tennivaló az egy koordinátapár lesz, pl. 
    queue<vector<int>> tennivalok;    // egy tennivaló az egy koordinátapár lesz, pl. 

    tennivalok.push({ honnanx, honnany });

    // while ciklus
    
    while (!tennivalok.empty())
    {
        // tennivaló feldolgozása

        //vector<int> tennivalo = tennivalok.top();
        vector<int> tennivalo = tennivalok.front();
        tennivalok.pop();

        int tx = tennivalo[0];
        int ty = tennivalo[1];

        if ( tx == hovax && ty == hovay)
        {
            return true;
        }
        szin[tx][ty] = zold;

        for (vector<int>& szomszed : wazir_szomszedai(tx,ty,m))
        {
            int szx = szomszed[0];
            int szy = szomszed[1];
            if (szin[szx][szy] == fekete)
            {
                szin[szx][szy] = kek;
                tennivalok.push(szomszed);
            }
        }
        cout << tx << ";" << ty << endl;
    }
    return false;
}


vector<vector<int>> honnan_matrix_visszafejtese(vector<vector<vector<int>>> honnan, int hovax, int hovay) {
    vector<vector<int>> utvonal = { {hovax, hovay} };

    vector<int> kov_mezo = honnan[hovax][hovay];
    while (kov_mezo[0] != -1 ) {
        utvonal.push_back(kov_mezo);
        kov_mezo = honnan[kov_mezo[0]][kov_mezo[1]];
    }

    return utvonal;
}

vector<vector<int>> wazir_keres(vector<vector<string>> m, int honnanx, int honnany, int hovax, int hovay) {
    // színek
    int zold = 1;
    int kek = 2;
    int fekete = 0;

    int N = m.size(); // sorok száma
    int M = m[0].size(); // oszlopok száma
    // szinezés

    vector<vector<int>> szin(N, vector<int>(M, fekete));
    vector<vector<vector<int>>> honnan(N, vector<vector<int>>(M, {-1,-1}));

    // tennivalók

    stack<vector<int>> tennivalok;    // egy tennivaló az egy koordinátapár lesz, pl. 
    //queue<vector<int>> tennivalok;    // egy tennivaló az egy koordinátapár lesz, pl. 

    tennivalok.push({ honnanx, honnany });

    // while ciklus

    while (!tennivalok.empty())
    {
        // tennivaló feldolgozása

        vector<int> tennivalo = tennivalok.top();
        //vector<int> tennivalo = tennivalok.front();
        tennivalok.pop();

        int tx = tennivalo[0];
        int ty = tennivalo[1];

        if (tx == hovax && ty == hovay)
        {
            return honnan_matrix_visszafejtese(honnan, tx, ty);
        }
        szin[tx][ty] = zold;

        for (vector<int>& szomszed : wazir_szomszedai(tx, ty, m))
        {
            int szx = szomszed[0];
            int szy = szomszed[1];
            if (szin[szx][szy] == fekete)
            {
                szin[szx][szy] = kek;
                tennivalok.push(szomszed);
                honnan[szx][szy] = {tx,ty}; // szomszédot onnan érjük el, ahonnan most nézelõdünk, azaz t-bõl
            }
        }
        //cout << tx << ";" << ty << endl; // DEBUG!!!
    }
    return vector<vector<int>>();
}


bool benne_van(vector<vector<int>> utvonal, int i, int j) {  // [ [1, 2], [1, 3], [2, 3], ...]
    for (vector<int>& par : utvonal)
    {
        if (par[0] == i && par[1] == j)
        {
            return true;
        }
    }
    return false;
}
void utvonalas_matrix(vector<vector<string>> m, vector<vector<int>> utvonal) {
    int N = m.size();
    int M = m[0].size();
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            if (m[i][j] == "1")
            {
                cout << "#";
            }
            else if (benne_van(utvonal, i, j))
            {
                kiir("o", Color::Green);
            }
            else 
            {
                cout << " ";
            }
        }
        cout << endl;
    }
}




int main()
{
    vector<vector<string>> m = beolvas("input.tsv");

    //for (int i = 0; i < m.size(); i++)
    //{
    //    for (int j = 0; j < m[0].size(); j++)
    //    {
    //        cout << m[i][j];
    //    }
    //    cout << endl;
    //}
    
    /*bool siker = Wazir_le_tud_e_jutni(m, 0, 0, 999, 7);
    if (siker)
    {
        cout << "sikerult kijutni!\n";
    }
    else 
    {
        cout << "Nem lehet kijutni!\n";
    }*/


    vector<vector<int>> utvonal = wazir_keres(m, 0, 0, 999, 25);

    cout << "\n\n";

    kiir("ez a helyes útvonal:\n", Color::Green);

    //for (auto& koordinatapar : utvonal)
    //{
    //    cout << koordinatapar[0] << "," << koordinatapar[1] << endl;
    //}

    utvonalas_matrix(m, utvonal);
}