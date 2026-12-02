#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>

using namespace std;




class RentalException : public runtime_error {
public:
    int errorCode;
    RentalException(string msg, int code = 1) : runtime_error(msg), errorCode(code) {}
    bool isSystemError() const;
};

class ItemNotAvailableException : public RentalException {
private:
    string itemName;
public:
    ItemNotAvailableException(string name) : RentalException("Занято: " + name, 2), itemName(name) {}
    string formatNotice() const;
};

class InvalidClientAgeException : public RentalException {
private:
    int clientAge;
public:
    InvalidClientAgeException(int age) : RentalException("Возраст меньше 18 лет", 3), clientAge(age) {}
    int yearsToWait() const;
};

class ExpiredLicenseException : public RentalException {
private:
    string licenseNum;
public:
    ExpiredLicenseException(string num) : RentalException("Права истекли", 4), licenseNum(num) {}
    bool canRenewOnline() const;
};

class InsufficientFundsException : public RentalException {
private:
    double missingSum;
public:
    InsufficientFundsException(double sum) : RentalException("Недостаточно средств на карте", 5), missingSum(sum) {}
    double calcMinDeposit() const;
};

class BlacklistedClientException : public RentalException {
private:
    int bannedId;
public:
    BlacklistedClientException(int id) : RentalException("Клиент в черном списке", 6), bannedId(id) {}
    bool isPermanentBan() const;
};

class DepositFreezeException : public RentalException {
private:
    double depositSum;
public:
    DepositFreezeException(double sum) : RentalException("Ошибка блокировки залога", 7), depositSum(sum) {}
    double calcRetrySum() const;
};

class ContractClosedException : public RentalException {
private:
    int contractId;
public:
    ContractClosedException(int id) : RentalException("Договор уже закрыт", 8), contractId(id) {}
    bool isArchived() const;
};

class OverdueReturnException : public RentalException {
private:
    int overdueDays;
public:
    OverdueReturnException(int days) : RentalException("Просрочка возврата", 9), overdueDays(days) {}
    double calcPenalty() const;
};

class CriticalDamageException : public RentalException {
private:
    double damageCost;
public:
    CriticalDamageException(double cost) : RentalException("Критический ущерб", 10), damageCost(cost) {}
    bool needsCourt() const;
};

class InvalidTariffException : public RentalException {
private:
    string tariffName;
public:
    InvalidTariffException(string name) : RentalException("Неверный тариф или срок аренды", 11), tariffName(name) {}
    bool isDeprecated() const;
};

class PromoExpiredException : public RentalException {
private:
    string promoCode;
public:
    PromoExpiredException(string code) : RentalException("Промокод недействителен или истек", 12), promoCode(code) {}
    bool isSeasonal() const;
};




class GPSCoord {
private:
    double lat, lon, alt;
public:
    GPSCoord(double la = 53.9, double lo = 27.5, double al = 220.0) : lat(la), lon(lo), alt(al) {}
    double distanceTo(const GPSCoord& other) const;
    bool isInCity() const;
    void move(double dLat, double dLon);
};

class Address {
private:
    string street;
    int house;
    GPSCoord pos;
public:
    string city;
    Address(string c = "Минск", string s = "Ленина", int h = 1) : street(s), house(h), city(c) {}
    string getFullAddress() const;
    bool isSameCity(const Address& other) const;
    double distanceTo(const Address& other) const;
};

class Passport {
private:
    string series, number, issuedBy;
    int issueYear;
public:
    Passport(string s = "MP", string n = "1234567", int y = 2022) : series(s), number(n), issuedBy("РУВД"), issueYear(y) {}
    bool isValid(int currentYear) const;
    string getFullNumber() const;
};

class DriverLicense {
public:
    string number, category;
    int expYear, experienceYears;
    DriverLicense(string n = "11AA", string c = "B", int ey = 2030, int exp = 3) : number(n), category(c), expYear(ey), experienceYears(exp) {}
    bool hasCategory(const string& reqCat) const;
    bool isExpired(int currentYear) const;
    void addExperienceYear();
};

class ContactInfo {
private:
    string phone, email, telegram;
    bool isVerified;
public:
    ContactInfo(string p = "+375291112233", string e = "user@mail.by") : phone(p), email(e), telegram("@user"), isVerified(false) {}
    bool verifyByCode(int code);
    bool isPhoneValid() const;
};

class BankCard {
private:
    string cardNumber, ownerName;
    bool isBlocked;
public:
    double balance;
    BankCard(double startBal = 500.0) : cardNumber("44445555"), ownerName("CLIENT"), isBlocked(false), balance(startBal) {}
    void deposit(double sum);
    void withdraw(double sum);
    bool canPay(double sum) const;
};

