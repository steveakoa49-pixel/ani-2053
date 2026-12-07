#include <iostream>
#include <string>
#include <algorithm>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle;
    std::string mode;

    std::cin >> cle >> mode;

    int n;
    std::cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; ++i)
    {
        std::string nom;
        double x, y, w, h;
        int fx, fy;

        std::cin >> nom >> x >> y >> w >> h >> fx >> fy;

        double u0 = x;
        double v0 = y;
        double u1 = x + w;
        double v1 = y + h;

        double attenduU0 = u0;
        double attenduV0 = v0;
        double attenduU1 = u1;
        double attenduV1 = v1;

        if (fx)
        {
            std::swap(attenduU0, attenduU1);
        }
        if (fy)
        {
            std::swap(attenduV0, attenduV1);
        }

        double obtenuU0 = u0;
        double obtenuV0 = v0;
        double obtenuU1 = u1;
        double obtenuV1 = v1;

        if (mode == "AVEC_CORRECTION")
        {
            obtenuU0 = attenduU0;
            obtenuV0 = attenduV0;
            obtenuU1 = attenduU1;
            obtenuV1 = attenduV1;
        }

        std::string verdict;

        if (fx == 0 && fy == 0)
        {
            verdict = "AVEUGLE";
            ++aveugles;
        }
        else if (obtenuU0 == attenduU0
              && obtenuV0 == attenduV0
              && obtenuU1 == attenduU1
              && obtenuV1 == attenduV1)
        {
            verdict = "OK";
        }
        else
        {
            verdict = "ECHEC";
            ++echecs;
        }

        std::cout << nom << ' '
                  << obtenuU0 << ' '
                  << obtenuV0 << ' '
                  << obtenuU1 << ' '
                  << obtenuV1 << ' '
                  << verdict << '\n';
    }

    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "DEFAUT_PROUVE "
              << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}