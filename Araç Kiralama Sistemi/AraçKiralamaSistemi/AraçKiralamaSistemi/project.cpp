#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <set>
#include <chrono>
#include <ctime>
#include <iomanip>
using namespace std;

// ==== Date Yapýsý ====
struct Date {
    int year, month, day;

    Date(int y = 0, int m = 0, int d = 0) : year(y), month(m), day(d) {}

    bool isValid() const {
        if (year < 1900 || year > 2100 || month < 1 || month > 12) return false;
        int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        int dim = daysInMonth[month - 1];
        if (month == 2 && isLeapYear(year)) dim = 29;
        return day >= 1 && day <= dim;
    }

    static bool isLeapYear(int year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int compare(const Date& other) const {
        if (year != other.year) return year - other.year;
        if (month != other.month) return month - other.month;
        return day - other.day;
    }

    void print() const {
        cout << setw(2) << setfill('0') << day << "/"
            << setw(2) << setfill('0') << month << "/"
            << year;
    }
};

// ==== DateRange Sýnýfý ====
class DateRange {
public:
    Date start, end;

    DateRange(Date s = {}, Date e = {}) : start(s), end(e) {}

    bool overlapsWith(const DateRange& other) const {
        return !(start.compare(other.end) > 0 || end.compare(other.start) < 0);
    }

    void display() const {
        cout << "- ";
        start.print();
        cout << " ile ";
        end.print();
        cout << endl;
    }
};

// ==== Yardýmcý Fonksiyonlar ====
void getCurrentDate(int& year, int& month, int& day) {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm local_tm;
    localtime_s(&local_tm, &now_time);
    year = local_tm.tm_year + 1900;
    month = local_tm.tm_mon + 1;
    day = local_tm.tm_mday;
}

int getValidatedInput(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min && value <= max) break;
        cout << "Gecersiz giris, tekrar deneyin!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

Date getValidatedDate(const string& label) {
    while (true) {
        int y = getValidatedInput(label + " Yil: ", 1900, 2100);
        int m = getValidatedInput(label + " Ay: ", 1, 12);
        int d = getValidatedInput(label + " Gun: ", 1, 31);
        Date date(y, m, d);
        if (date.isValid()) return date;
        cout << "Gecersiz tarih!\n";
    }
}

// ==== Car Sýnýfý ====
class Car {
public:
    string brand, model;
    int year, price;
    char moneyType;
    vector<DateRange> rentedPeriods;

    Car(string b, string m, int y, int p, char mt)
        : brand(b), model(m), year(y), price(p), moneyType(mt) {
    }

    void display(int index = -1) const {
        if (index >= 0) cout << index + 1 << ". ";
        cout << "Marka: " << brand
            << ", Model: " << model
            << ", Yil: " << year
            << ", Fiyat: " << price << moneyType
            << ", Durum: " << (rentedPeriods.empty() ? "Musait" : "Kiralanmis") << endl;
    }

    bool isAvailable(const DateRange& requested) const {
        for (const auto& r : rentedPeriods) {
            if (r.overlapsWith(requested)) return false;
        }
        return true;
    }

