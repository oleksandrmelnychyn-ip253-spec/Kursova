#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <iomanip>
#include <sstream>
using namespace std;

struct Date {
    int day, month, year;
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    string str() const {
        ostringstream oss;
        oss << setfill('0') << setw(2) << day << "."
            << setw(2) << month << "." << year;
        return oss.str();
    }

    bool inRange(const Date& from, const Date& to) const {
        auto toInt = [](const Date& d) {
            return d.year * 10000 + d.month * 100 + d.day;
            };
        return toInt(*this) >= toInt(from) && toInt(*this) <= toInt(to);
    }

    bool operator<=(const Date& o) const {
        return year < o.year || (year == o.year && month < o.month) ||
            (year == o.year && month == o.month && day <= o.day);
    }
};


class Counter {
protected:
    int    id;
    string ownerName;  
    string address;     
    double lastReading;
    double tariff;     

public:
    Counter(int id, const string& owner, const string& addr,
        double lastReading, double tariff)
        : id(id), ownerName(owner), address(addr),
        lastReading(lastReading), tariff(tariff) {
    }

    virtual ~Counter() = default;

    int    getId()         const { return id; }
    string getOwnerName()  const { return ownerName; }
    string getAddress()    const { return address; }
    double getLastReading()const { return lastReading; }
    double getTariff()     const { return tariff; }

    void setLastReading(double v) { lastReading = v; }
    void setTariff(double t) { tariff = t; }

    virtual string getType()        const = 0;
    virtual string getUnit()        const = 0;
    virtual double calculateCost(double consumed) const { return consumed * tariff; }
    virtual void   printInfo()      const {
        cout << left
            << setw(4) << id
            << setw(22) << ownerName
            << setw(28) << address
            << setw(14) << getType()
            << setw(10) << fixed << setprecision(2) << lastReading
            << " " << getUnit() << "\n";
    }
};


class ElectricCounter : public Counter {
public:
    ElectricCounter(int id, const string& owner, const string& addr,
        double last, double tariff)
        : Counter(id, owner, addr, last, tariff) {
    }

    string getType() const override { return "Електроенергія"; }
    string getUnit() const override { return "кВт·год"; }
};

class WaterCounter : public Counter {
public:
    WaterCounter(int id, const string& owner, const string& addr,
        double last, double tariff)
        : Counter(id, owner, addr, last, tariff) {
    }

    string getType() const override { return "Вода"; }
    string getUnit() const override { return "м³"; }
};


class GasCounter : public Counter {
public:
    GasCounter(int id, const string& owner, const string& addr,
        double last, double tariff)
        : Counter(id, owner, addr, last, tariff) {
    }

    string getType() const override { return "Газ"; }
    string getUnit() const override { return "м³"; }

    double calculateCost(double consumed) const override {
        return consumed * tariff + 15.00;
    }
};

class Reading {
    int    counterId;
    Date   date;
    double value;

public:
    Reading(int cid, const Date& d, double v)
        : counterId(cid), date(d), value(v) {
    }

    int    getCounterId() const { return counterId; }
    Date   getDate()      const { return date; }
    double getValue()     const { return value; }
};

class Receipt {
    int    counterId;
    string ownerName;
    string address;
    string type;
    Date   periodFrom;
    Date   periodTo;
    double consumed;
    double cost;

public:
    Receipt(int cid, const string& owner, const string& addr,
        const string& type, const Date& from, const Date& to,
        double consumed, double cost)
        : counterId(cid), ownerName(owner), address(addr), type(type),
        periodFrom(from), periodTo(to), consumed(consumed), cost(cost) {
    }

    void print() const {
        cout << "\n============================== КВИТАНЦІЯ ==============================\n";
        cout << "  Лічильник #" << counterId << " | " << type << "\n";
        cout << "  Власник : " << ownerName << "\n";
        cout << "  Адреса  : " << address << "\n";
        cout << "  Період  : " << periodFrom.str() << " – " << periodTo.str() << "\n";
        cout << fixed << setprecision(3);
        cout << "  Спожито : " << consumed << " одиниць\n";
        cout << fixed << setprecision(2);
        cout << "  Сума до сплати: " << cost << " грн\n";
        cout << "=======================================================================\n";
    }
};


