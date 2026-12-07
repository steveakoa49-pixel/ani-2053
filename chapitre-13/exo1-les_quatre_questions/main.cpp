#include <iostream>
#include <string>
#include <vector>

struct Defaut
{
    std::string nom;
    std::string arrive;
    std::string lu;
    std::string ailleurs;
    std::string temoin;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int c1, c2, c3, c4;
    std::string cle;

    std::cin >> cle >> c1 >> c2 >> c3 >> c4;

    int n;
    std::cin >> n;

    std::vector<Defaut> defauts;
    defauts.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i)
    {
        Defaut d;
        std::cin >> d.nom;
        std::cin >> cle >> d.arrive;
        std::cin >> cle >> d.lu;
        std::cin >> cle >> d.ailleurs;
        std::cin >> cle >> d.temoin;
        defauts.push_back(d);
    }

    int nbChezVous = 0;
    int nbEnDessous = 0;
    int totalMinutes = 0;

    std::vector<std::string> plusDuneHeure;

    for (const Defaut& d : defauts)
    {
        std::string etage;
        int questions = 0;
        int minutes = 0;

        if (d.arrive == "NON")
        {
            etage = "CHEZ_VOUS";
            questions = 1;
            minutes = c1;
        }
        else if (d.lu == "NON")
        {
            etage = "EN_DESSOUS";
            questions = 2;
            minutes = c1 + c2;
        }
        else if (d.ailleurs == "ECHOUE")
        {
            etage = "EN_DESSOUS";
            questions = 3;
            minutes = c1 + c2 + c3;
        }
        else
        {
            questions = 4;
            minutes = c1 + c2 + c3 + c4;

            if (d.temoin == "REPRODUIT")
            {
                etage = "EN_DESSOUS";
            }
            else
            {
                etage = "CHEZ_VOUS";
            }
        }

        std::cout << d.nom << ' ' << etage << ' '
                  << questions << ' ' << minutes << '\n';

        if (etage == "CHEZ_VOUS")
        {
            ++nbChezVous;
        }
        else
        {
            ++nbEnDessous;
        }

        totalMinutes += minutes;

        if (minutes > 60)
        {
            plusDuneHeure.push_back(d.nom);
        }
    }

    std::cout << "CHEZ_VOUS " << nbChezVous << '\n';
    std::cout << "EN_DESSOUS " << nbEnDessous << '\n';
    std::cout << "MINUTES " << totalMinutes << '\n';

    std::cout << "PLUS_D_UNE_HEURE";
    if (plusDuneHeure.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (const std::string& nom : plusDuneHeure)
        {
            std::cout << ' ' << nom;
        }
    }
    std::cout << '\n';

    return 0;
}