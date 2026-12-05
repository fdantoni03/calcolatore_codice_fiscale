#include <string>  
#include <cctype>      
#include <algorithm>
#include <stdexcept>
#include <fstream>  
#include <map>      
#include <sstream>  
#include "header.hpp"





// ===========================================================
std::map<std::string, std::string> carica_comuni(const std::string& nome_file) {
    std::map<std::string, std::string> mappa;
    std::ifstream file(nome_file);
    
    if (!file.is_open()) {
        return mappa;
    }

    std::string riga;
    while (std::getline(file, riga)) {
        std::stringstream ss(riga);
        std::string comune, codice;
        
        // Separiamo la riga usando la virgola
        if (std::getline(ss, comune, ',') && std::getline(ss, codice)) {
            // Assicuriamoci che la chiave (il comune letto dal file) sia tutta maiuscola
            std::transform(comune.begin(), comune.end(), comune.begin(), ::toupper);
            
            // Rimuoviamo eventuali spazi extra alla fine del comune (es. "ROMA ")
            comune.erase(comune.find_last_not_of(" \n\r\t") + 1);
            codice.erase(codice.find_last_not_of(" \n\r\t") + 1);
            
            mappa[comune] = codice;
        }
    }
    file.close();
    return mappa;
}


// ===========================================================
std::string calcola_cod_comune(std::string comune, const std::map<std::string, std::string>& mappa_comuni) {
    // Converte il comune inserito dall'utente in maiuscolo
    std::transform(comune.begin(), comune.end(), comune.begin(), ::toupper); 
    
    // Rimuove eventuali spazi in eccesso finali
    comune.erase(comune.find_last_not_of(" \n\r\t") + 1);

    // Cerca il comune nel dizionario
    auto it = mappa_comuni.find(comune);
    
    if (it != mappa_comuni.end()) {
        return it->second; 
    }
    
    // Se non lo trova, ritorna un errore
    return "????"; 
}

// ===========================================================
std::string calcola_cognome(std::string cognome, std::string lista_consonanti, std::string lista_vocali) {
    std::string cod_cognome = "";
    for (int i = 0; cod_cognome.length() < 3 && i < cognome.length(); i++) {
        char c = cognome[i];
        if (lista_consonanti.find(c) != std::string::npos) cod_cognome += toupper(c);
    }
    if (cod_cognome.length() < 3) {
        for (int i = 0; cod_cognome.length() < 3 && i < cognome.length(); i++) {
            char c = cognome[i];
            if (lista_vocali.find(c) != std::string::npos) cod_cognome += toupper(c);
            if (cod_cognome.length() == 3) break;
        } 
    } 
    if (cod_cognome.length() < 3) {
        while (cod_cognome.length() < 3) cod_cognome += 'X';
    }
    return cod_cognome;
} 

// ===========================================================
std::string calcola_nome(std::string nome, std::string lista_consonanti, std::string lista_vocali) {
    std::string cod_nome = "";
    for (int i = 0; cod_nome.length() < 4 && i < nome.length(); i++) {
        char c = nome[i];
        if (lista_consonanti.find(c) != std::string::npos) cod_nome += toupper(c);
        if (cod_nome.length() == 4) {
            cod_nome.erase(1, 1);
            break;
        }
    }
    if (cod_nome.length() < 3) {
        for (int i = 0; cod_nome.length() < 3 && i < nome.length(); i++) {
            char c = nome[i];
            if (lista_vocali.find(c) != std::string::npos) cod_nome += toupper(c);
            if (cod_nome.length() == 3) break;
        } 
    }
    if (cod_nome.length() < 3) {
        while (cod_nome.length() < 3) cod_nome += 'X';
    }
    return cod_nome;
} 

// ===========================================================
std::string calcola_cod_giorno(int giorno, char sesso) {
    if (sesso == 'F' || sesso == 'f') giorno += 40;
    if (giorno < 10) return "0" + std::to_string(giorno);
    return std::to_string(giorno);
}

// ===========================================================
char calcola_cod_mese(int mese) {
    switch (mese) {
        case 1: return 'A'; case 2: return 'B'; case 3: return 'C';
        case 4: return 'D'; case 5: return 'E'; case 6: return 'H';
        case 7: return 'L'; case 8: return 'M'; case 9: return 'P';
        case 10: return 'R'; case 11: return 'S'; case 12: return 'T';
        default: return '?';
    }
}

// ===========================================================
std::string calcola_cod_anno(int anno) {
    int cod_anno = anno % 100;
    if (cod_anno < 10) return "0" + std::to_string(cod_anno);
    else return std::to_string(cod_anno);
}

// ===========================================================
char calcola_cod_controllo(std::string codice_fiscale) {
    if (codice_fiscale.length() < 15) throw std::invalid_argument("Errore lunghezza");
    const int valori_dispari[26] = {1, 0, 5, 7, 9, 13, 15, 17, 19, 21, 2, 4, 18, 20, 11, 3, 6, 8, 12, 14, 16, 10, 22, 25, 24, 23};
    int somma = 0;
    for (int i = 0; i < 15; ++i) {
        char c = std::toupper(codice_fiscale[i]);
        int val_base = 0;
        if (c >= '0' && c <= '9') val_base = c - '0';
        else if (c >= 'A' && c <= 'Z') val_base = c - 'A';
        if (i % 2 == 0) somma += valori_dispari[val_base];
        else somma += val_base; 
    }
    return static_cast<char>('A' + (somma % 26));
}