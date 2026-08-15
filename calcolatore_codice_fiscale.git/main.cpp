#include <iostream>
#include <cctype>   
#include <limits>  
#include "header.hpp"

int main() {
    std::string lista_consonanti = "BCDFGHJKLMNPQRSTVWXYZbcdfghjklmnpqrstvwxyz";
    std::string lista_vocali = "AEIOUaeiou";
    
    // Carichiamo il file dei comuni all'avvio del programma
    std::map<std::string, std::string> mappa_comuni = carica_comuni("comuni.txt");
    if (mappa_comuni.empty()) {
        std::cerr << "Attenzione: il file dei comuni non e' stato caricato o e' vuoto." << std::endl;
    }

    std::string nome, cognome, comune_nascita, codice_comune;
    char sesso;
    int giorno = 0, mese = 0, anno = 0;

    std::cout << "--- CALCOLATORE CODICE FISCALE ---\n\n";

    std::cout << "Inserisci il tuo nome: ";
    std::getline(std::cin >> std::ws, nome); 
    
    std::cout << "Inserisci il tuo cognome: ";
    std::getline(std::cin >> std::ws, cognome);
    
    // Controllo Sesso
    do {
        std::cout << "Inserisci il tuo sesso (M/F): ";
        std::cin >> sesso;
        sesso = std::toupper(sesso);
        if (sesso != 'M' && sesso != 'F') {
            std::cout << "Errore: Inserisci solo 'M' o 'F'.\n";
        }
    } while (sesso != 'M' && sesso != 'F');
    
    // Controllo Anno
    do {
        std::cout << "Inserisci l'anno di nascita (es. 1990): ";
        if (!(std::cin >> anno)) { // Se l'inserimento fallisce 
            std::cout << "Errore: Devi inserire un numero valido.\n";
            std::cin.clear(); // Pulisce l'errore
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Svuota il buffer
            anno = 0; // Forza la ripetizione
        }
    } while (anno == 0);

    // Controllo Mese
    do {
        std::cout << "Inserisci il mese di nascita (1-12): ";
        if (!(std::cin >> mese)) {
            std::cout << "Errore: Devi inserire un numero valido.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            mese = 0;
            continue; // Salta i controlli successivi e ricomincia il ciclo
        }
        if (mese < 1 || mese > 12) {
            std::cout << "Errore: Il mese deve essere compreso tra 1 e 12.\n";
        }
    } while (mese < 1 || mese > 12);
    
    // Controllo Giorno
    do {
        std::cout << "Inserisci il giorno di nascita (1-31): ";
        if (!(std::cin >> giorno)) {
            std::cout << "Errore: Devi inserire un numero valido.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            giorno = 0;
            continue;
        }
        if (giorno < 1 || giorno > 31) {
            std::cout << "Errore: Il giorno deve essere compreso tra 1 e 31.\n";
        }
    } while (giorno < 1 || giorno > 31);
    
    // Controllo Comune
    do {
        std::cout << "Inserisci il comune di nascita: ";
        std::getline(std::cin >> std::ws, comune_nascita);
        
        codice_comune = calcola_cod_comune(comune_nascita, mappa_comuni);
        
        if (codice_comune == "????") {
            std::cout << "Errore: Comune non trovato nel database. Riprova.\n";
        }
    } while (codice_comune == "????");

    // calcolo del codice fiscale
    std::string codice_cognome = calcola_cognome(cognome, lista_consonanti, lista_vocali);
    std::string codice_nome = calcola_nome(nome, lista_consonanti, lista_vocali);
    std::string codice_giorno = calcola_cod_giorno(giorno, sesso);
    char codice_mese = calcola_cod_mese(mese);
    std::string codice_anno = calcola_cod_anno(anno);
    
    std::string codice_fiscale_parziale = codice_cognome + codice_nome + codice_anno + codice_mese + codice_giorno + codice_comune;
    
    char codice_controllo = calcola_cod_controllo(codice_fiscale_parziale);

    std::cout << "\n===================================";
    std::cout << "\nCodice fiscale: " << codice_fiscale_parziale << codice_controllo;
    std::cout << "\n===================================\n";

    return 0;  
}