class MeterSystem {
    vector<unique_ptr<Counter>> counters;
    vector<Reading>             readings;

    Counter* findCounter(int id) const {
        for (auto& c : counters)
            if (c->getId() == id) return c.get();
        return nullptr;
    }

    int nextId() const {
        int mx = 0;
        for (auto& c : counters) mx = max(mx, c->getId());
        return mx + 1;
    }

public:
    void init() {
        counters.push_back(make_unique<ElectricCounter>(
            1, "Мельничин О.М.", "вул. Галицька, 12, кв. 3", 15420.0, 4.32));
        counters.push_back(make_unique<WaterCounter>(
            2, "Коваленко В.П.", "вул. Незалежності, 5, кв. 18", 1234.5, 70.50));
        counters.push_back(make_unique<GasCounter>(
            3, "Петренко С.І.", "вул. Шевченка, 7, кв. 2", 3210.0, 8.55));
        counters.push_back(make_unique<ElectricCounter>(
            4, "Іванченко Л.Д.", "вул. Сагайдачного, 33, кв. 10", 8900.0, 4.32));
        counters.push_back(make_unique<WaterCounter>(
            5, "Бондаренко Н.О.", "вул. Франка, 21, кв. 7", 520.0, 70.50));

        readings.emplace_back(1, Date(1, 1, 2026), 15420.0);
        readings.emplace_back(1, Date(1, 2, 2026), 15673.0);
        readings.emplace_back(1, Date(1, 3, 2026), 15890.0);
        readings.emplace_back(2, Date(1, 1, 2026), 1234.5);
        readings.emplace_back(2, Date(1, 2, 2026), 1248.2);
        readings.emplace_back(2, Date(1, 3, 2026), 1261.0);
        readings.emplace_back(3, Date(1, 1, 2026), 3210.0);
        readings.emplace_back(3, Date(1, 2, 2026), 3268.5);
        readings.emplace_back(3, Date(1, 3, 2026), 3315.0);
        readings.emplace_back(4, Date(1, 1, 2026), 8900.0);
        readings.emplace_back(4, Date(1, 2, 2026), 9055.0);
        readings.emplace_back(5, Date(1, 1, 2026), 520.0);
        readings.emplace_back(5, Date(1, 2, 2026), 527.4);
    }

    void reportAllCounters() const {
        cout << "\n──────────────────────────── ПЕРЕЛІК ЛІЧИЛЬНИКІВ ────────────────────────────\n";
        cout << left << setw(4) << "ID"
            << setw(22) << "Власник"
            << setw(28) << "Адреса"
            << setw(14) << "Тип"
            << setw(12) << "Показник" << "\n";
        cout << string(80, '-') << "\n";
        for (auto& c : counters) c->printInfo();
    }

    void reportReadings(const Date& from, const Date& to) const {
        cout << "\n──────────── ПОКАЗНИКИ З " << from.str() << " ПО " << to.str() << " ────────────\n";
        cout << left << setw(6) << "Лічил."
            << setw(22) << "Власник"
            << setw(12) << "Дата"
            << setw(12) << "Показник" << "\n";
        cout << string(52, '-') << "\n";
        for (auto& r : readings) {
            if (!r.getDate().inRange(from, to)) continue;
            Counter* c = findCounter(r.getCounterId());
            if (!c) continue;
            printf("%-6d %-22s %-12s %.3f %s\n",
                r.getCounterId(),
                c->getOwnerName().c_str(),
                r.getDate().str().c_str(),
                r.getValue(),
                c->getUnit().c_str());
        }
    }