class BonusAccount {
private:
    bool isActive;
public:
    int points, level;
    BonusAccount(int pts = 100) : isActive(true), points(pts), level(1) {}
    void addPoints(double paidSum);
    double usePoints(int pts);
    void updateLevel();
};






class Person {
protected:
    ContactInfo contact;
    Passport passport;
public:
    string name;
    int age;
    Person(string n = "Иван", int a = 25) : name(n), age(a) {}
    virtual ~Person() {}
    virtual string getRole() const;
    bool isAdult() const;
};

class Client : public Person {
public:
    int clientId, completedRentals;
    DriverLicense license;
    BankCard card;
    BonusAccount bonus;
    Address homeAddress;

    Client(int id = 1, string n = "Петр", int a = 25, double bal = 600.0)
        : Person(n, a), clientId(id), completedRentals(0), card(bal) {
    }

    string getRole() const override;
    void checkCanDrive(const string& category, int currentYear) const;
    void pay(double sum);
    void finishRental();
    bool livesInSameCity(const Address& branchAddr) const;
};

class VIPClient : public Client {
private:
    string personalManager;
    double vipDiscount;
    bool freeDelivery;
public:
    VIPClient(int id, string n, double bal)
        : Client(id, n, 30, bal), personalManager("Анна"), vipDiscount(0.2), freeDelivery(true) {
    }

    string getRole() const override;
    double applyVipDiscount(double sum) const;
    bool hasFreeDelivery() const;
    bool canAffordWithExtraCard(double sum, const BankCard& extraCard) const;
};

class CorporateClient : public Client {
private:
    string companyName, unp;
    Address legalAddress;
public:
    double creditLimit;

    CorporateClient(int id, string comp, double limit)
        : Client(id, comp, 35, limit), companyName(comp), unp("190001"), creditLimit(limit) {
    }

    string getRole() const override;
    bool canRentOnCredit(double sum) const;
    void useCredit(double sum);
};

class AuditLogger {
protected:
    string logTitle, lastMessage;
    int logsCount;
public:
    AuditLogger(string t = "SecLog") : logTitle(t), lastMessage("Пусто"), logsCount(0) {}
    void writeLog(const string& msg);
    void clearLogs();
    int getLogsCount() const;
    string getLastMessage() const;
};

class BlacklistRegistry : private AuditLogger {
private:
    vector<int> bannedClientIds;
    string banReason;
    int securityLevel;
public:
    using AuditLogger::getLogsCount;
    using AuditLogger::clearLogs;
    using AuditLogger::getLastMessage;

    BlacklistRegistry(int lvl = 2) : AuditLogger("Blacklist"), banReason("Нарушение"), securityLevel(lvl) {}
    void banClient(const Client& client, const string& reason);
    bool isBanned(int id) const;
    void clearBlacklist();
};

class Employee : public Person {
protected:
    int empId, workedHours;
    string position;
    double baseSalary;
public:
    Employee(int id = 1, string n = "Олег", string pos = "Работник", double sal = 1200.0)
        : Person(n, 28), empId(id), workedHours(0), position(pos), baseSalary(sal) {
    }

    string getRole() const override;
    void addWorkedHours(int hours);
    virtual double calculateSalary() const;
};

class RentalAgent : public Employee {
private:
    int branchNumber;
    double bonusPerContract;
public:
    int signedContracts;

    RentalAgent(int id = 2, string n = "Алексей")
        : Employee(id, n, "Агент", 1300.0), branchNumber(1), bonusPerContract(15.0), signedContracts(0) {
    }

    double calculateSalary() const override;
    void registerContract();
    bool verifyClient(const Client& client) const;
};

class Mechanic : public Employee {
private:
    string specialization;
    int grade;
public:
    int repairedCount;

    Mechanic(int id = 3, string n = "Громов", int g = 5)
        : Employee(id, n, "Механик", 1500.0), specialization("Транспорт"), grade(g), repairedCount(0) {
    }

    double calculateSalary() const override;
    void addRepairedItem();
    bool isHighGrade() const;
};

class BranchManager : public Employee {
private:
    string department;
    int staffCount;
    double kpiCoeff;
    Address officeAddress;
public:
    BranchManager(int id = 4, string n = "Орлов")
        : Employee(id, n, "Директор", 2200.0), department("Центр"), staffCount(5), kpiCoeff(0.2) {
    }

    double calculateSalary() const override;
    void rewardAgent(RentalAgent& agent, int extraHours);
    bool approveDiscount(double percent) const;
    void assignMechanic(Mechanic& mech) const;
};






