#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

enum class Methods { linear, quad };

// Базовый хеш
size_t hash_func(int k, int t) {
    return static_cast<size_t>(((k + 13) / 31) % t);
}

// Позиция для i-й попытки по методу method
size_t prob(size_t base, int i, int t, Methods method) {
    if (method == Methods::quad) {
        // h(k,i) = (h(k) + i^2) % t
        return (base +  static_cast<size_t>(i) * static_cast<size_t>(i)) % t;
    } else {
        // h(k,i) = (h(k) + i) % t
        return (base + static_cast<size_t>(i)) % t;
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    const int n = 51;                 // сколько ключей вставляем
    const int max_retry = 30;         // лимит квадратичных попыток
    int t = static_cast<int>(n * 1.5);// размер таблицы

    int mas[t];
    for (size_t i = 0; i<t; ++i)
        mas[i]=0;
    
    vector<int> randomized;
    for (int i = 0; i < n; ++i) {
            int key;
            do {
                key = std::rand() % (999 - 100 + 1) + 100;
            } while (find(randomized.begin(), randomized.end(), key) != randomized.end());
            randomized.push_back(key);
        }

    int inserted = 0;
    int steps = 0;

    for (int ins = 0; ins < n; ++ins) {
        int key = randomized[ins];
        cout << key << '\t';

        size_t base = hash_func(key, t);

        
        if (mas[base] == 0) { // свободно — кладём сразу
            steps++;
            mas[base] = key;
            ++inserted;
            continue;
        }

        bool placed = false;

        // 1) квадратичное пробирование
        for (int i = 1; i <= max_retry; ++i) {
            size_t pos = prob(base, i, t, Methods::quad);
            steps++;
            if (mas[pos] == 0) {
                mas[pos] = key;
                placed = true;
                ++inserted;
                break;
            }
        }

        // 2) линейное пробирование по всей таблице
        if (!placed) {
            for (int i = 30; i <= t; ++i) {
                size_t pos = prob(base, i, t, Methods::linear);
                steps++;
                if (mas[pos] == 0) {
                    mas[pos] = key;
                    placed = true;
                    ++inserted;
                    break;
                }
            }
        }

        if (!placed) {
            std::cout << "Таблица переполнена: не удалось вставить ключ " << key << "\n";
            break;
        }
    }

      // a) коэффициент заполнения
      double alpha =  double(inserted) / double(t);

      // b) среднее число шагов на успешную вставку
      double avg_steps = double(steps) / double(inserted);

//      cout << fixed << setprecision(4);
    cout << '\n';
    cout << '\n';

//      for (int i = 0; i < t; ++i) {
//          cout << i << ":\t" << mas[i] << "\n";
//      }
    
    
    // выводим блоками по 10
//        for (size_t i = 0; i < t; i += 20) {
//            // индексы
//            for (size_t j = i; j < i + 20 && j < t; j++) {
//                cout << "\t:" << j;
//            }
//            cout << "\n";
//            // значения
//            for (size_t j = i; j < i + 20 && j < t; j++) {
//                cout << '\t' << mas[j];
//            }
//            cout << "\n\n";
//        }
    
    for (size_t i =0; i<t; ++i)
        cout << i<<": "<< mas[i] << '\t';
    
    
//    cout << '\n';
//    cout << '\n';
//    cout << '\n';
//      for (int i = 0; i < t; ++i) {
//          cout << i << ":\t" << mas[i] << "\n";
//      }
    cout << '\n';
    cout << "Размер таблицы t = " << t << "\n";
    cout << "Успешно вставлено: " << inserted << " из " << n << "\n";
    cout << "Коэффициент заполнения α = " << alpha << "\n";
    cout << "Среднее число шагов на вставку = " << avg_steps << "\n\n";

      return 0;
}