    void generateReceipt(int counterId, const Date& from, const Date& to) const {
        Counter* c = findCounter(counterId);
        if (!c) { cout << "Лічильник не знайдено.\n"; return; }

        double first = -1, last = -1;
        for (auto& r : readings) {
            if (r.getCounterId() != counterId) continue;
            if (r.getDate().inRange(from, to)) {
                if (first < 0) first = r.getValue();
                last = r.getValue();
            }
        }
        if (first < 0 || last < 0) {
            cout << "Недостатньо даних для розрахунку.\n"; return;
        }
        double consumed = last - first;
        double cost = c->calculateCost(consumed);
        Receipt rec(counterId, c->getOwnerName(), c->getAddress(),
            c->getType(), from, to, consumed, cost);
        rec.print();
    }

    void reportByType(const string& type, const Date& from, const Date& to) const {
        cout << "\n──── ЗВІТ ЗА ТИПОМ: " << type
            << " (" << from.str() << " – " << to.str() << ") ────\n";
        double totalCost = 0;
        for (auto& c : counters) {
            if (c->getType() != type) continue;
            double first = -1, last = -1;
            for (auto& r : readings) {
                if (r.getCounterId() != c->getId()) continue;
                if (r.getDate().inRange(from, to)) {
                    if (first < 0) first = r.getValue();
                    last = r.getValue();
                }
            }
            if (first < 0 || last < 0) continue;
            double consumed = last - first;
            double cost = c->calculateCost(consumed);
            totalCost += cost;
            printf("  #%-3d %-22s  спожито: %8.3f  сума: %.2f грн\n",
                c->getId(), c->getOwnerName().c_str(), consumed, cost);
        }
        printf("  Загальна сума: %.2f грн\n", totalCost);
    }

    void addCounter() {
        int type;
        cout << "Тип (1-Електро, 2-Вода, 3-Газ): "; cin >> type;
        cin.ignore();
        string owner, addr;
        double last, tariff;
        cout << "ПІБ власника: ";  getline(cin, owner);
        cout << "Адреса: ";        getline(cin, addr);
        cout << "Початковий показник: "; cin >> last;
        cout << "Тариф (грн/од.): ";     cin >> tariff;
        int id = nextId();
        if (type == 1) counters.push_back(make_unique<ElectricCounter>(id, owner, addr, last, tariff));
        else if (type == 2) counters.push_back(make_unique<WaterCounter>(id, owner, addr, last, tariff));
        else if (type == 3) counters.push_back(make_unique<GasCounter>(id, owner, addr, last, tariff));
        else { cout << "Невірний тип.\n"; return; }
        cout << "Лічильник #" << id << " успішно додано.\n";
    }

    void addReading() {
        int id, d, m, y; double val;
        cout << "ID лічильника: "; cin >> id;
        if (!findCounter(id)) { cout << "Лічильник не знайдено.\n"; return; }
        cout << "Дата (день місяць рік): "; cin >> d >> m >> y;
        cout << "Показник: "; cin >> val;
        readings.emplace_back(id, Date(d, m, y), val);
        cout << "Показник внесено.\n";
    }

    void removeCounter() {
        int id; cout << "ID для видалення: "; cin >> id;
        auto it = remove_if(counters.begin(), counters.end(),
            [id](const unique_ptr<Counter>& c) { return c->getId() == id; });
        if (it == counters.end()) { cout << "Лічильник не знайдено.\n"; return; }
        counters.erase(it, counters.end());
        cout << "Лічильник видалено.\n";
    }
};

class Menu {
protected:
    MeterSystem& sys;
    Date jan1{ 1,1,2026 }, mar31{ 31,3,2026 };
    Date feb1{ 1,2,2026 }, feb28{ 28,2,2026 };
public:
    explicit Menu(MeterSystem& s) : sys(s) {}
    virtual ~Menu() = default;

    virtual void showMenu()           const = 0;
    virtual bool handleChoice(int ch) = 0;

    void run() {
        int choice = -1;
        while (choice != 0) {
            showMenu();
            cin >> choice;
            if (!handleChoice(choice))
                cout << "Невірний вибір.\n";
        }
    }
};

class UserMenu : public Menu {
public:
    explicit UserMenu(MeterSystem& s) : Menu(s) {}

