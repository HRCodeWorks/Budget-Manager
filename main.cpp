#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

// Classe Categorie
class Categorie {
public:
    string nom_cat;
    double budget_max, depense, pourcentage;

    Categorie(string nom_cat, double pourcentage, double budget_max, double depense) {
        this->nom_cat = nom_cat;
        this->budget_max = budget_max;
        this->depense = depense;
        this->pourcentage = pourcentage;
    }

    void mise_a_jour(double montant) {
        this->budget_max += (montant * pourcentage) / 100;
    }

    double getReste() const { return budget_max - depense; }
    double getPourcentageUtilise() const {
        return budget_max > 0 ? (depense / budget_max) * 100 : 0;
    }
};

// Classe Button
class Button {
private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color normalColor, hoverColor;
    bool isHovered;

public:
    Button(float x, float y, float width, float height, const string& label,
        sf::Font& font, sf::Color normal = sf::Color(70, 130, 180)) {
        shape.setPosition(x, y);
        shape.setSize(sf::Vector2f(width, height));
        normalColor = normal;
        hoverColor = sf::Color(100, 160, 210);
        shape.setFillColor(normalColor);
        shape.setOutlineThickness(2);
        shape.setOutlineColor(sf::Color(50, 50, 50));

        text.setFont(font);
        text.setString(label);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::Black);

        sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.left + textBounds.width / 2.0f,
                       textBounds.top + textBounds.height / 2.0f);
        text.setPosition(x + width / 2.0f, y + height / 2.0f);

        isHovered = false;
    }

    void update(sf::Vector2i mousePos) {
        if (shape.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                             static_cast<float>(mousePos.y))) {
            isHovered = true;
            shape.setFillColor(hoverColor);
        } else {
            isHovered = false;
            shape.setFillColor(normalColor);
        }
    }

    bool isClicked() const {
        return isHovered;
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
        window.draw(text);
    }

    void setPosition(float x, float y) {
        shape.setPosition(x, y);
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.left + textBounds.width / 2.0f,
                       textBounds.top + textBounds.height / 2.0f);
        text.setPosition(x + shape.getSize().x / 2.0f, y + shape.getSize().y / 2.0f);
    }
};

// Classe InputBox
class InputBox {
private:
    sf::RectangleShape box;
    sf::Text text;
    sf::Text label;
    string input;
    bool isActive;

public:
    InputBox(float x, float y, float width, float height, const string& labelText, sf::Font& font, sf::Font& fontTX) {
        box.setPosition(x, y);
        box.setSize(sf::Vector2f(width, height));
        box.setFillColor(sf::Color(240, 240, 240));
        box.setOutlineThickness(2);
        box.setOutlineColor(sf::Color(180, 180, 180));

        text.setFont(fontTX);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::Black);
        text.setPosition(x+10, y+2);

        label.setFont(font);
        label.setString(labelText);
        label.setCharacterSize(35);
        label.setFillColor(sf::Color(50, 50, 50));
        label.setPosition(x, y - 45);

        isActive = false;
        input = "";
    }

    void setActive(bool active) {
        isActive = active;
        box.setOutlineColor(active ? sf::Color(70, 130, 180) : sf::Color(180, 180, 180));
        box.setOutlineThickness(active ? 3 : 2);
    }

    bool contains(sf::Vector2i mousePos) {
        return box.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                              static_cast<float>(mousePos.y));
    }

    void handleInput(sf::Event& event) {
        if (!isActive) return;

        if (event.type == sf::Event::TextEntered) {
            if (event.text.unicode == 8 && !input.empty()) { // Backspace
                input.pop_back();
            } else if (event.text.unicode == 13) { // Enter
                return;
            } else if (event.text.unicode < 128 && event.text.unicode >= 32) {
                input += static_cast<char>(event.text.unicode);
            }
            text.setString(input);
        }
    }

    string getString() const { return input; }
    void clear() { input = ""; text.setString(""); }
    void setString(const string& str) { input = str; text.setString(str); }

    void setPosition(float x, float y) {
        box.setPosition(x, y);
        text.setPosition(x + 10, y + 10);
        label.setPosition(x, y - 25);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(box);
        window.draw(label);
        window.draw(text);
    }
};