class TrackableAsset {
protected:
    string serialNumber;
    int prodYear;
    bool isActive;
public:
    TrackableAsset(string sn = "SN-01", int y = 2025) : serialNumber(sn), prodYear(y), isActive(true) {}
    virtual ~TrackableAsset() {}
    virtual string getStatus() const;
    void deactivate();
};

class GpsBeacon : virtual public TrackableAsset {
protected:
    string simNumber;
    int satellites;
    GPSCoord currentPos;
public:
    GpsBeacon(string sn = "SN-GPS") : TrackableAsset(sn, 2025), simNumber("+37529"), satellites(8) {}
    void updatePosition(double dLat, double dLon);
    bool hasSignal() const;
    string getStatus() const override;
};

class InsuredObject : virtual public TrackableAsset {
protected:
    string company;
    double insuredSum, franchise;
public:
    InsuredObject(string sn = "SN-INS", double sum = 50000.0)
        : TrackableAsset(sn, 2025), company("Белгосстрах"), insuredSum(sum), franchise(200.0) {
    }

    double calculatePayout(double damage) const;
    bool isCovered(double damage) const;
    string getStatus() const override;
};

class PremiumRentalCar : public GpsBeacon, public InsuredObject {
private:
    string modelName;
    bool driverIncluded;
public:
    double vipDailyRate;

    PremiumRentalCar(string sn, string model, double rate)
        : TrackableAsset(sn, 2026), GpsBeacon(sn), InsuredObject(sn, 90000.0),
        modelName(model), driverIncluded(true), vipDailyRate(rate) {
    }

    string getStatus() const override;
    double calculateVipTrip(int days, bool withDriver) const;
    void pingCar(double dLat, double dLon);
};





class RentalItem {
protected:
    double dailyPrice;
public:
    int itemId;
    string title;
    double wearPercent;
    bool isAvailable;

    RentalItem(int id = 1, string t = "Предмет", double p = 20.0)
        : dailyPrice(p), itemId(id), title(t), wearPercent(0.0), isAvailable(true) {
    }

    virtual ~RentalItem() {}
    virtual double calculateRate() const;
    virtual string getCategory() const;
    void rentItem();
    void returnItem(double addedWear);
};

class Vehicle : public RentalItem {
protected:
    string licensePlate, reqCategory;
    double fuelPercent;
public:
    double mileageKm;

    Vehicle(int id, string t, double p, string plate = "0001", string cat = "B")
        : RentalItem(id, t, p), licensePlate(plate), reqCategory(cat), fuelPercent(100.0), mileageKm(1000.0) {
    }

    double calculateRate() const override;
    string getCategory() const override;
    void addMileage(double km);
    void refuel(double addedFuel);
};

class PassengerCar : public Vehicle {
private:
    int seats;
    bool isAutomatic, hasAirCond;
    double trunkVolume;
public:
    PassengerCar(int id, string t, double p, string plate, bool isAuto = true)
        : Vehicle(id, t, p, plate, "B"), seats(5), isAutomatic(isAuto), hasAirCond(true), trunkVolume(450.0) {
    }

    double calculateRate() const override;
    string getCategory() const override;
    bool fitsFamily(int passengers, double luggage) const;
};

class ElectricScooter : public Vehicle {
private:
    double batteryWh;
    int chargePercent, maxSpeed;
public:
    ElectricScooter(int id, string t, double p, int charge = 100)
        : Vehicle(id, t, p, "SCOOT", "AM"), batteryWh(500.0), chargePercent(charge), maxSpeed(25) {
    }

    double calculateRate() const override;
    double estimateRangeKm() const;
    void chargeBattery(int addPct);
};

class Bicycle : public Vehicle {
private:
    int gearsCount, frameInches;
    bool hasDiscBrakes;
public:
    Bicycle(int id, string t, double p)
        : Vehicle(id, t, p, "BIKE", "NONE"), gearsCount(21), frameInches(19), hasDiscBrakes(true) {
    }

    double calculateRate() const override;
    bool fitsRiderHeight(int heightCm) const;
};

class SportEquipment : public RentalItem {
protected:
    string season, level;
    int minAge;
public:
    SportEquipment(int id, string t, double p, string s = "Winter")
        : RentalItem(id, t, p), season(s), level("Amateur"), minAge(12) {
    }

    bool isWinterGear() const;
    string getCategory() const override;
};

class SkiSet : public SportEquipment {
private:
    int skiLength, bootSize;
    bool hasPoles;
public:
    SkiSet(int id, string t, double p, int len = 170, int boot = 42)
        : SportEquipment(id, t, p, "Winter"), skiLength(len), bootSize(boot), hasPoles(true) {
    }

    double calculateRate() const override;
    bool fitsSkier(int heightCm, int shoeSize) const;
};

