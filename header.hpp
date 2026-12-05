#ifndef CODICE_FISCALE_H  
#define CODICE_FISCALE_H
#include <string>
#include <map>



std::map<std::string, std::string> carica_comuni(const std::string& nome_file);
std::string calcola_cognome(std::string cognome, std::string lista_consonanti, std::string lista_vocali);
std::string calcola_nome(std::string nome, std::string lista_consonanti, std::string lista_vocali);
std::string calcola_cod_giorno(int giorno, char sesso);
char calcola_cod_mese(int mese);
std::string calcola_cod_anno(int anno);
std::string calcola_cod_comune(std::string comune, const std::map<std::string, std::string>& mappa_comuni);
char calcola_cod_controllo(std::string codice_fiscale);

#endif