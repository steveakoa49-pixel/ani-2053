#include <iostream>
#include <string>

static long long projeter(long long v, long long centre, long long zoom, long long taille)
{
    return (v - centre) * zoom + taille / 2;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle;
    long long W, H;

    std::cin >> cle >> W >> H;

    long long cx, cy, zoom;
    std::cin >> cle >> cx >> cy >> cle >> zoom;

    int n;
    std::cin >> n;

    int nbRepares = 0;
    int nbCasses = 0;
    int nbIntacts = 0;

    for (int i = 0; i < n; ++i)
    {
        std::string nom, genre;
        long long x, y;

        std::cin >> nom >> genre >> x >> y;

        long long px = projeter(x, cx, zoom, W);
        long long py = projeter(y, cy, zoom, H);

        long long avX, avY, apX, apY, vx, vy;

        if (genre == "MONDE")
        {
            avX = x;
            avY = y;
            apX = px;
            apY = py;
            vx = px;
            vy = py;
        }
        else if (genre == "MAIN")
        {
            avX = px;
            avY = py;
            apX = projeter(px, cx, zoom, W);
            apY = projeter(py, cy, zoom, H);
            vx = px;
            vy = py;
        }
        else
        {
            avX = x;
            avY = y;
            apX = px;
            apY = py;
            vx = x;
            vy = y;
        }

        bool okAvant = (avX == vx && avY == vy);
        bool okApres = (apX == vx && apY == vy);

        const char* statut;
        if (okAvant && okApres)
        {
            statut = "INTACT";
            ++nbIntacts;
        }
        else if (!okAvant && okApres)
        {
            statut = "REPARE";
            ++nbRepares;
        }
        else
        {
            statut = "CASSE";
            ++nbCasses;
        }

        std::cout << nom << " AVANT " << avX << ' ' << avY
                  << " APRES " << apX << ' ' << apY
                  << ' ' << statut << '\n';
    }

    std::cout << "REPARES " << nbRepares << '\n';
    std::cout << "CASSES " << nbCasses << '\n';
    std::cout << "INTACTS " << nbIntacts << '\n';

    return 0;
}