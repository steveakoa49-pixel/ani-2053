#include <iostream>
#include <string>
#include <set>

static long long arrondir(long long a, long long b)
{
    return (2 * a + b) / (2 * b);
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    long long nbFichiers = 0;
    long long totalRegles = 0;
    long long totalGlue = 0;
    std::set<std::string> dossiers;

    for (int i = 0; i < n; ++i)
    {
        std::string chemin, genre;
        long long lignes;

        std::cin >> chemin >> lignes >> genre;

        if (genre == "PROJET")
        {
            continue;
        }

        ++nbFichiers;

        if (genre == "REGLES")
        {
            totalRegles += lignes;
        }
        else
        {
            totalGlue += lignes;
        }

        std::size_t pos = chemin.rfind('/');
        std::string dossier;
        if (pos == std::string::npos)
        {
            dossier = ".";
        }
        else
        {
            dossier = chemin.substr(0, pos);
        }
        dossiers.insert(dossier);
    }

    long long totalLignes = totalRegles + totalGlue;

    std::cout << "FICHIERS " << nbFichiers << '\n';
    std::cout << "LIGNES " << totalLignes << '\n';
    std::cout << "REGLES " << totalRegles << '\n';
    std::cout << "GLUE " << totalGlue << '\n';

    std::cout << "RAPPORT ";
    if (totalRegles == 0 && totalGlue == 0)
    {
        std::cout << "AUCUN\n";
    }
    else if (totalRegles == 0)
    {
        std::cout << "SANS_REGLES\n";
    }
    else if (totalGlue == 0)
    {
        std::cout << "SANS_GLUE\n";
    }
    else if (totalGlue >= totalRegles)
    {
        long long k = arrondir(totalGlue, totalRegles);
        std::cout << "1:" << k << '\n';
    }
    else
    {
        long long k = arrondir(totalRegles, totalGlue);
        std::cout << k << ":1\n";
    }

    std::cout << "DOSSIERS " << dossiers.size() << '\n';

    std::cout << "LECTURE ";
    if (nbFichiers == 0)
    {
        std::cout << "AUCUNE\n";
    }
    else if (dossiers.size() >= 2)
    {
        std::cout << "PAR_DOSSIERS\n";
    }
    else
    {
        std::cout << "BOUT_EN_BOUT\n";
    }

    return 0;
}