class CampingTent : public SportEquipment {
private:
    int placesCount, waterResistanceMm;
    double weightKg;
public:
    CampingTent(int id, string t, double p, int places = 4)
        : SportEquipment(id, t, p, "Summer"), placesCount(places), waterResistanceMm(3000), weightKg(4.5) {
    }

    double calculateRate() const override;
    bool canHoldStorm() const;
};

class PowerTool : public RentalItem {
private:
    int powerWatts, voltage;
    bool hasCase;
public:
    PowerTool(int id, string t, double p, int watts = 1500)
        : RentalItem(id, t, p), powerWatts(watts), voltage(220), hasCase(true) {
    }

    double calculateRate() const override;
    double calcEnergyKwh(double hours) const;
};




class TariffPlan {
private:
    int minDays, maxDays;
    double discountCoeff;
public:
    string name;

    TariffPlan(string n = "Стандарт", int minD = 1, int maxD = 30, double coeff = 0.9)
        : minDays(minD), maxDays(maxD), discountCoeff(coeff), name(n) {
    }

    void validate() const;
    double calculateCost(double dailyRate, int days) const;
    bool isDaysAllowed(int days) const;
};

class DiscountPolicy {
protected:
    string policyName;
    double discountPercent, maxDiscountSum;
public:
    DiscountPolicy(string n = "Базовая", double pct = 10.0, double maxS = 100.0)
        : policyName(n), discountPercent(pct), maxDiscountSum(maxS) {
    }

    double calculateDiscount(double orderSum) const;
    bool isApplicable(double orderSum) const;
};

class SeasonalPromo : protected DiscountPolicy {
private:
    string promoCode, seasonName;
    bool isExpired;
public:
    using DiscountPolicy::calculateDiscount;
    using DiscountPolicy::isApplicable;

    SeasonalPromo(string code = "WIN26", double pct = 15.0)
        : DiscountPolicy("Сезон", pct, 150.0), promoCode(code), seasonName("Winter"), isExpired(false) {
    }

    double applyPromoCode(const string& code, double sum) const;
    void expirePromo();
    bool canUseByClient(const Client& client) const;
};

class InsurancePolicy {
private:
    string policyNumber;
    double coverageLimit, dailyFee;
public:
    InsurancePolicy(string num = "POL-1", double limit = 3000.0, double fee = 5.0)
        : policyNumber(num), coverageLimit(limit), dailyFee(fee) {
    }

    double calculateInsuranceFee(int days) const;
    double calculateClientLiability(double damageCost) const;
    bool coversItem(const RentalItem& item) const;
};

class SecurityDeposit {
private:
    int depositId;
    double depositSum;
    bool isFrozen, isReleased;
public:
    SecurityDeposit(int id = 1, double sum = 150.0)
        : depositId(id), depositSum(sum), isFrozen(false), isReleased(false) {
    }

    void freezeOnCard(BankCard& card);
    void releaseToCard(BankCard& card);
    bool isSufficientFor(const RentalItem& item) const;
};

class RentalContract {
public:
    int contractId, rentalDays;
    bool isActive;
    Client* client;
    RentalItem* item;
    TariffPlan tariff;

    RentalContract(int id, Client* c, RentalItem* it, const TariffPlan& tp, int days)
        : contractId(id), rentalDays(days), isActive(false), client(c), item(it), tariff(tp) {
    }

    double calculateRentCost() const;
    void startContract(RentalAgent& agent);
    void closeContract(double addedWear);
};

class Invoice {
public:
    int invoiceId;
    double rentCost, insuranceCost;
    bool isPaid;

    Invoice(int id, const RentalContract& contract, const InsurancePolicy& ins);
    double getTotalSum() const;
    void payWithCard(BankCard& card);
};

class MaintenanceTicket {
private:
    int ticketId, priority;
    string description;
    bool isCompleted;
public:
    MaintenanceTicket(int id, const RentalItem& item, string desc, int prio = 4)
        : ticketId(id), priority(prio), description(desc + ": " + item.title), isCompleted(false) {
    }

    void repairItem(Mechanic& mechanic, RentalItem& item);
    bool isUrgent() const;
};

class RentalBranch {
private:
    int branchId;
    BranchManager* manager;
public:
    string branchName;
    Address address;
    vector<RentalItem*> items;
    double totalRevenue;

    RentalBranch(int id, string name, const Address& addr, BranchManager* mgr = nullptr)
        : branchId(id), manager(mgr), branchName(name), address(addr), totalRevenue(0.0) {
    }

    void addItem(RentalItem* item);
    int getAvailableCount() const;
    void registerInvoicePayment(const Invoice& inv);
    RentalItem* findItemById(int id);
    bool isClientAllowed(const Client& client, const BlacklistRegistry& bl) const;
};