// Fonctions utilitaires
void saveData(const string& nom, const string& prenom, double revenu,
              const vector<Categorie>& tab, double pourcentageEpargne, double montantEpargne) {
    ofstream file("data.txt");
    file << nom << endl << prenom << endl << revenu << endl;
    file << pourcentageEpargne << endl;
    file << montantEpargne << endl;
    file << tab.size() << endl;
    for (auto &c : tab) {
        file << c.nom_cat << " " << c.pourcentage << " " << c.budget_max << " " << c.depense << endl;
    }
    file.close();
}

bool loadData(string& nom, string& prenom, double& revenu,
              vector<Categorie>& tab, double& pourcentageEpargne, double& montantEpargne) {
    ifstream file("data.txt");
    if (!file.good()) return false;

    file >> nom >> prenom >> revenu;
    file >> pourcentageEpargne;
    file >> montantEpargne;

    int size;
    file >> size;
    tab.clear();
    for (int i = 0; i < size; i++) {
        string nom_cat;
        double pourcentage, budget_max, depense;
        file >> nom_cat >> pourcentage >> budget_max >> depense;
        tab.push_back(Categorie(nom_cat, pourcentage, budget_max, depense));
    }
    file.close();
    return true;
}

void resetData() {
    remove("data.txt");
}

void calculerEpargne(double revenu, double& pourcentageEpargne,
                     double& montantEpargne, bool parDefaut) {
    if (parDefaut) {
        pourcentageEpargne = 10;
    }
    montantEpargne = revenu * pourcentageEpargne / 100;
}

double revenuDisponible(double revenu, double montantEpargne) {
    return revenu - montantEpargne;
}

// Fonction pour centrer le texte horizontalement
void centerText(sf::Text& text, float xPosition) {
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(textBounds.left + textBounds.width / 2.0f, 0);
    text.setPosition(xPosition, text.getPosition().y);
}

