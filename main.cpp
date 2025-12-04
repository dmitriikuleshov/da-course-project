#include <bits/stdc++.h>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const int EOF_CODE = 26;

    std::string mode;
    if (!(std::cin >> mode))
        return 0;

    if (mode == "compress") {
        std::string s;
        std::cin >> s; // строка только из строчных латинских букв

        // начальный словарь: 'a'..'z' -> 0..25; 26 зарезервирован под EOF
        std::unordered_map<std::string, int> dict;
        dict.reserve(4096);
        for (int i = 0; i < 26; ++i) {
            dict[std::string(1, char('a' + i))] = i;
        }
        int next_code = 27; // первый свободный код

        std::vector<int> out;
        if (!s.empty()) {
            std::string w(1, s[0]);
            for (size_t i = 1; i < s.size(); ++i) {
                char c = s[i];
                std::string wc = w + c;
                if (dict.count(wc)) {
                    w = wc;
                } else {
                    out.push_back(dict[w]);
                    dict[wc] = next_code++;
                    w = std::string(1, c);
                }
            }
            out.push_back(dict[w]);
        }
        out.push_back(EOF_CODE); // всегда завершаем EOF

        for (size_t i = 0; i < out.size(); ++i) {
            if (i)
                std::cout << ' ';
            std::cout << out[i];
        }
        std::cout << '\n';
    } else { // "decompress"
        std::vector<int> codes;
        int x;
        while (std::cin >> x)
            codes.push_back(x);
        if (codes.empty()) {
            std::cout << '\n';
            return 0;
        }

        // словарь декодера: 0..25 -> "a".."z"; 26 = EOF (пусто)
        std::vector<std::string> dict(27);
        for (int i = 0; i < 26; ++i)
            dict[i] = std::string(1, char('a' + i));
        int next_code = 27;

        std::string result;
        size_t p = 0;
        // первый код
        if (codes[p] == EOF_CODE) {
            std::cout << '\n';
            return 0;
        }
        int prev = codes[p++];
        if (prev < 0 || prev >= 26) {
            std::cout << '\n';
            return 0;
        }
        std::string w = dict[prev];
        result += w;

        while (p < codes.size()) {
            int k = codes[p++];
            if (k == EOF_CODE)
                break;

            std::string entry;
            if (k < (int)dict.size() && !dict[k].empty()) {
                entry = dict[k];
            } else if (k == next_code) {
                // особый случай KwKwK
                entry = w + w[0];
            } else {
                // некорректная последовательность; завершим максимально
                // корректно
                break;
            }

            result += entry;
            // добавить новую фразу в словарь
            dict.push_back(w + entry[0]); // индекс == next_code
            ++next_code;

            w = entry;
        }

        std::cout << result << '\n';
    }
    return 0;
}
