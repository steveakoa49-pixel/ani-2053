#include <iostream>
#include <string>
#include <vector>

static int coutPreuve[4] = { 30, 60, 180, 600 };
static const char* nomPreuve[4] = {
    "COMPILATION", "TESTS", "CAPTURES", "USAGE"
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle;
    int avAvant, avApres;
    int totalTests, echecs;
    int h, w;

    std::cin >> cle >> avAvant >> avApres;
    std::cin >> cle >> totalTests >> echecs;
    std::cin >> cle >> h >> w;

    std::vector<std::string> avant(h), apres(h);
    for (int i = 0; i < h; ++i)
    {
        std::cin >> avant[i];
    }
    for (int i = 0; i < h; ++i)
    {
        std::cin >> apres[i];
    }

    std::string usage;
    std::cin >> cle >> usage;

    int coutTotal = 0;
    int preuveTombe = 0;
    bool casse = false;

    for (int k = 0; k < 4; ++k)
    {
        if (casse)
        {
            std::cout << (k + 1) << ' ' << nomPreuve[k] << " NON_JOUEE\n";
            continue;
        }

        coutTotal += coutPreuve[k];

        bool echec = false;
        std::string detail;

        if (k == 0)
        {
            if (avApres > avAvant)
            {
                echec = true;
                detail = "ECHEC +" + std::to_string(avApres - avAvant);
            }
            else
            {
                detail = "OK";
            }
        }
        else if (k == 1)
        {
            if (totalTests == 0)
            {
                echec = true;
                detail = "ECHEC AUCUN_TEST";
            }
            else if (echecs > 0)
            {
                echec = true;
                detail = "ECHEC " + std::to_string(echecs);
            }
            else
            {
                detail = "OK " + std::to_string(totalTests);
            }
        }
        else if (k == 2)
        {
            int diff = 0;
            int lPrem = 0, cPrem = 0;
            bool trouve = false;

            for (int i = 0; i < h; ++i)
            {
                for (int j = 0; j < w; ++j)
                {
                    if (avant[i][j] != apres[i][j])
                    {
                        ++diff;
                        if (!trouve)
                        {
                            trouve = true;
                            lPrem = i + 1;
                            cPrem = j + 1;
                        }
                    }
                }
            }

            if (diff > 0)
            {
                echec = true;
                detail = "ECHEC " + std::to_string(diff)
                       + " " + std::to_string(lPrem)
                       + " " + std::to_string(cPrem);
            }
            else
            {
                detail = "OK";
            }
        }
        else
        {
            if (usage == "PLAINTE")
            {
                echec = true;
                detail = "ECHEC";
            }
            else
            {
                detail = "OK";
            }
        }

        std::cout << (k + 1) << ' ' << nomPreuve[k] << ' ' << detail << '\n';

        if (echec)
        {
            casse = true;
            preuveTombe = k + 1;
        }
    }

    std::cout << "COUT " << coutTotal << '\n';
    if (casse)
    {
        std::cout << "VERDICT CASSE " << preuveTombe << '\n';
    }
    else
    {
        std::cout << "VERDICT RIEN_CASSE\n";
    }

    return 0;
}