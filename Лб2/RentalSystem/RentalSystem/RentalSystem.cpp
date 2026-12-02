#include "RentalSystem.h"

using namespace std;




bool RentalException::isSystemError() const {
    return errorCode == 1;
}
string ItemNotAvailableException::formatNotice() const {
    return "Отказ по предмету: " + itemName;
}
int InvalidClientAgeException::yearsToWait() const {
    return 18 - clientAge;
}
bool ExpiredLicenseException::canRenewOnline() const {
    return !licenseNum.empty();
}
double InsufficientFundsException::calcMinDeposit() const {
    return missingSum + 10.0;
}
bool BlacklistedClientException::isPermanentBan() const {
    return bannedId > 0;
}
double DepositFreezeException::calcRetrySum() const {
    return depositSum * 0.5;
}
bool ContractClosedException::isArchived() const {
    return contractId > 0;
}
double OverdueReturnException::calcPenalty() const {
    return overdueDays * 20.0;
}
bool CriticalDamageException::needsCourt() const {
    return damageCost > 1000.0;
}
bool InvalidTariffException::isDeprecated() const {
    return tariffName.empty();
}
bool PromoExpiredException::isSeasonal() const {
    return promoCode.length() >= 4;
}




double GPSCoord::distanceTo(const GPSCoord& other) const {
    return sqrt(pow(lat - other.lat, 2) + pow(lon - other.lon, 2)) * 100.0;
}
bool GPSCoord::isInCity() const {
    return lat >= 53.0 && lat <= 55.0;
}
void GPSCoord::move(double dLat, double dLon) {
    lat += dLat;
    lon += dLon;
}

string Address::getFullAddress() const {
    return city + ", ул. " + street + ", д. " + to_string(house);
}
bool Address::isSameCity(const Address& other) const {
    return city == other.city;
}
double Address::distanceTo(const Address& other) const {
    return pos.distanceTo(other.pos);
}

bool Passport::isValid(int currentYear) const {
    return (currentYear - issueYear) <= 10 && !number.empty();
}
string Passport::getFullNumber() const {
    return series + number;
}

bool DriverLicense::hasCategory(const string& reqCat) const {
    return category.find(reqCat) != string::npos;
}
bool DriverLicense::isExpired(int currentYear) const {
    return currentYear > expYear;
}
void DriverLicense::addExperienceYear() {
    experienceYears++;
}

bool ContactInfo::verifyByCode(int code) {
    if (code == 1234) isVerified = true;
    return isVerified;
}
bool ContactInfo::isPhoneValid() const {
    return phone.length() >= 10;
}

void BankCard::deposit(double sum) {
    if (!isBlocked && sum > 0) balance += sum;
}
void BankCard::withdraw(double sum) {
    if (isBlocked || balance < sum) throw InsufficientFundsException(sum);
    balance -= sum;
}
bool BankCard::canPay(double sum) const {
    return !isBlocked && balance >= sum;
}

void BonusAccount::addPoints(double paidSum) {
    if (isActive && paidSum > 0) points += (int)(paidSum * 0.1 * level);
}
double BonusAccount::usePoints(int pts) {
    if (!isActive || pts > points) return 0.0;
    points -= pts;
    return pts * 0.5;
}
void BonusAccount::updateLevel() {
    if (points >= 500) level = 2;
}




string Person::getRole() const {
    return "Человек: " + name;
}
bool Person::isAdult() const {
    return age >= 18;
}

string Client::getRole() const {
    return "Клиент #" + to_string(clientId) + " (" + name + ")";
}
void Client::checkCanDrive(const string& category, int currentYear) const {
    if (!isAdult()) throw InvalidClientAgeException(age);
    if (license.isExpired(currentYear) || !license.hasCategory(category)) {
        throw ExpiredLicenseException(license.number);
    }
}
void Client::pay(double sum) {
    card.withdraw(sum);
    bonus.addPoints(sum);
}
void Client::finishRental() {
    completedRentals++;
    bonus.updateLevel();
}
bool Client::livesInSameCity(const Address& branchAddr) const {
    return homeAddress.isSameCity(branchAddr);
}

string VIPClient::getRole() const {
    return "VIP-клиент: " + name;
}
double VIPClient::applyVipDiscount(double sum) const {
    return sum * (1.0 - vipDiscount);
}
bool VIPClient::hasFreeDelivery() const {
    return freeDelivery;
}
bool VIPClient::canAffordWithExtraCard(double sum, const BankCard& extraCard) const {
    return (card.balance + extraCard.balance) >= applyVipDiscount(sum);
}

string CorporateClient::getRole() const {
    return "Компания: " + companyName;
}
bool CorporateClient::canRentOnCredit(double sum) const {
    return creditLimit >= sum;
}
void CorporateClient::useCredit(double sum) {
    if (canRentOnCredit(sum)) creditLimit -= sum;
}

void AuditLogger::writeLog(const string& msg) {
    lastMessage = "[" + logTitle + "] " + msg;
    logsCount++;
}
void AuditLogger::clearLogs() {
    logsCount = 0;
    lastMessage = "";
}
int AuditLogger::getLogsCount() const {
    return logsCount;
}
string AuditLogger::getLastMessage() const {
    return lastMessage;
}

