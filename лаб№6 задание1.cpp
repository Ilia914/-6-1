#include <iostream>
#include <cmath>

class Date {
private:
    int day, month, year;

    bool isLeapYear(int y) const {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    int daysInMonth(int m, int y) const {
        if (m == 2) {
            return isLeapYear(y) ? 29 : 28;
        }
        if (m == 4 || m == 6 || m == 9 || m == 11) {
            return 30;
        }
        return 31;
    }

    long toDays() const {
        long totalDays = day;

        for (int m = 1; m < month; ++m) {
            totalDays += daysInMonth(m, year);
        }

        totalDays += year * 365;

        totalDays += year / 4 - year / 100 + year / 400;

        return totalDays;
    }

    void fromDays(long totalDays) {
        year = totalDays / 365;

        while (totalDays <= (year * 365 + year / 4 - year / 100 + year / 400)) {
            year--;
        }

        long daysInYear = totalDays - (year * 365 + year / 4 - year / 100 + year / 400);
        year++;

        month = 1;
        while (daysInYear > daysInMonth(month, year)) {
            daysInYear -= daysInMonth(month, year);
            month++;
        }

        day = daysInYear;
    }

public:
 
    Date(int d = 1, int m = 1, int y = 2000) : day(d), month(m), year(y) {
        normalize();
    }

    void normalize() {
        while (day > daysInMonth(month, year)) {
            day -= daysInMonth(month, year);
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }

        while (day < 1) {
            month--;
            if (month < 1) {
                month = 12;
                year--;
            }
            day += daysInMonth(month, year);
        }
    }

    int operator-(const Date& other) const {
        return std::abs(toDays() - other.toDays());
    }

    Date operator+(int days) const {
        Date result = *this;
        result.day += days;
        result.normalize();
        return result;
    }

    Date& operator+=(int days) {
        day += days;
        normalize();
        return *this;
    }

    void display() const {
        std::cout << day << "." << month << "." << year;
    }

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
};

int main() {
    Date date1(15, 11, 2025);
    Date date2(1, 1, 2025);

    std::cout << "Дата 1: ";
    date1.display();
    std::cout << std::endl;

    std::cout << "Дата 2: ";
    date2.display();
    std::cout << std::endl;

    int difference = date1 - date2;
    std::cout << "Разность между датами: " << difference << " дней" << std::endl;

    Date date3 = date1 + 30;
    std::cout << "Дата 1 + 30 дней: ";
    date3.display();
    std::cout << std::endl;

    date1 += 45;
    std::cout << "Дата 1 += 45 дней: ";
    date1.display();
    std::cout << std::endl;

    return 0;
}