    void showMenu() const override {
        cout << "\n========== МЕНЮ (Користувач) ==========\n"
            << " 1. Переглянути всі лічильники\n"
            << " 2. Показники за I квартал 2026\n"
            << " 3. Отримати квитанцію (ввести ID)\n"
            << " 0. Вийти з облікового запису\n"
            << "========================================\n"
            << "Вибір: ";
    }

    bool handleChoice(int ch) override {
        switch (ch) {
        case 1: sys.reportAllCounters();                          return true;
        case 2: sys.reportReadings(jan1, mar31);                  return true;
        case 3: {
            int id; cout << "ID лічильника: "; cin >> id;
            sys.generateReceipt(id, jan1, mar31);                 return true;
        }
        case 0: cout << "Вихід з облікового запису.\n";          return true;
        default:
            cout << "Помилка: Доступ заблоковано. "
                "Ця функція доступна лише Адміністратору!\n";
            return true;
        }
    }
};

class AdminMenu : public Menu {
public:
    explicit AdminMenu(MeterSystem& s) : Menu(s) {}

    void showMenu() const override {
        cout << "\n=========== МЕНЮ (Адміністратор) ===========\n"
            << "  1.  Переглянути всі лічильники\n"
            << "  2.  Показники за I квартал 2026\n"
            << "  3.  Квитанція для лічильника\n"
            << "  4.  Звіт: Електроенергія (І кв.)\n"
            << "  5.  Звіт: Вода (І кв.)\n"
            << "  6.  Звіт: Газ (лютий)\n"
            << "  7.  Внести показник\n"
            << "  8.  Додати лічильник\n"
            << "  9.  Видалити лічильник\n"
            << "  0.  Вийти з облікового запису\n"
            << "=============================================\n"
            << "Вибір: ";
    }

    bool handleChoice(int ch) override {
        switch (ch) {
        case 1: sys.reportAllCounters();                           return true;
        case 2: sys.reportReadings(jan1, mar31);                   return true;
        case 3: {
            int id; cout << "ID лічильника: "; cin >> id;
            sys.generateReceipt(id, jan1, mar31);                  return true;
        }
        case 4: sys.reportByType("Електроенергія", jan1, mar31);   return true;
        case 5: sys.reportByType("Вода", jan1, mar31);             return true;
        case 6: sys.reportByType("Газ", feb1, feb28);              return true;
        case 7: sys.addReading();                                  return true;
        case 8: sys.addCounter();                                  return true;
        case 9: sys.removeCounter();                               return true;
        case 0: cout << "Вихід з облікового запису.\n";           return true;
        default: return false;
        }
    }
};

int main() {
    MeterSystem sys;
    sys.init();

    const string ADMIN_PASSWORD = "admin2026";
    int roleChoice = -1;

    while (roleChoice != 0) {
        cout << "\n======= ОБЛІК ПОКАЗНИКІВ ЛІЧИЛЬНИКІВ =======\n"
            << " 1. Увійти як Користувач\n"
            << " 2. Увійти як Адміністратор\n"
            << " 0. Завершити роботу\n"
            << "=============================================\n"
            << "Вибір: ";
        cin >> roleChoice;

        if (roleChoice == 0) { cout << "До побачення!\n"; break; }

        if (roleChoice == 2) {
            string pwd;
            cout << "Введіть пароль: "; cin >> pwd;
            if (pwd != ADMIN_PASSWORD) { cout << "Невірний пароль!\n"; continue; }
        }
        else if (roleChoice != 1) {
            cout << "Невірний вибір.\n"; continue;
        }

        unique_ptr<Menu> menu;
        if (roleChoice == 2) {
            cout << "Вхід успішний! Режим: Адміністратор\n";
            menu = make_unique<AdminMenu>(sys);
        }
        else {
            cout << "Вхід успішний! Режим: Користувач\n";
            menu = make_unique<UserMenu>(sys);
        }
        menu->run();
    }
    return 0;
}