//
// Erstelle ein eigenständiges Python 3 Kommandozeilenskript, zur Ermittlung des Medians einer Datenreihe aus gegeben Werten in einer Text-Datei.
// - Einlesen und ggf. parsen der Werte aus einer Textdatei:
// o Einlesen von data_01.txt
// o Annahme: jeder Wert steht in einer neuen Zeile im Format: Wertname: Wert , wobei Wert ein Integer Zahlenwert ist
// - Das Skript soll den Median über alle eingelesenen Werte bilden und das Ergebnis im Terminal ausgeben
// - Eine aufsteigend sortierte Liste aller gelesenen/verarbeiteten Werte (ohne Name) soll als JSON Datei (values.json) im aktuellen Arbeitsverzeichnis gespeichert werden
// - Eine bereits vorhandene Datei gleichen Namens darf nicht überschrieben werden (Fehlermeldung genügt)


#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

TEST(CodingChallenge, TEST_FILE_IO) {
    const std::string file_path = "../data/data_01.txt";
    std::string line;
    std::ifstream my_file(file_path);
    std::getline(my_file, line);
    EXPECT_EQ(line, "Value001: -181");
}

TEST(CodingChallenge, TEST_FILE_LENGTH) {
    const std::string file_path = "../data/data_01.txt";
    const std::uintmax_t size = std::filesystem::file_size(file_path);
    EXPECT_EQ(size, 2248);
}

TEST(CodingChallenge, TEST_FILE_TO_VECTOR) {
    const std::string file_path = "../data/data_01.txt";
    const std::uintmax_t size = std::filesystem::file_size(file_path);
    std::vector<std::string> file_content;
    file_content.reserve(size);
    std::string line;
    std::ifstream my_file(file_path);
    while (std::getline(my_file, line))
    {
        file_content.push_back(line);
    }
    EXPECT_EQ(file_content.at(0), "Value001: -181");
}

TEST(CodingChallenge, TEST_FILE_TO_VECTOR_CONVERT) {
    const std::string file_path = "../data/data_01.txt";
    const std::uintmax_t size = std::filesystem::file_size(file_path);
    std::vector<int> values;
    values.reserve(size);

    std::string line;
    std::ifstream my_file(file_path);
    while (std::getline(my_file, line))
    {
        std::string value = line.substr(9);
        values.push_back(strtol(value.c_str(), nullptr, 10));
    }
    EXPECT_EQ(values.at(0), -181);
}