void BlacklistRegistry::banClient(const Client& client, const string& reason) {
    bannedClientIds.push_back(client.clientId);
    banReason = reason;
    writeLog("Бан клиента " + client.name + ": " + reason);
}
bool BlacklistRegistry::isBanned(int id) const {
    for (size_t i = 0; i < bannedClientIds.size(); i++) {
        if (bannedClientIds[i] == id) return true;
    }
    return false;
}
void BlacklistRegistry::clearBlacklist() {
    bannedClientIds.clear();
    writeLog("Черный список очищен");
}

string Employee::getRole() const {
    return position + ": " + name;
}
void Employee::addWorkedHours(int hours) {
    if (hours > 0) workedHours += hours;
}
double Employee::calculateSalary() const {
    return baseSalary + workedHours * 5.0;
}

double RentalAgent::calculateSalary() const {
    return Employee::calculateSalary() + signedContracts * bonusPerContract;
}
void RentalAgent::registerContract() {
    signedContracts++;
}
bool RentalAgent::verifyClient(const Client& client) const {
    return client.isAdult();
}

double Mechanic::calculateSalary() const {
    return Employee::calculateSalary() + repairedCount * 30.0;
}
void Mechanic::addRepairedItem() {
    repairedCount++;
}
bool Mechanic::isHighGrade() const {
    return grade >= 4;
}

double BranchManager::calculateSalary() const {
    return baseSalary * (1.0 + kpiCoeff);
}
void BranchManager::rewardAgent(RentalAgent& agent, int extraHours) {
    agent.addWorkedHours(extraHours);
}
bool BranchManager::approveDiscount(double percent) const {
    return percent <= 30.0;
}
void BranchManager::assignMechanic(Mechanic& mech) const {
    if (mech.isHighGrade()) {
        mech.addWorkedHours(2);
    }
}





string TrackableAsset::getStatus() const {
    return "Актив SN: " + serialNumber;
}
void TrackableAsset::deactivate() {
    isActive = false;
}

void GpsBeacon::updatePosition(double dLat, double dLon) {
    currentPos.move(dLat, dLon);
}
bool GpsBeacon::hasSignal() const {
    return satellites >= 4 && isActive;
}
string GpsBeacon::getStatus() const {
    return "Маяк: " + serialNumber;
}

double InsuredObject::calculatePayout(double damage) const {
    if (damage <= franchise) return 0.0;
    double payout = damage - franchise;
    return (payout > insuredSum) ? insuredSum : payout;
}
bool InsuredObject::isCovered(double damage) const {
    return damage <= insuredSum;
}
string InsuredObject::getStatus() const {
    return "Страховка: " + serialNumber;
}

string PremiumRentalCar::getStatus() const {
    return "VIP-Авто " + modelName + " [" + serialNumber + "]";
}
double PremiumRentalCar::calculateVipTrip(int days, bool withDriver) const {
    double sum = vipDailyRate * days;
    if (withDriver && driverIncluded) sum += 100.0 * days;
    return sum;
}
void PremiumRentalCar::pingCar(double dLat, double dLon) {
    updatePosition(dLat, dLon);
}





double RentalItem::calculateRate() const {
    return dailyPrice;
}
string RentalItem::getCategory() const {
    return "Предмет проката";
}
void RentalItem::rentItem() {
    if (!isAvailable) throw ItemNotAvailableException(title);
    isAvailable = false;
}
void RentalItem::returnItem(double addedWear) {
    isAvailable = true;
    wearPercent += addedWear;
    if (wearPercent < 0.0) wearPercent = 0.0;
    if (wearPercent > 100.0) wearPercent = 100.0;
}

double Vehicle::calculateRate() const {
    return dailyPrice * 1.1;
}
string Vehicle::getCategory() const {
    return "Транспорт (" + licensePlate + ")";
}
void Vehicle::addMileage(double km) {
    if (km > 0) mileageKm += km;
}
void Vehicle::refuel(double addedFuel) {
    fuelPercent += addedFuel;
    if (fuelPercent > 100.0) fuelPercent = 100.0;
}

double PassengerCar::calculateRate() const {
    return dailyPrice + (isAutomatic ? 10.0 : 0.0) + (hasAirCond ? 5.0 : 0.0);
}
string PassengerCar::getCategory() const {
    return "Легковой авто (" + licensePlate + ")";
}
bool PassengerCar::fitsFamily(int passengers, double luggage) const {
    return passengers <= seats && luggage <= trunkVolume;
}

double ElectricScooter::calculateRate() const {
    return (chargePercent >= 50) ? dailyPrice : dailyPrice * 0.8;
}
double ElectricScooter::estimateRangeKm() const {
    return (batteryWh / 15.0) * (chargePercent / 100.0);
}
void ElectricScooter::chargeBattery(int addPct) {
    chargePercent += addPct;
    if (chargePercent > 100) chargePercent = 100;
}