    void displayRentalPeriods() const {
        if (rentedPeriods.empty()) {
            cout << "Bu arac hic kiralanmamis.\n";
            return;
        }
        cout << "Kiralanma Donemleri:\n";
        for (const auto& r : rentedPeriods) {
            r.display();
        }
    }
};

// ==== Global Arac Listesi ====
vector<Car> cars = {
    {"Honda", "Civic", 2016, 2500, '$'}, {"Honda", "Civic", 2013, 1200, '$'},
    {"Honda", "Civic", 2017, 2900, '$'}, {"Honda", "Civic", 2011, 1000, '$'},
    {"Honda", "Civic", 2019, 4000, '$'}, {"Renault", "Megane", 2015, 3200, '$'},
    {"Renault", "Megane", 2010, 800, '$'}, {"Renault", "Megane", 2013, 1300, '$'},
    {"Opel", "Astra", 2012, 1200, '$'}, {"Opel", "Astra", 2010, 1000, '$'},
    {"Opel", "Astra", 2015, 1500, '$'}, {"Fiat", "Egea", 2021, 2100, '$'},
    {"Peugeot", "3008", 2015, 2000, '$'}, {"Citroen", "C4", 2014, 1500, '$'},
    {"Toyota", "Corolla", 2018, 2700, '$'}, {"BMW", "320i", 2019, 5000, '$'}
};

// ==== Fonksiyonlar ====
void displayAllCars() {
    for (size_t i = 0; i < cars.size(); ++i) cars[i].display(i);
}

void rentCar() {
    displayAllCars();
    int choice = getValidatedInput("\nKiralayacaginiz arac numarasi: ", 1, cars.size());
    Car& selected = cars[choice - 1];

    Date start = getValidatedDate("Baslangic");
    Date end = getValidatedDate("Bitis");

    int y, m, d;
    getCurrentDate(y, m, d);
    Date now(y, m, d);

    if (start.compare(now) < 0) {
        cout << "Gecmise kiralama yapilamaz!\n";
        return;
    }
    if (end.compare(start) < 0) {
        cout << "Bitis tarihi baslangictan once olamaz!\n";
        return;
    }

    DateRange newRental(start, end);
    if (!selected.isAvailable(newRental)) {
        cout << "Arac bu tarihlerde musait degil!\n";
        return;
    }

    selected.rentedPeriods.push_back(newRental);
    cout << "\nKiralama basarili!\n";
}

void displayByYear() {
    int y = getValidatedInput("Arac yili giriniz: ", 1900, 2100);
    for (const auto& car : cars)
        if (car.year == y) car.display();
}

void displayByPrice() {
    set<int> prices;
    for (const auto& car : cars) prices.insert(car.price);
    vector<int> list(prices.begin(), prices.end());
    for (size_t i = 0; i < list.size(); ++i)
        cout << i + 1 << ". " << list[i] << "$\n";

    int ch = getValidatedInput("Seciminiz: ", 1, list.size());
    for (const auto& car : cars)
        if (car.price == list[ch - 1]) car.display();
}

void addCar() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string brand, model;
    int year, price;
    char money;

    cout << "Marka: "; getline(cin, brand);
    cout << "Model: "; getline(cin, model);
    year = getValidatedInput("Yil: ", 1900, 2100);
    price = getValidatedInput("Fiyat: ", 1, 1000000);
    cout << "Para birimi (orn. $): "; cin >> money;

    cars.emplace_back(brand, model, year, price, money);
    cout << "Arac eklendi!\n";
}

void deleteCar() {
    displayAllCars();
    int ch = getValidatedInput("Silinecek arac numarasi: ", 1, cars.size());
    cout << cars[ch - 1].brand << " " << cars[ch - 1].model << " silindi.\n";
    cars.erase(cars.begin() + (ch - 1));
}

void showRentalHistory() {
    displayAllCars();
    int ch = getValidatedInput("Kiralama donemlerini gormek istediginiz arac numarasi: ", 1, cars.size());
    cars[ch - 1].displayRentalPeriods();
}

// ==== Menü ====
void menu() {
    int input;
    do {
        cout << "\n==============================\n";
        cout << "     ARAC KIRALAMA SISTEMI\n";
        cout << "==============================\n";
        cout << "1. Tum Araclari Goster\n";
        cout << "2. Yila Gore Araclari Goster\n";
        cout << "3. Arac Kirala\n";
        cout << "4. Fiyata Gore Araclari Goster\n";
        cout << "5. Yeni Arac Ekle\n";
        cout << "6. Arac Sil\n";
        cout << "7. Kiralama Gecmisi Goster\n";
        cout << "8. Cikis\n";
        cout << "Seciminiz: ";
        cin >> input;

        switch (input) {
        case 1: displayAllCars(); break;
        case 2: displayByYear(); break;
        case 3: rentCar(); break;
        case 4: displayByPrice(); break;
        case 5: addCar(); break;
        case 6: deleteCar(); break;
        case 7: showRentalHistory(); break;
        case 8: cout << "Cikis yapiliyor...\n"; break;
        default: cout << "Gecersiz secim!\n";
        }
    } while (input != 8);
}

int main() {
    menu();
    return 0;
}