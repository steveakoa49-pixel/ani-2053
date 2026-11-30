#include <iostream>
#include <string>
#include <cstdio>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string nom;
    std::string cle;
    std::string docStr;
    std::string secStr;
    std::string verrou;

    int nbProposes = 0;
    int nbEffaces = 0;
    int nbLectureSeule = 0;

    char buf[32];

    while (std::cin >> nom)
    {
        std::cin >> cle >> docStr;
        std::cin >> cle >> secStr;
        std::cin >> cle >> verrou;

        if (verrou == "PRIS")
        {
            std::cout << nom << " LECTURE_SEULE\n";
            ++nbLectureSeule;
            continue;
        }

        if (secStr == "-")
        {
            if (docStr == "-")
            {
                std::cout << nom << " PLANCHE_VIDE\n";
            }
            else
            {
                std::cout << nom << " OUVRIR_DOCUMENT\n";
            }
            continue;
        }

        if (docStr == "-")
        {
            std::cout << nom << " PROPOSER SANS_NOM\n";
            ++nbProposes;
            continue;
        }

        long long d = std::stoll(docStr);
        long long b = std::stoll(secStr);

        if (b <= d)
        {
            std::cout << nom << " EFFACER_SECOURS\n";
            ++nbEffaces;
        }
        else
        {
            long long avance = b - d;
            std::snprintf(buf, sizeof(buf), "%lld:%02lld",
                          avance / 60, avance % 60);
            std::cout << nom << " PROPOSER " << buf << '\n';
            ++nbProposes;
        }
    }

    std::cout << "PROPOSES " << nbProposes << '\n';
    std::cout << "EFFACES " << nbEffaces << '\n';
    std::cout << "LECTURE_SEULE " << nbLectureSeule << '\n';

    return 0;
}