double Bicycle::calculateRate() const {
    return dailyPrice + (hasDiscBrakes ? 2.0 : 0.0);
}
bool Bicycle::fitsRiderHeight(int heightCm) const {
    return heightCm >= 155 && heightCm <= 195;
}

bool SportEquipment::isWinterGear() const {
    return season == "Winter";
}
string SportEquipment::getCategory() const {
    return "Спорт-инвентарь (" + season + ")";
}

double SkiSet::calculateRate() const {
    return dailyPrice + (hasPoles ? 3.0 : 0.0);
}
bool SkiSet::fitsSkier(int heightCm, int shoeSize) const {
    return bootSize == shoeSize && abs((heightCm - 15) - skiLength) <= 15;
}

double CampingTent::calculateRate() const {
    return dailyPrice + placesCount * 2.0;
}
bool CampingTent::canHoldStorm() const {
    return waterResistanceMm >= 3000;
}

double PowerTool::calculateRate() const {
    return dailyPrice + (powerWatts / 500.0);
}
double PowerTool::calcEnergyKwh(double hours) const {
    return (powerWatts * hours) / 1000.0;
}






void TariffPlan::validate() const {
    if (minDays <= 0 || discountCoeff <= 0.0) throw InvalidTariffException(name);
}
double TariffPlan::calculateCost(double dailyRate, int days) const {
    validate();
    double sum = dailyRate * days;
    return (days >= 7) ? sum * discountCoeff : sum;
}
bool TariffPlan::isDaysAllowed(int days) const {
    return days >= minDays && days <= maxDays;
}

double DiscountPolicy::calculateDiscount(double orderSum) const {
    double d = orderSum * (discountPercent / 100.0);
    return (d > maxDiscountSum) ? maxDiscountSum : d;
}
bool DiscountPolicy::isApplicable(double orderSum) const {
    return orderSum >= 30.0;
}

double SeasonalPromo::applyPromoCode(const string& code, double sum) const {
    if (isExpired || code != promoCode) throw PromoExpiredException(code);
    return sum - calculateDiscount(sum);
}
void SeasonalPromo::expirePromo() {
    isExpired = true;
}
bool SeasonalPromo::canUseByClient(const Client& client) const {
    return !isExpired && client.isAdult();
}

double InsurancePolicy::calculateInsuranceFee(int days) const {
    return dailyFee * days;
}
double InsurancePolicy::calculateClientLiability(double damageCost) const {
    return (damageCost <= coverageLimit) ? 0.0 : (damageCost - coverageLimit);
}
bool InsurancePolicy::coversItem(const RentalItem& item) const {
    return coverageLimit >= item.calculateRate() * 10.0;
}

void SecurityDeposit::freezeOnCard(BankCard& card) {
    if (!card.canPay(depositSum)) throw DepositFreezeException(depositSum);
    card.withdraw(depositSum);
    isFrozen = true;
}
void SecurityDeposit::releaseToCard(BankCard& card) {
    if (isFrozen && !isReleased) {
        card.deposit(depositSum);
        isFrozen = false;
        isReleased = true;
    }
}
bool SecurityDeposit::isSufficientFor(const RentalItem& item) const {
    return depositSum >= item.calculateRate() * 2.0;
}

double RentalContract::calculateRentCost() const {
    return item ? tariff.calculateCost(item->calculateRate(), rentalDays) : 0.0;
}
void RentalContract::startContract(RentalAgent& agent) {
    item->rentItem();
    agent.registerContract();
    isActive = true;
}
void RentalContract::closeContract(double addedWear) {
    if (!isActive) throw ContractClosedException(contractId);
    item->returnItem(addedWear);
    isActive = false;
}

Invoice::Invoice(int id, const RentalContract& contract, const InsurancePolicy& ins) {
    invoiceId = id;
    rentCost = contract.calculateRentCost();
    insuranceCost = ins.calculateInsuranceFee(contract.rentalDays);
    isPaid = false;
}
double Invoice::getTotalSum() const {
    return rentCost + insuranceCost;
}
void Invoice::payWithCard(BankCard& card) {
    card.withdraw(getTotalSum());
    isPaid = true;
}

void MaintenanceTicket::repairItem(Mechanic& mechanic, RentalItem& item) {
    mechanic.addRepairedItem();
    item.returnItem(-item.wearPercent);
    isCompleted = true;
}
bool MaintenanceTicket::isUrgent() const {
    return priority >= 4 && !isCompleted;
}

void RentalBranch::addItem(RentalItem* item) {
    if (item != nullptr) items.push_back(item);
}
int RentalBranch::getAvailableCount() const {
    int count = 0;
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i]->isAvailable) count++;
    }
    return count;
}
void RentalBranch::registerInvoicePayment(const Invoice& inv) {
    if (inv.isPaid) totalRevenue += inv.getTotalSum();
}
RentalItem* RentalBranch::findItemById(int id) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i]->itemId == id) return items[i];
    }
    return nullptr;
}
bool RentalBranch::isClientAllowed(const Client& client, const BlacklistRegistry& bl) const {
    return client.isAdult() && !bl.isBanned(client.clientId);
}