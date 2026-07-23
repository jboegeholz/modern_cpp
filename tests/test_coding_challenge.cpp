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
#include <json.hpp>

TEST(CodingChallenge, TEST_FILE_IO)
{
    const std::string file_path = "../data/data_01.txt";
    std::string line;
    std::ifstream my_file(file_path);
    std::getline(my_file, line);
    EXPECT_EQ(line, "Value001: -181");
}

TEST(CodingChallenge, TEST_FILE_LENGTH)
{
    const std::string file_path = "../data/data_01.txt";
    const std::uintmax_t size = std::filesystem::file_size(file_path);
    EXPECT_EQ(size, 2248);
}

TEST(CodingChallenge, TEST_FILE_TO_VECTOR)
{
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

TEST(CodingChallenge, TEST_FILE_TO_VECTOR_CONVERT)
{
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

TEST(CodingChallenge, TEST_SORT)
{
    std::vector<int> my_vec{3, 2, 1};
    std::sort(my_vec.begin(), my_vec.end());
    EXPECT_EQ(my_vec.at(0), 1);
    EXPECT_EQ(my_vec.at(1), 2);
    EXPECT_EQ(my_vec.at(2), 3);
}

double median(std::vector<int> values)
{
    if (values.empty())
        throw std::invalid_argument("empty vector");

    if (const auto n = values.size(); n % 2 == 0)
        return (values[n/2 - 1] + values[n/2]) / 2.0;
    else
        return values[n/2];
}

TEST(CodingChallenge, TEST_MEDIAN_ODD)
{
    std::vector<int> my_vec{1, 2, 3};
    const double my_median = median(my_vec);
    EXPECT_EQ(my_median, 2);
}

TEST(CodingChallenge, TEST_MEDIAN_EVEN)
{
    const std::vector<int> my_vec{1, 2, 3, 4};
    const double my_median = median(my_vec);
    EXPECT_EQ(my_median, 2.5);
}
TEST(CodingChallenge, TEST_COMPLETE_SOLUTION)
{
    const std::string file_path = "../data/data_01.txt";
    std::vector<int> values;
    values.reserve(150);

    std::string line;
    std::ifstream my_file(file_path);
    while (std::getline(my_file, line))
    {
        std::string value = line.substr(9);
        values.push_back(strtol(value.c_str(), nullptr, 10));
    }
    std::sort(values.begin(), values.end());
    const double my_median = median(values);
    EXPECT_EQ(my_median, 24);
}

TEST(CodingChallenge, TEST_JSON)
{
    nlohmann::json j;

    j["name"] = "Max";
    j["age"] = 42;
    j["height"] = 1.82;
    j["active"] = true;

    std::ofstream file("person.json");
    file << j.dump(4);

}

TEST(JsonTest, WriteAndReadFile)
{
    const std::string filename = "test.json";

    nlohmann::json out;
    out["median"] = 12.5;
    out["count"] = 150;

    {
        std::ofstream file(filename);
        file << out.dump(4);
    }

    nlohmann::json in;
    {
        std::ifstream file(filename);
        file >> in;
    }

    EXPECT_DOUBLE_EQ(in["median"], 12.5);
    EXPECT_EQ(in["count"], 150);

    std::filesystem::remove(filename);
}