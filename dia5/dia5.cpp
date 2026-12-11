#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>
#include <algorithm>
#include <cctype>

using namespace std;

typedef long long ll;

// tipus: 0=afegir, 1=mult, 2=div, 3=reemplacar, 4=octal, 5=bksp
struct Boto
{
    int tipus;
    ll num = 0;
    string s1, s2;
};

Boto llegirBoto(const string& tok)
{
    string net;
    for (char c : tok)
    {
        if (!isspace((unsigned char)c) && c != '[' && c != ']')
            net.push_back(c);
    }

    Boto b;
    size_t fletxa = net.find("->");
    if (net == "oct")
    {
        b.tipus = 4;
    }
    else if (net == "bksp")
    {
        b.tipus = 5;
    }
    else if (!net.empty() && net[0] == '*')
    {
        b.tipus = 1;
        b.num = stoll(net.substr(1));
    }
    else if (!net.empty() && net[0] == '/')
    {
        b.tipus = 2;
        b.num = stoll(net.substr(1));
    }
    else if (fletxa != string::npos)
    {
        b.tipus = 3;
        b.s1 = net.substr(0, fletxa);
        b.s2 = net.substr(fletxa + 2);
    }
    else
    {
        b.tipus = 0;
        b.s1 = net;
    }
    return b;
}

ll pulsar(ll val, const Boto& b, bool limit4)
{
    if (b.tipus == 0) // afegir digits
    {
        string s = (val == 0) ? b.s1 : (to_string(val) + b.s1);
        size_t p = s.find_first_not_of('0');
        if (p == string::npos) return 0;
        s = s.substr(p);
        if (limit4 && s.size() > 4) return val;
        return stoll(s);
    }
    if (b.tipus == 1) // multiplicar
    {
        ll res = val * b.num;
        if (limit4 && res > 9999) return val;
        return res;
    }
    if (b.tipus == 2) // dividir
    {
        return (b.num != 0) ? (val / b.num) : val;
    }
    if (b.tipus == 3) // reemplacar subcadena
    {
        string s = to_string(val);
        string res;
        size_t i = 0;
        while (i < s.size())
        {
            if (!b.s1.empty() && s.compare(i, b.s1.size(), b.s1) == 0)
            {
                res += b.s2;
                i += b.s1.size();
            }
            else
            {
                res.push_back(s[i]);
                i++;
            }
        }
        size_t p = res.find_first_not_of('0');
        if (p == string::npos) return 0;
        res = res.substr(p);
        if (limit4 && res.size() > 4) return val;
        return stoll(res);
    }
    if (b.tipus == 4) // octal
    {
        if (val == 0) return 0;
        string oct;
        ll n = val;
        while (n > 0)
        {
            oct.push_back(char('0' + (n % 8)));
            n /= 8;
        }
        reverse(oct.begin(), oct.end());
        if (limit4 && oct.size() > 4) return val;
        return stoll(oct);
    }
    if (b.tipus == 5) // bksp
    {
        return val / 10;
    }
    return val;
}

// BFS amb profunditat maxima 3
ll resoldrePart1(const vector<Boto>& botons)
{
    unordered_set<ll> vistos;
    queue<pair<ll, int>> q;

    vistos.insert(0);
    q.push({0, 0});

    while (!q.empty())
    {
        ll actual = q.front().first;
        int passos = q.front().second;
        q.pop();

        if (passos >= 3) continue;

        for (const Boto& b : botons)
        {
            ll seg = pulsar(actual, b, false);
            if (!vistos.count(seg))
            {
                vistos.insert(seg);
                if (passos + 1 < 3) q.push({seg, passos + 1});
            }
        }
    }

    ll suma = 0;
    for (ll x : vistos) suma += x;
    return suma;
}

// BFS per tot el graf d'estats de 4 digits [0..9999]
ll resoldrePart2(const vector<Boto>& botons)
{
    vector<bool> vis(10000, false);
    queue<int> q;

    vis[0] = true;
    q.push(0);
    ll suma = 0;

    while (!q.empty())
    {
        int actual = q.front();
        q.pop();
        suma += actual;

        for (const Boto& b : botons)
        {
            ll seg = pulsar(actual, b, true);
            if (seg >= 0 && seg <= 9999 && !vis[seg])
            {
                vis[seg] = true;
                q.push((int)seg);
            }
        }
    }
    return suma;
}

int main(int argc, char* argv[])
{
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    ifstream f(ruta);
    if (!f.is_open())
    {
        cerr << "No s'ha pogut obrir " << ruta << "\n";
        return 1;
    }

    ostringstream ss;
    ss << f.rdbuf();
    string text = ss.str();

    vector<Boto> botons;
    size_t pos = 0;
    while ((pos = text.find('[', pos)) != string::npos)
    {
        size_t fi = text.find(']', pos + 1);
        if (fi == string::npos) break;
        string tros = text.substr(pos + 1, fi - pos - 1);
        pos = fi + 1;
        if (!tros.empty()) botons.push_back(llegirBoto(tros));
    }

    if (botons.empty())
    {
        istringstream iss(text);
        string tok;
        while (iss >> tok) botons.push_back(llegirBoto(tok));
    }

    cout << "Parte 1: " << resoldrePart1(botons) << "\n";
    cout << "Parte 2: " << resoldrePart2(botons) << "\n";

    return 0;
}