#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle;
    int W, H;

    std::cin >> cle >> W >> H;

    std::vector<int> tex(static_cast<std::size_t>(W) * H);
    for (int i = 0; i < W * H; ++i)
    {
        std::cin >> tex[i];
    }

    int k;
    std::cin >> k;

    int nbAveugles = 0;
    int nbEchecs = 0;

    for (int t = 0; t < k; ++t)
    {
        std::string nom, flip;
        std::cin >> nom >> flip;

        std::vector<int> img(static_cast<std::size_t>(W) * H);
        for (int i = 0; i < W * H; ++i)
        {
            std::cin >> img[i];
        }

        bool fx = (flip == "X" || flip == "XY");
        bool fy = (flip == "Y" || flip == "XY");

        int px = -1, py = -1, attendu = 0;
        bool trouve = false;

        for (int y = 0; y < H && !trouve; ++y)
        {
            for (int x = 0; x < W; ++x)
            {
                int sx = fx ? (W - 1 - x) : x;
                int sy = fy ? (H - 1 - y) : y;
                int val = tex[static_cast<std::size_t>(sy) * W + sx];
                int ref = tex[static_cast<std::size_t>(y) * W + x];

                if (val != ref)
                {
                    px = x;
                    py = y;
                    attendu = val;
                    trouve = true;
                    break;
                }
            }
        }

        if (!trouve)
        {
            std::cout << nom << " AVEUGLE\n";
            ++nbAveugles;
            continue;
        }

        int nbDiff = 0;
        for (int y = 0; y < H; ++y)
        {
            for (int x = 0; x < W; ++x)
            {
                int sx = fx ? (W - 1 - x) : x;
                int sy = fy ? (H - 1 - y) : y;
                int att = tex[static_cast<std::size_t>(sy) * W + sx];
                int obs = img[static_cast<std::size_t>(y) * W + x];

                if (obs != att)
                {
                    ++nbDiff;
                }
            }
        }

        std::cout << nom << " PIXEL " << px << ' ' << py
                  << " ATTENDU " << attendu;

        if (nbDiff == 0)
        {
            std::cout << " OK\n";
        }
        else
        {
            std::cout << " ECHEC " << nbDiff << '\n';
            ++nbEchecs;
        }
    }

    std::cout << "AVEUGLES " << nbAveugles << '\n';
    std::cout << "ECHECS " << nbEchecs << '\n';

    return 0;
}