int main() {
    // Création de la fenêtre
    sf::RenderWindow window(sf::VideoMode(800, 600), "Budget Manager Pro", sf::Style::Close);
    window.setFramerateLimit(60);

    // Chargement de la police
    sf::Font font;
    if (!font.loadFromFile("FREESCPT.ttf")) {
        // Fallback si n'est pas trouvé
        if (!font.loadFromFile("C:/Windows/Fonts/FREESCPT.ttf")) {
            cout << "Erreur: Police non trouvee!" << endl;
            return -1;
        }
    }
     sf::Font fontBouton;
    if (!fontBouton.loadFromFile("FORTE.ttf")) {
        // Fallback si n'est pas trouvé
        if (!fontBouton.loadFromFile("C:/Windows/Fonts/FORTE.ttf")) {
            cout << "Erreur: Police non trouvee!" << endl;
            return -1;
        }
    }
    sf::Font fontTXT;
    if (!fontTXT.loadFromFile("BOD_B.ttf")) {
        // Fallback si n'est pas trouvé
        if (!fontTXT.loadFromFile("C:/Windows/Fonts/BOD_B.ttf")) {
            cout << "Erreur: Police non trouvee!" << endl;
            return -1;
        }
    }

    // Variables
    string nom = "", prenom = "";
    double revenu = 0;
    vector<Categorie> categories;
    double pourcentageEpargne = 0;
    double montantEpargne = 0;
    bool epargneParDefaut = false;

    enum Screen {
        ACCUEIL,
        SETUP,
        MENU_PRINCIPAL,
        AJOUTER_DEPENSE,
        RAPPORT,
        AJOUTER_REVENU,
        NOUVELLE_CATEGORIE,
        RESET,
        EPARGNE
    };

    Screen currentScreen = ACCUEIL;

    // Variables pour les input boxes
    InputBox* activeInput = nullptr;
    string messageInfo = "";
    float messageTimer = 0;

    // Charger les données
    bool dataLoaded = loadData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);
    if (dataLoaded) {
        currentScreen = MENU_PRINCIPAL;
    } else {
        currentScreen = SETUP;
    }

    // Création des éléments d'interface une seule fois
    // Écran SETUP
    InputBox inputNom(250, 220, 300, 40, "Nom:", font, fontTXT);
    InputBox inputPrenom(250, 300, 300, 40, "Prenom:", font, fontTXT);
    InputBox inputRevenu(250, 380, 300, 40, "Revenu mensuel:", font, fontTXT);
    Button btnValider(300, 460, 200, 50, "Valider", fontBouton, sf::Color(100, 180, 100));

    // Écran AJOUTER_DEPENSE
    InputBox inputCategorie(240, 260, 300, 40, "Nom de la categorie:", font, fontTXT);
    InputBox inputMontant(240, 340, 300, 40, "Montant depense:", font, fontTXT);
    Button btnAjouterDepense(210, 450, 150, 50, "Ajouter", fontBouton, sf::Color(100, 180, 100));
    Button btnRetourDepense(420, 450, 150, 50, "Retour", fontBouton);

    // Écran AJOUTER_REVENU
    InputBox inputRevenuAdd(250, 260, 300, 40, "Montant a ajouter:", font, fontTXT);
    Button btnAjouterRevenu(210, 400, 150, 50, "Ajouter", fontBouton, sf::Color(100, 180, 100));
    Button btnRetourRevenu(440, 400, 150, 50, "Retour", fontBouton);

    // Écran NOUVELLE_CATEGORIE
    InputBox inputNomCat(250, 220, 300, 40, "Nom de la categorie:", font, fontTXT);
    InputBox inputPourcentage(250, 310, 300, 40, "Pourcentage du budget (%):", font, fontTXT);
    Button btnAjouterCategorie(180, 450, 150, 50, "Ajouter", fontBouton, sf::Color(100, 180, 100));
    Button btnRetourCategorie(480, 450, 150, 50, "Retour", fontBouton);

    // Écran EPARGNE
    InputBox inputPerso(240, 230, 300, 40, "Pourcentage personnalise (%):", font, fontTXT);
    Button btnDefaut(240, 290, 300, 45, "Epargne par defaut (10%)", fontBouton, sf::Color(100, 160, 200));
    Button btnValiderEpargne(200, 450, 150, 50, "Valider", fontBouton, sf::Color(100, 180, 100));
    Button btnRetourEpargne(440, 450, 150, 50, "Retour", fontBouton);

    // Écran RAPPORT
    Button btnRetourRapport(300, 500, 200, 50, "Retour", fontBouton);

    // Écran RESET
    Button btnConfirmer(200, 450, 170, 50, "OUI, Supprimer", fontBouton, sf::Color(220, 80, 80));
    Button btnAnnuler(440, 450, 170, 50, "NON, Annuler", fontBouton, sf::Color(100, 180, 100));

    // Écran MENU_PRINCIPAL
    Button btnDepense(125, 200, 250, 50, "Ajouter Depense", fontBouton, sf::Color(150, 240, 150));
    Button btnRapport(125, 360, 250, 50, "Afficher Rapport", fontBouton, sf::Color(100, 180, 100));
    Button btnRevenu(125, 280, 250, 50, "Ajouter Revenu", fontBouton, sf::Color(130, 220, 130));
    Button btnCategorie(425, 200, 250, 50, "Nouvelle Categorie", fontBouton, sf::Color(150, 240, 150));
    Button btnEpargne(425, 280, 250, 50, "Definir Epargne", fontBouton, sf::Color(130, 220, 130));
    Button btnReset(425, 360, 250, 50, "Reinitialiser", fontBouton, sf::Color(100, 180, 100));
    Button btnQuitter(275, 440, 250, 50, "Sauvegarder et Quitter", fontBouton, sf::Color(70, 120, 70));

    // Clock pour les animations
    sf::Clock clock;

    // Boucle principale
    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        float deltaTime = clock.restart().asSeconds();

        // Diminuer le timer du message
        if (messageTimer > 0) {
            messageTimer -= deltaTime;
        }

        // Variable pour détecter les clics dans cette frame
        bool mouseClickedThisFrame = false;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                // Sauvegarder avant de quitter
                if (!nom.empty() && !prenom.empty()) {
                    loadData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);
                }
                window.close();
            }

            // Gestion des inputs
            if (activeInput) {
                activeInput->handleInput(event);
            }

            // Détection des clics
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                mouseClickedThisFrame = true;
            }
        }

        window.clear(sf::Color(240, 255, 240));

        // Titre principal centré
        sf::Text title;
        title.setFont(font);
        title.setString("- Budget Manager -");
        title.setCharacterSize(70);
        title.setFillColor(sf::Color(0, 120, 0));
        title.setStyle(sf::Text::Bold);
        title.setPosition(0, 10); // Position temporaire pour calcul
        centerText(title, 400);
        window.draw(title);

        // Message d'information
        if (messageTimer > 0) {
            sf::Text msgText;
            msgText.setFont(font);
            msgText.setString(messageInfo);
            msgText.setCharacterSize(35);
            msgText.setFillColor(sf::Color(180, 0, 0));
            msgText.setStyle(sf::Text::Bold);
            msgText.setPosition(0,100);
            centerText(msgText,400);
            window.draw(msgText);
        }

        // Écran SETUP (première utilisation)
        if (currentScreen == SETUP) {
            sf::Text instructions;
            instructions.setFont(font);
            instructions.setString("Premiere utilisation - Configuration initiale");
            instructions.setCharacterSize(35);
            instructions.setFillColor(sf::Color(80, 80, 80));
            instructions.setPosition(0, 130);
            centerText(instructions, 400);
            window.draw(instructions);

            inputNom.draw(window);
            inputPrenom.draw(window);
            inputRevenu.draw(window);

            btnValider.update(mousePos);
            btnValider.draw(window);

            // Gestion des clics avec l'événement
            if (mouseClickedThisFrame) {
                if (inputNom.contains(mousePos)) {
                    inputNom.setActive(true);
                    inputPrenom.setActive(false);
                    inputRevenu.setActive(false);
                    activeInput = &inputNom;
                } else if (inputPrenom.contains(mousePos)) {
                    inputNom.setActive(false);
                    inputPrenom.setActive(true);
                    inputRevenu.setActive(false);
                    activeInput = &inputPrenom;
                } else if (inputRevenu.contains(mousePos)) {
                    inputNom.setActive(false);
                    inputPrenom.setActive(false);
                    inputRevenu.setActive(true);
                    activeInput = &inputRevenu;
                } else if (btnValider.isClicked()) {
                    nom = inputNom.getString();
                    prenom = inputPrenom.getString();
                    try {
                        revenu = stod(inputRevenu.getString());
                        if (!nom.empty() && !prenom.empty() && revenu > 0) {
                            saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);
                            currentScreen = MENU_PRINCIPAL;
                            messageInfo = "Configuration enregistree avec succes!";
                            messageTimer = 3.0f;
                        } else {
                            messageInfo = "Erreur: Tous les champs doivent etre remplis!";
                            messageTimer = 3.0f;
                        }
                    } catch (...) {
                        messageInfo = "Erreur: Verifiez vos donnees!";
                        messageTimer = 3.0f;
                    }
                }
            }
        }

        // Écran Menu Principal
        else if (currentScreen == MENU_PRINCIPAL) {
            // Affichage du nom et revenu centré
            sf::Text userInfo;
            userInfo.setFont(font);
            userInfo.setString("Bienvenue " + nom + " " + prenom + " | Revenu: " + to_string((int)revenu) + " DT");
            userInfo.setCharacterSize(35);
            userInfo.setFillColor(sf::Color(80, 80, 80));
            userInfo.setPosition(0, 130);
            centerText(userInfo, 400);
            window.draw(userInfo);

            // Mettre à jour et dessiner les boutons
            btnDepense.update(mousePos);
            btnRapport.update(mousePos);
            btnRevenu.update(mousePos);
            btnCategorie.update(mousePos);
            btnEpargne.update(mousePos);
            btnReset.update(mousePos);
            btnQuitter.update(mousePos);

            // Gestion des clics avec l'événement
            if (mouseClickedThisFrame) {
                if (btnDepense.isClicked()) {
                    currentScreen = AJOUTER_DEPENSE;
                    inputCategorie.clear();
                    inputMontant.clear();
                }
                else if (btnRapport.isClicked()) {
                    currentScreen = RAPPORT;
                }
                else if (btnRevenu.isClicked()) {
                    currentScreen = AJOUTER_REVENU;
                    inputRevenuAdd.clear();
                }
                else if (btnCategorie.isClicked()) {
                    currentScreen = NOUVELLE_CATEGORIE;
                    inputNomCat.clear();
                    inputPourcentage.clear();
                }
                else if (btnEpargne.isClicked()) {
                    currentScreen = EPARGNE;
                    inputPerso.clear();
                }
                else if (btnReset.isClicked()) {
                    currentScreen = RESET;
                }
                else if (btnQuitter.isClicked()) {
                    saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);
                    window.close();
                }
            }

            // Dessiner tous les boutons
            btnDepense.draw(window);
            btnRapport.draw(window);
            btnRevenu.draw(window);
            btnCategorie.draw(window);
            btnEpargne.draw(window);
            btnReset.draw(window);
            btnQuitter.draw(window);
        }

        // Écran Ajouter Dépense
        else if (currentScreen == AJOUTER_DEPENSE) {
            sf::Text subtitle;
            subtitle.setFont(font);
            subtitle.setString("Ajouter une depense");
            subtitle.setCharacterSize(44);
            subtitle.setFillColor(sf::Color(70, 130, 180));
            subtitle.setPosition(0, 130);
            centerText(subtitle, 400);
            window.draw(subtitle);

            inputCategorie.draw(window);
            inputMontant.draw(window);

            btnAjouterDepense.update(mousePos);
            btnRetourDepense.update(mousePos);
            btnAjouterDepense.draw(window);
            btnRetourDepense.draw(window);

            if (mouseClickedThisFrame) {
                if (inputCategorie.contains(mousePos)) {
                    inputCategorie.setActive(true);
                    inputMontant.setActive(false);
                    activeInput = &inputCategorie;
                } else if (inputMontant.contains(mousePos)) {
                    inputCategorie.setActive(false);
                    inputMontant.setActive(true);
                    activeInput = &inputMontant;
                } else if (btnAjouterDepense.isClicked()) {
                    string nomCat = inputCategorie.getString();
                    try {
                        double montant = stod(inputMontant.getString());
                        bool trouve = false;

                        for (auto& cat : categories) {
                            if (cat.nom_cat == nomCat) {
                                cat.depense += montant;
                                trouve = true;

                                if (cat.getReste() < 0) {
                                    messageInfo = "ALERTE: Budget depasse pour " + nomCat + "!";
                                } else if (cat.getReste() < 10) {
                                    messageInfo = "Attention: Il reste moins de 10 DT dans " + nomCat;
                                } else {
                                    messageInfo = "Depense ajoutee avec succes!";
                                }
                                messageTimer = 3.0f;

                                inputCategorie.clear();
                                inputMontant.clear();
                                saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);
                                break;
                            }
                        }

                        if (!trouve) {
                            messageInfo = "Categorie introuvable!";
                            messageTimer = 3.0f;
                        }
                    } catch (...) {
                        messageInfo = "Montant invalide!";
                        messageTimer = 3.0f;
                    }
                } else if (btnRetourDepense.isClicked()) {
                    inputCategorie.clear();
                    inputMontant.clear();
                    inputCategorie.setActive(false);
                    inputMontant.setActive(false);
                    currentScreen = MENU_PRINCIPAL;
                }
            }
        }

        // Écran Rapport
        else if (currentScreen == RAPPORT) {
            sf::Text subtitle;
            subtitle.setFont(font);
            subtitle.setString("Rapport des depenses");
            subtitle.setCharacterSize(44);
            subtitle.setFillColor(sf::Color(70, 130, 180));
            subtitle.setPosition(0, 100);
            centerText(subtitle, 400);
            window.draw(subtitle);

            // Afficher l'épargne
            sf::Text epargneTxt;
            epargneTxt.setFont(font);
            epargneTxt.setCharacterSize(30);
            epargneTxt.setFillColor(sf::Color(100, 170, 120));
            epargneTxt.setString("Epargne : " + to_string((int)montantEpargne) +
                                " DT (" + to_string((int)pourcentageEpargne) + "%)");
            epargneTxt.setPosition(100, 170);
            window.draw(epargneTxt);

            // Affichage des catégories
            float yPos = 220;
            double depenseTotal = 0;

            for (auto& cat : categories) {
                depenseTotal += cat.depense;

                // Barre de progression
                sf::RectangleShape barre(sf::Vector2f(650, 40));
                barre.setPosition(75, yPos);
                barre.setFillColor(sf::Color(220, 220, 220));
                barre.setOutlineThickness(1);
                barre.setOutlineColor(sf::Color(180, 180, 180));

                double pourcentage = cat.getPourcentageUtilise();
                if (pourcentage > 100) pourcentage = 100;

                sf::RectangleShape progression(sf::Vector2f(650 * (pourcentage / 100.0), 40));
                progression.setPosition(75, yPos);

                if (pourcentage >= 100) progression.setFillColor(sf::Color(220, 80, 80));
                else if (pourcentage >= 90) progression.setFillColor(sf::Color(230, 150, 80));
                else if (pourcentage >= 70) progression.setFillColor(sf::Color(230, 200, 80));
                else progression.setFillColor(sf::Color(100, 180, 100));

                window.draw(barre);
                window.draw(progression);

                // Texte catégorie
                sf::Text catText;
                catText.setFont(font);
                catText.setString(cat.nom_cat + ": " + to_string((int)cat.depense) + "/" +
                                  to_string((int)cat.budget_max) + " DT (" +
                                  to_string((int)cat.getPourcentageUtilise()) + "%)");
                catText.setCharacterSize(25);
                catText.setFillColor(sf::Color::Black);
                catText.setPosition(110, yPos + 10);
                window.draw(catText);

                yPos += 40;
            }

            // Total
            sf::Text totalText;
            totalText.setFont(font);
            totalText.setString("Total depense: " + to_string((int)depenseTotal) + " DT | Reste: " +
                                to_string((int)(revenu - montantEpargne - depenseTotal)) + " DT");
            totalText.setCharacterSize(30);
            totalText.setFillColor(sf::Color(70, 130, 180));
            totalText.setStyle(sf::Text::Bold);
            totalText.setPosition(150, yPos + 10);
            window.draw(totalText);

            btnRetourRapport.update(mousePos);
            btnRetourRapport.draw(window);

            // Gestion du clic sur Retour
            if (mouseClickedThisFrame) {
                if (btnRetourRapport.isClicked()) {
                    currentScreen = MENU_PRINCIPAL;
                }
            }
        }

        // Écran Ajouter Revenu
        else if (currentScreen == AJOUTER_REVENU) {
            sf::Text subtitle;
            subtitle.setFont(font);
            subtitle.setString("Ajouter un revenu supplementaire");
            subtitle.setCharacterSize(44);
            subtitle.setFillColor(sf::Color(70, 130, 180));
            subtitle.setPosition(0, 120);
            centerText(subtitle, 400);
            window.draw(subtitle);

            inputRevenuAdd.draw(window);

            btnAjouterRevenu.update(mousePos);
            btnRetourRevenu.update(mousePos);
            btnAjouterRevenu.draw(window);
            btnRetourRevenu.draw(window);

            if (mouseClickedThisFrame) {
                if (inputRevenuAdd.contains(mousePos)) {
                    inputRevenuAdd.setActive(true);
                    activeInput = &inputRevenuAdd;
                } else if (btnAjouterRevenu.isClicked()) {
                    try {
                        double montant = stod(inputRevenuAdd.getString());
                        revenu += montant;

                        // Recalcul épargne
                        calculerEpargne(revenu, pourcentageEpargne, montantEpargne, epargneParDefaut);

                        // Recalcul budgets catégories
                        double revenuDispo = revenuDisponible(revenu, montantEpargne);
                        for (auto& cat : categories) {
                            cat.budget_max = (revenuDispo * cat.pourcentage) / 100;
                        }

                        saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);
                        messageInfo = "Revenu ajoute avec succes!";
                        messageTimer = 3.0f;
                        inputRevenuAdd.clear();
                    } catch (...) {
                        messageInfo = "Montant invalide!";
                        messageTimer = 3.0f;
                    }
                } else if (btnRetourRevenu.isClicked()) {
                    inputRevenuAdd.clear();
                    inputRevenuAdd.setActive(false);
                    currentScreen = MENU_PRINCIPAL;
                }
            }
        }

        // Écran Nouvelle Catégorie
        else if (currentScreen == NOUVELLE_CATEGORIE) {
            sf::Text subtitle;
            subtitle.setFont(font);
            subtitle.setString("Creer une nouvelle categorie");
            subtitle.setCharacterSize(44);
            subtitle.setFillColor(sf::Color(70, 130, 180));
            subtitle.setPosition(0, 125);
            centerText(subtitle, 400);
            window.draw(subtitle);

            // Calculer pourcentage total utilisé
            double pourcentageTotal = pourcentageEpargne;
            for (auto& cat : categories) {
                pourcentageTotal += cat.pourcentage;
            }

            sf::Text infoText;
            infoText.setFont(font);
            infoText.setString("Pourcentage utilise: " + to_string((int)pourcentageTotal) + "% / 100%");
            infoText.setCharacterSize(32);
            infoText.setFillColor(pourcentageTotal >= 100 ? sf::Color(220, 80, 80) : sf::Color(80, 80, 80));
            infoText.setPosition(250, 360);
            window.draw(infoText);

            inputNomCat.draw(window);
            inputPourcentage.draw(window);

            btnAjouterCategorie.update(mousePos);
            btnRetourCategorie.update(mousePos);
            btnAjouterCategorie.draw(window);
            btnRetourCategorie.draw(window);
                    if (mouseClickedThisFrame) {
            if (inputNomCat.contains(mousePos)) {
                inputNomCat.setActive(true);
                inputPourcentage.setActive(false);
                activeInput = &inputNomCat;
            } else if (inputPourcentage.contains(mousePos)) {
                inputNomCat.setActive(false);
                inputPourcentage.setActive(true);
                activeInput = &inputPourcentage;
            } else if (btnAjouterCategorie.isClicked()) {
                string nomCat = inputNomCat.getString();
                try {
                    double pourcent = stod(inputPourcentage.getString());

                    if (pourcentageTotal + pourcent > 100) {
                        messageInfo = "Erreur: Le pourcentage total depasse 100%!";
                        messageTimer = 3.0f;
                    } else if (nomCat.empty() || pourcent <= 0) {
                        messageInfo = "Erreur: Donnees invalides!";
                        messageTimer = 3.0f;
                    } else {
                        double budgetMax = (revenuDisponible(revenu, montantEpargne) * pourcent) / 100;
                        categories.push_back(Categorie(nomCat, pourcent, budgetMax, 0));
                        saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);

                        messageInfo = "Categorie ajoutee avec succes!";
                        messageTimer = 3.0f;
                        inputNomCat.clear();
                        inputPourcentage.clear();
                    }
                } catch (...) {
                    messageInfo = "Pourcentage invalide!";
                    messageTimer = 3.0f;
                }
            } else if (btnRetourCategorie.isClicked()) {
                inputNomCat.clear();
                inputPourcentage.clear();
                inputNomCat.setActive(false);
                inputPourcentage.setActive(false);
                currentScreen = MENU_PRINCIPAL;
            }
        }
    }

    // Écran Reset
    else if (currentScreen == RESET) {
        sf::Text warningText;
        warningText.setFont(font);
        warningText.setString("ATTENTION !");
        warningText.setCharacterSize(44);
        warningText.setFillColor(sf::Color(220, 80, 80));
        warningText.setStyle(sf::Text::Bold);
        warningText.setPosition(0, 180);
        centerText(warningText, 400);
        window.draw(warningText);

        sf::Text infoText;
        infoText.setFont(font);
        infoText.setString("Cette action va supprimer TOUTES vos donnees !\n\nVoulez-vous vraiment continuer ?");
        infoText.setCharacterSize(35);
        infoText.setFillColor(sf::Color(80, 80, 80));
        infoText.setPosition(0, 280);
        centerText(infoText, 400);
        window.draw(infoText);

        btnConfirmer.update(mousePos);
        btnAnnuler.update(mousePos);
        btnConfirmer.draw(window);
        btnAnnuler.draw(window);

        if (mouseClickedThisFrame) {
            if (btnConfirmer.isClicked()) {
                resetData();
                nom = "";
                prenom = "";
                revenu = 0;
                categories.clear();
                pourcentageEpargne = 0;
                montantEpargne = 0;
                currentScreen = SETUP;
                messageInfo = "Donnees reinitialisees avec succes!";
                messageTimer = 3.0f;

                // Réinitialiser les champs
                inputNom.clear();
                inputPrenom.clear();
                inputRevenu.clear();
            } else if (btnAnnuler.isClicked()) {
                currentScreen = MENU_PRINCIPAL;
            }
        }
    }

    // Écran Epargne
    else if (currentScreen == EPARGNE) {
        sf::Text titre;
        titre.setFont(font);
        titre.setString("Gestion de l'epargne");
        titre.setCharacterSize(44);
        titre.setFillColor(sf::Color(70, 130, 180));
        titre.setPosition(0, 130);
        centerText(titre, 400);
        window.draw(titre);

        // Afficher l'épargne actuelle
        sf::Text actuel;
        actuel.setFont(font);
        actuel.setCharacterSize(35);
        actuel.setFillColor(sf::Color(80, 80, 80));
        actuel.setString("Epargne actuelle : " +
                to_string((int)pourcentageEpargne) + "%  (" +
            to_string((int)montantEpargne) + " DT)");
        actuel.setPosition(0, 380);
        centerText(actuel, 400);
        window.draw(actuel);

        inputPerso.draw(window);

        btnDefaut.update(mousePos);
        btnValiderEpargne.update(mousePos);
        btnRetourEpargne.update(mousePos);

        btnDefaut.draw(window);
        btnValiderEpargne.draw(window);
        btnRetourEpargne.draw(window);

        if (mouseClickedThisFrame) {
            if (inputPerso.contains(mousePos)) {
                inputPerso.setActive(true);
                activeInput = &inputPerso;
            } else if (btnDefaut.isClicked()) {
                epargneParDefaut = true;
                calculerEpargne(revenu, pourcentageEpargne, montantEpargne, true);

                double revenuDispo = revenuDisponible(revenu, montantEpargne);
                for (auto& cat : categories) {
                    cat.budget_max = (revenuDispo * cat.pourcentage) / 100;
                }
                saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);

                messageInfo = "Epargne par defaut (10%) activee";
                messageTimer = 3;
            } else if (btnValiderEpargne.isClicked()) {
                try {
                    double val = stod(inputPerso.getString());
                    if (val >= 0 && val <= 50) {
                        epargneParDefaut = false;
                        pourcentageEpargne = val;
                        calculerEpargne(revenu, pourcentageEpargne, montantEpargne, false);

                        double revenuDispo = revenuDisponible(revenu, montantEpargne);
                        for (auto& cat : categories) {
                            cat.budget_max = (revenuDispo * cat.pourcentage) / 100;
                        }
                        saveData(nom, prenom, revenu, categories, pourcentageEpargne, montantEpargne);

                        messageInfo = "Epargne personnalisee enregistree";
                        messageTimer = 3;
                        inputPerso.clear();
                    } else {
                        messageInfo = "Pourcentage doit etre entre 0 et 50%";
                        messageTimer = 3;
                    }
                } catch (...) {
                    messageInfo = "Pourcentage invalide";
                    messageTimer = 3;
                }
            } else if (btnRetourEpargne.isClicked()) {
                inputPerso.clear();
                inputPerso.setActive(false);
                currentScreen = MENU_PRINCIPAL;
            }
        }
    }

    window.display();
}

return 0;
}
