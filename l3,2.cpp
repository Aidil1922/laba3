#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <locale.h>

using namespace std;

class IVehicle {
public:
    virtual ~IVehicle() = default;

    virtual void addTrip(double distanceKm) = 0;
    virtual void print() const = 0;
    virtual double getMileage() const = 0;
    virtual int getYear() const = 0;
    virtual const std::string& getBrand() const = 0;

    // логирование в файл
    virtual bool serialize(const std::string& filename) const = 0;
};

class Vehicle : public IVehicle
{
protected:
    std::string brand;
    std::string model;
    std::string plate;
    double      price;
    int         year;
    double      mileage;

public:
    Vehicle()
        : brand(""), model(""), plate(""), price(0.0), year(0), mileage(0.0) {
    }

    Vehicle(const std::string& brand,
        const std::string& model,
        const std::string& plate,
        double            price,
        int               year,
        double            mileage)
        : brand(brand),
        model(model),
        plate(plate),
        price(price),
        year(year),
        mileage(mileage) {
    }

    // сеттеры
    void setBrand(const std::string& b) { brand = b; }
    void setModel(const std::string& m) { model = m; }
    void setPlate(const std::string& p) { plate = p; }
    void setPrice(double p) { price = p; }
    void setYear(int y) { year = y; }
    void setMileage(double km) { mileage = km; }

    // геттеры
    const std::string& getBrand()  const override { return brand; }
    const std::string& getModel()  const { return model; }
    const std::string& getPlate()  const { return plate; }
    double             getPrice()  const { return price; }
    int                getYear()   const override { return year; }
    double             getMileage()const override { return mileage; }

    // IVehicle
    void addTrip(double distanceKm) override
    {
        mileage += distanceKm;
    }

    bool serialize(const std::string& filename) const override
    {
        std::ofstream ofs(filename, std::ios::app);
        if (!ofs) return false;

        ofs << brand << "\n"
            << model << "\n"
            << plate << "\n"
            << price << "\n"
            << year << "\n"
            << mileage << "\n";
        return true;
    }
    bool deserialize(const std::string& filename)
    {
        std::ifstream ifs(filename);
        if (!ifs) return false;

        std::string b, m, p;
        double pr;
        int    y;
        double km;

        if (!std::getline(ifs, b)) return false;
        if (!std::getline(ifs, m)) return false;
        if (!std::getline(ifs, p)) return false;
        if (!(ifs >> pr))         return false;
        if (!(ifs >> y))          return false;
        if (!(ifs >> km))         return false;

        brand = b;
        model = m;
        plate = p;
        price = pr;
        year = y;
        mileage = km;
        return true;
    }
    virtual void print() const override
    {
        std::cout << std::left
            << std::setw(10) << brand
            << std::setw(10) << model
            << std::setw(10) << plate
            << std::setw(8) << year
            << std::setw(10) << price
            << std::setw(10) << mileage;
    }

    virtual ~Vehicle() = default;
};

class PassengerCar : public Vehicle
{
    int seats; // количество мест

public:
    PassengerCar(const std::string& brand,
        const std::string& model,
        const std::string& plate,
        double            price,
        int               year,
        double            mileage,
        int               seats)
        : Vehicle(brand, model, plate, price, year, mileage),
        seats(seats) {
    }

    void print() const override
    {
        Vehicle::print();
        std::cout << " seats=" << seats << "\n";
    }
};


class Truck : public Vehicle
{
    double maxLoad; // грузоподъёмность

public:
    Truck(const std::string& brand,
        const std::string& model,
        const std::string& plate,
        double            price,
        int               year,
        double            mileage,
        double            maxLoad)
        : Vehicle(brand, model, plate, price, year, mileage),
        maxLoad(maxLoad) {
    }

    void print() const override
    {
        Vehicle::print();
        std::cout << " load=" << maxLoad << "kg\n";
    }
};


class Bus : public Vehicle
{
    int routeNumber; // номер маршрута

public:
    Bus(const std::string& brand,
        const std::string& model,
        const std::string& plate,
        double            price,
        int               year,
        double            mileage,
        int               routeNumber)
        : Vehicle(brand, model, plate, price, year, mileage),
        routeNumber(routeNumber) {
    }

    void print() const override
    {
        Vehicle::print();
        std::cout << " route=" << routeNumber << "\n";
    }
};


double randomDistance(double minKm = 100.0, double maxKm = 1000.0)
{
    double r = static_cast<double>(std::rand()) / RAND_MAX;
    return minKm + r * (maxKm - minKm);
}


int main()
{
    setlocale(LC_ALL, "Russian");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    
    std::vector<IVehicle*> vehicles;

    // 3–4 разных объекта по предметной области
    IVehicle* v1 = new PassengerCar("Toyota", "Camry", "A123BC", 15000.0, 2010, 120000.0, 5);
    IVehicle* v2 = new Truck("MAN", "TGL", "E555TT", 40000.0, 2018, 90000.0, 7500.0);
    IVehicle* v3 = new Bus("PAZ", "3204", "K777AA", 25000.0, 2012, 200000.0, 23);
    IVehicle* v4 = new PassengerCar("BMW", "X5", "B456CD", 32000.0, 2015, 80000.0, 5);

    vehicles.push_back(v1);
    vehicles.push_back(v2);
    vehicles.push_back(v3);
    vehicles.push_back(v4);

    
    const int TRIPS = 3;
    for (int t = 0; t < TRIPS; ++t)
    {
        for (IVehicle* veh : vehicles)
        {
            double dist = randomDistance();
            veh->addTrip(dist);
        }
    }

    
    for (IVehicle* veh : vehicles)
    {
        veh->serialize("vehicles.log");
    }

    // Сортировка: сначала с годом >= 2011, внутри — по пробегу по убыванию
    std::sort(vehicles.begin(), vehicles.end(),
        [](IVehicle* a, IVehicle* b)
        {
            bool a_newer = (a->getYear() >= 2011);
            bool b_newer = (b->getYear() >= 2011);

            if (a_newer != b_newer)
                return a_newer > b_newer;

            return a->getMileage() > b->getMileage();
        });

   
    std::cout << std::left
        << std::setw(10) << "брэнд"
        << std::setw(10) << "модель"
        << std::setw(10) << "номер"
        << std::setw(8) << "год"
        << std::setw(10) << "цена"
        << std::setw(10) << "пробег"
        << "доп.инфо"
        << "\n";

    std::cout << std::string(70, '-') << "\n";

    
    for (IVehicle* veh : vehicles)
    {
        Vehicle* base = dynamic_cast<Vehicle*>(veh);
        if (base)
        {
           
            std::cout << std::left
                << std::setw(10) << base->getBrand()
                << std::setw(10) << base->getModel()
                << std::setw(10) << base->getPlate()
                << std::setw(8) << base->getYear()
                << std::setw(10) << base->getPrice()
                << std::setw(10) << base->getMileage();
        }

        if (dynamic_cast<PassengerCar*>(veh))
        {
            std::cout << " [пассажирская машина]";
        }
        else if (dynamic_cast<Truck*>(veh))
        {
            std::cout << " [грузовик]";
        }
        else if (dynamic_cast<Bus*>(veh))
        {
            std::cout << " [автобус]";
        }

        std::cout << "\n";
    }

    // Освобождение памяти
    for (IVehicle* veh : vehicles)
        delete veh;

    return 0;
}
