#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Ligne
{
    int numero;
    std::string auteur;
    std::vector<int> deps;
    std::string texte;
    bool gardee = true;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle;
    int r;
    std::cin >> cle >> r;

    std::vector<int> lignesDefaut(r);
    for (int i = 0; i < r; ++i)
    {
        std::cin >> lignesDefaut[i];
    }

    int n;
    std::cin >> n;

    std::vector<Ligne> lignes(n);
    std::vector<int> indexParNumero(n + 1, -1);

    for (int i = 0; i < n; ++i)
    {
        Ligne& l = lignes[i];
        std::cin >> l.numero >> l.auteur;

        int d;
        std::cin >> d;
        l.deps.resize(d);
        for (int j = 0; j < d; ++j)
        {
            std::cin >> l.deps[j];
        }

        std::getline(std::cin, l.texte);
        if (!l.texte.empty() && l.texte[0] == ' ')
        {
            l.texte.erase(0, 1);
        }

        indexParNumero[l.numero] = i;
    }

    int essais = 0;
    int refus = 0;
    std::vector<int> decisives;

    for (int i = n - 1; i >= 0; --i)
    {
        ++essais;
        lignes[i].gardee = false;

        bool compile = true;

        for (int j = 0; j < n && compile; ++j)
        {
            if (!lignes[j].gardee)
            {
                continue;
            }

            for (int dep : lignes[j].deps)
            {
                int idx = indexParNumero[dep];
                if (idx != -1 && !lignes[idx].gardee)
                {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile)
        {
            lignes[i].gardee = true;
            ++refus;
            continue;
        }

        bool defautPresent = true;

        for (int num : lignesDefaut)
        {
            int idx = indexParNumero[num];
            if (idx == -1 || !lignes[idx].gardee)
            {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent)
        {
            lignes[i].gardee = true;
            decisives.push_back(lignes[i].numero);
        }
    }

    std::sort(decisives.begin(), decisives.end());

    int nbGardees = 0;
    for (const Ligne& l : lignes)
    {
        if (l.gardee)
        {
            ++nbGardees;
            std::cout << l.numero << ' ' << l.texte << '\n';
        }
    }

    std::cout << "LIGNES " << nbGardees << '\n';
    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "REFUS " << refus << '\n';

    std::cout << "DECISIVES";
    for (int num : decisives)
    {
        std::cout << ' ' << num;
    }
    std::cout << '\n';

    int plusPetiteAPP = -1;
    for (int num : decisives)
    {
        int idx = indexParNumero[num];
        if (idx != -1 && lignes[idx].auteur == "APP")
        {
            if (plusPetiteAPP == -1 || num < plusPetiteAPP)
            {
                plusPetiteAPP = num;
            }
        }
    }

    if (plusPetiteAPP != -1)
    {
        std::cout << "VERDICT REGARDEZ_LIGNE " << plusPetiteAPP << '\n';
    }
    else
    {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}