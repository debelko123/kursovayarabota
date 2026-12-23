#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
using namespace std;

void error(const char* msg) {
    cout << "Ошибка: " << msg << "\n";
    exit(1);
}

double chislo(double minVal, double maxVal) {
    double v;
    if (!(cin >> v) || !isfinite(v)) error("Введите число");
    if (v < minVal || v > maxVal) error("Число вне допустимого диапазона");
    return v;
}

// Подбор оптимальной доли хеджирования от 0 до 100% (шаг 1%)
int bestShare(double loss, double saving) {
    if (loss <= 0) return 0;
    const double rho = 0.95;
    double best = 0;
    int share = 0;
    for (int i = 1; i <= 100; i++) {
        double h = i / 100.0;
        double risk = loss * sqrt(1 + h * h - 2 * rho * h);
        double score = (loss - risk + h * saving) / risk;
        if (score > best) {
            best = score;
            share = i;
        }
    }
    return share;
}

int main() {
    system("chcp 65001 > nul");

    cout << "Сумма в валюте (0.01..1e12): ";
    double amount = chislo(0.01, 1e12);
    cout << "Текущий курс спот, руб. (0.0001..1e6): ";
    double spot = chislo(0.0001, 1e6);
    cout << "Форвардный курс, руб. (0.0001..1e6): ";
    double forward = chislo(0.0001, 1e6);
    cout << "Годовая волатильность (0..5): ";
    double volatility = chislo(0, 5);
    cout << "Плата за договор, руб. (0..1e12): ";
    double cost = chislo(0, 1e12);

    // Расчёт для экспортёра (продажа валюты)
    double cash = amount * spot;
    double loss = cash * volatility * 1.645;
    double spread = amount * (forward - spot);
    double saving = spread - cost;
    int share = bestShare(loss, saving);
    int shareLow = bestShare(loss * 0.9, saving);
    int shareHigh = bestShare(loss * 1.1, saving);

    // Расчёт для покупателя валюты
    double buyForward = amount * forward + cost;
    double buySaving = -(spread + cost);
    if (buySaving == 0) buySaving = 0;
    double buyPercent = 100 * buySaving / cash;

    cout << fixed << setprecision(2);
    if (loss > 0) {
        double eff = (1 - cost / loss) * 100;
        cout << "\nЭффективность хеджирования: " << eff << "%\n";
    } else {
        cout << "\nЭффективность хеджирования: не определена\n";
    }
    cout << "Экономия экспортёра: " << saving << " руб.\n";
    cout << "Оптимальный объём хеджирования: " << share << "%\n";
    cout << "Стоимость хеджирования: " << cost << " руб.\n";
    cout << "Чувствительность доли (L -10% / L +10%): " << shareLow << "% / " << shareHigh << "%\n";

    cout << "\nПоказатели для покупателя валюты:\n";
    cout << "Стоимость по текущему курсу: " << cash << " руб.\n";
    cout << "Покупка по форварду с платой: " << buyForward << " руб.\n";
    cout << "Экономия покупателя: " << buySaving << " руб. (" << buyPercent << "%)\n";
    return 0;
}
