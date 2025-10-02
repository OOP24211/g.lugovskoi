#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>

class word_parser {
private:
    bool is_delimiter(unsigned char current_char) {
        return (current_char <= ' ' || std::ispunct(current_char));
    }

    std::string convert_to_lowercase(const std::string& str) {
        std::string result;
        for (size_t i = 0; i < str.size(); i++) {
            unsigned char current_char = static_cast<unsigned char>(str[i]);

            if (current_char == 208 && i + 1 < str.size()) {
                unsigned char current_char_second = static_cast<unsigned char>(str[i + 1]);

                if (current_char_second >= 144 && current_char_second <= 159) {
                    result += static_cast<char>(208);
                    result += static_cast<char>(current_char_second + 32);
                    i++;
                }
                else if (current_char_second >= 160 && current_char_second <= 175) {
                    result += static_cast<char>(209);
                    result += static_cast<char>(current_char_second - 32);
                    i++;
                }
                else if (current_char_second == 129) {
                    result += static_cast<char>(209);
                    result += static_cast<char>(145);
                    i++;
                }
                else {
                    result += static_cast<char>(current_char);
                }
            }
            else if (current_char >= 'A' && current_char <= 'Z') {
                result += static_cast<char>(current_char + 32);
            }
            else {
                result += static_cast<char>(current_char);
            }
        }
        return result;
    }

public:
    void count_words_in_line(const std::string& line, std::map<std::string, int>& word_count, int& total_words) {
        std::string current_word;

        for (size_t i = 0; i < line.size(); i++) {
            unsigned char current_char = static_cast<unsigned char>(line[i]);

            if (is_delimiter(current_char)) {
                if (!current_word.empty()) {
                    std::string lower_word = convert_to_lowercase(current_word);
                    word_count[lower_word]++;
                    total_words++;
                    current_word.clear();
                }
            } else {
                current_word += line[i];
            }
        }

        if (!current_word.empty()) {
            std::string lower_word = convert_to_lowercase(current_word);
            word_count[lower_word]++;
            total_words++;
        }
    }
};

class file_reader {
public:
    bool read_lines(const std::string& input_file, std::vector<std::string>& lines) {
        std::ifstream input(input_file, std::ios::binary);
        if (!input.is_open()) {
            std::cerr << "Error opening input file" << std::endl;
            return false;
        }

        std::string line;
        while (std::getline(input, line)) {
            lines.push_back(line);
        }
        return true;
    }
};

class result_writer {
public:
    void write_results(const std::map<std::string, int>& word_count, int total_words, const std::string& output_file) {
        std::ofstream output(output_file, std::ios::binary);
        if (!output.is_open()) {
            std::cerr << "Error opening output file" << std::endl;
            return;
        }

        std::vector<std::pair<std::string, int>> sorted_words(word_count.begin(), word_count.end());

        std::sort(sorted_words.begin(), sorted_words.end(),
                  [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                      return a.second > b.second;
                  });

        output << "Word, Frequency, Frequency (%)\n";

        for (size_t i = 0; i < sorted_words.size(); i++) {
            double percentage = (static_cast<double>(sorted_words[i].second) * 100.0) / total_words;
            output << sorted_words[i].first << "," << sorted_words[i].second << "," << percentage << "\n";
        }
    }
};

class word_stat {
private:
    std::map<std::string, int> word_count;
    int total_words = 0;
    word_parser parser;

public:
    void process_lines(const std::vector<std::string>& lines) {
        for (size_t i = 0; i < lines.size(); i++) {
            parser.count_words_in_line(lines[i], word_count, total_words);
        }
    }

    const std::map<std::string, int>& get_word_count() const {
        return word_count;
    }

    int get_total_words() const {
        return total_words;
    }
};

class text_reader {
private:
    file_reader reader;
    word_stat statistics;
    result_writer writer;

public:
    void process_file(const std::string& input_file, const std::string& output_file) {
        std::vector<std::string> lines;
        if (!reader.read_lines(input_file, lines)) {
            return;
        }

        statistics.process_lines(lines);

        if (statistics.get_total_words() == 0) {
            std::ofstream output(output_file, std::ios::binary);
            output << "Word,Frequency,Frequency (%)\n";
            return;
        }

        writer.write_results(statistics.get_word_count(), statistics.get_total_words(), output_file);
    }
};

int main() {
    std::string input_file = "input.txt";
    std::string output_file = "output.csv";

    text_reader process;
    process.process_file(input_file, output_file);

    return 0;
}

