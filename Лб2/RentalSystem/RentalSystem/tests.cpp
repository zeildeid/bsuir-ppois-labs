#include <UnitTest++/UnitTest++.h>
#include <clocale>
#include "RentalSystem.h"

using namespace std;

TEST(TestItemsAndPolymorphism) {
    PassengerCar car(1, "VW Polo", 70.0, "1234 AB-7", true);
    SkiSet skis(2, "Atomic", 25.0, 170, 42);
    RentalItem* items[2] = { &car, &skis };

    CHECK(items[0]->calculateRate() > 70.0);
    CHECK(items[1]->calculateRate() > 25.0);
    CHECK(!car.getCategory().empty());
    CHECK(car.fitsFamily(4, 300.0));
    CHECK(skis.fitsSkier(180, 42));
}

TEST(TestAllInheritanceTypes) {
    PremiumRentalCar lux("SN-777", "Mercedes S", 300.0);
    CHECK(lux.hasSignal());
    CHECK(lux.isCovered(40000.0));
    CHECK_CLOSE(800.0, lux.calculateVipTrip(2, true), 0.01);
    CHECK_CLOSE(0.0, lux.calculatePayout(100.0), 0.01);
    CHECK_CLOSE(800.0, lux.calculatePayout(1000.0), 0.01);
    lux.pingCar(0.01, 0.01);
    CHECK(!lux.getStatus().empty());
    lux.deactivate();
    CHECK(!lux.hasSignal());

    SeasonalPromo promo("WIN26", 20.0);
    Client adultClient(5, "Олег", 25, 500.0);
    CHECK(promo.canUseByClient(adultClient));
    CHECK(promo.isApplicable(100.0));
    CHECK_CLOSE(80.0, promo.applyPromoCode("WIN26", 100.0), 0.01);
    promo.expirePromo();
    CHECK_THROW(promo.applyPromoCode("WIN26", 100.0), PromoExpiredException);

    BlacklistRegistry bl;
    Client badClient(99, "Нарушитель", 22, 100.0);
    bl.banClient(badClient, "Долг");
    CHECK(bl.isBanned(99));
    CHECK_EQUAL(1, bl.getLogsCount());
    CHECK(!bl.getLastMessage().empty());
    bl.clearBlacklist();
    CHECK(!bl.isBanned(99));
    bl.clearLogs();
    CHECK_EQUAL(0, bl.getLogsCount());
}

TEST(TestFullRentalWorkflow) {
    Address addr("Минск", "Независимости", 10);
    BranchManager mgr(1, "Директор");
    RentalBranch branch(1, "Центр", addr, &mgr);

    PassengerCar car(10, "Skoda", 80.0, "5555 AA-7");
    branch.addItem(&car);
    CHECK_EQUAL(1, branch.getAvailableCount());
    CHECK(branch.findItemById(10) == &car);
    CHECK(branch.findItemById(999) == nullptr);

    Client client(1, "Иван", 25, 1000.0);
    RentalAgent agent(2, "Алексей");
    Mechanic mech(3, "Громов", 5);
    TariffPlan tariff("Стандарт", 1, 30, 0.9);
    InsurancePolicy ins("POL-1", 2000.0, 10.0);
    SecurityDeposit dep(1, 200.0);
    BlacklistRegistry bl;

    CHECK(branch.isClientAllowed(client, bl));
    CHECK(ins.coversItem(car));
    CHECK(dep.isSufficientFor(car));

    dep.freezeOnCard(client.card);
    RentalContract contract(101, &client, &car, tariff, 3);
    contract.startContract(agent);
    CHECK_EQUAL(0, branch.getAvailableCount());

    CHECK_THROW(car.rentItem(), ItemNotAvailableException);

    Invoice inv(501, contract, ins);
    inv.payWithCard(client.card);
    branch.registerInvoicePayment(inv);

    contract.closeContract(5.0);
    CHECK_THROW(contract.closeContract(1.0), ContractClosedException);
    dep.releaseToCard(client.card);
    CHECK_EQUAL(1, branch.getAvailableCount());

    MaintenanceTicket ticket(1, car, "ТО", 4);
    CHECK(ticket.isUrgent());
    ticket.repairItem(mech, car);
    CHECK(!ticket.isUrgent());
    CHECK_CLOSE(0.0, car.wearPercent, 0.01);
}

TEST(TestGeoDocumentsAndContacts) {
    GPSCoord c1(53.9, 27.5);
    GPSCoord c2(54.0, 27.6);
    CHECK(c1.isInCity());
    CHECK(c1.distanceTo(c2) > 0.0);
    c1.move(0.05, 0.05);

    Address a1("Минск", "Ленина", 5);
    Address a2("Минск", "Победителей", 12);
    CHECK(a1.isSameCity(a2));
    CHECK(!a1.getFullAddress().empty());
    CHECK_CLOSE(0.0, a1.distanceTo(a2), 0.01);

    Passport pass("MP", "7654321", 2022);
    CHECK(pass.isValid(2026));
    CHECK_EQUAL("MP7654321", pass.getFullNumber());

    DriverLicense dl("11AA", "BC", 2030, 3);
    CHECK(dl.hasCategory("B"));
    CHECK(!dl.isExpired(2026));
    dl.addExperienceYear();
    CHECK_EQUAL(4, dl.experienceYears);

    ContactInfo ci("+375291112233", "test@mail.by");
    CHECK(ci.isPhoneValid());
    CHECK(!ci.verifyByCode(9999));
    CHECK(ci.verifyByCode(1234));
}

TEST(TestBankCardAndBonuses) {
    BankCard card(200.0);
    card.deposit(100.0);
    CHECK(card.canPay(250.0));
    card.withdraw(150.0);
    CHECK_CLOSE(150.0, card.balance, 0.01);
    CHECK_THROW(card.withdraw(500.0), InsufficientFundsException);

    BonusAccount bonus(480);
    bonus.addPoints(300.0);
    bonus.updateLevel();
    CHECK_EQUAL(2, bonus.level);
    CHECK_CLOSE(50.0, bonus.usePoints(100), 0.01);
    CHECK_CLOSE(0.0, bonus.usePoints(10000), 0.01);
}

TEST(TestClientsHierarchy) {
    Client c(1, "Петр", 24, 500.0);
    Address branchAddr("Минск", "Независимости", 1);
    CHECK(c.livesInSameCity(branchAddr));
    CHECK(!c.getRole().empty());
    c.checkCanDrive("B", 2026);
    c.pay(100.0);
    c.finishRental();
    CHECK_EQUAL(1, c.completedRentals);

    VIPClient vip(2, "Анна", 1000.0);
    BankCard extraCard(500.0);
    CHECK(!vip.getRole().empty());
    CHECK_CLOSE(80.0, vip.applyVipDiscount(100.0), 0.01);
    CHECK(vip.hasFreeDelivery());
    CHECK(vip.canAffordWithExtraCard(1500.0, extraCard));

    CorporateClient corp(3, "ООО Техно", 3000.0);
    CHECK(!corp.getRole().empty());
    CHECK(corp.canRentOnCredit(2000.0));
    corp.useCredit(1000.0);
    CHECK_CLOSE(2000.0, corp.creditLimit, 0.01);
}

TEST(TestEmployeesAndSalaries) {
    Client adult(1, "Иван", 25, 300.0);
    RentalAgent agent(2, "Алексей");
    Mechanic mech(3, "Громов", 5);
    BranchManager mgr(4, "Орлов");

    CHECK(agent.verifyClient(adult));
    agent.registerContract();
    mgr.rewardAgent(agent, 10);
    CHECK(agent.calculateSalary() > 1300.0);

    CHECK(mech.isHighGrade());
    mech.addRepairedItem();
    mgr.assignMechanic(mech);
    CHECK(mech.calculateSalary() > 1500.0);

    CHECK(mgr.approveDiscount(25.0));
    CHECK(!mgr.approveDiscount(40.0));
    CHECK_CLOSE(2640.0, mgr.calculateSalary(), 0.01);
}

TEST(TestOtherRentalItems) {
    Vehicle baseVeh(1, "Фургон", 100.0, "1111 AA-7", "B");
    CHECK_CLOSE(110.0, baseVeh.calculateRate(), 0.01);
    baseVeh.addMileage(150.0);
    baseVeh.refuel(10.0);
    CHECK_CLOSE(1150.0, baseVeh.mileageKm, 0.01);

    ElectricScooter scooter(2, "Xiaomi", 20.0, 40);
    CHECK_CLOSE(16.0, scooter.calculateRate(), 0.01);
    scooter.chargeBattery(40);
    CHECK_CLOSE(20.0, scooter.calculateRate(), 0.01);
    CHECK(scooter.estimateRangeKm() > 20.0);

    Bicycle bike(3, "GT", 15.0);
    CHECK_CLOSE(17.0, bike.calculateRate(), 0.01);
    CHECK(bike.fitsRiderHeight(175));

    CampingTent tent(4, "Tramp", 20.0, 4);
    CHECK(!tent.isWinterGear());
    CHECK_CLOSE(28.0, tent.calculateRate(), 0.01);
    CHECK(tent.canHoldStorm());

    PowerTool drill(5, "Bosch", 25.0, 1500);
    CHECK_CLOSE(28.0, drill.calculateRate(), 0.01);
    CHECK_CLOSE(3.0, drill.calcEnergyKwh(2.0), 0.01);
}


TEST(TestTariffInsuranceAndDeposit) {
    TariffPlan tp("Недельный", 1, 30, 0.8);
    CHECK(tp.isDaysAllowed(7));
    CHECK_CLOSE(560.0, tp.calculateCost(100.0, 7), 0.01);

    TariffPlan badTp("Битый", 0, 10, 0.9);
    CHECK_THROW(badTp.validate(), InvalidTariffException);

    InsurancePolicy ins("POL-2", 1000.0, 5.0);
    CHECK_CLOSE(0.0, ins.calculateClientLiability(800.0), 0.01);
    CHECK_CLOSE(500.0, ins.calculateClientLiability(1500.0), 0.01);

    BankCard poorCard(50.0);
    SecurityDeposit dep(2, 200.0);
    CHECK_THROW(dep.freezeOnCard(poorCard), DepositFreezeException);
}


TEST(TestClientValidationExceptions) {
    Client young(10, "Подросток", 16, 100.0);
    CHECK_THROW(young.checkCanDrive("B", 2026), InvalidClientAgeException);

    Client expired(11, "Водитель", 30, 500.0);
    expired.license.expYear = 2020;
    CHECK_THROW(expired.checkCanDrive("B", 2026), ExpiredLicenseException);
}


TEST(TestAllExceptionClassesMethods) {
    RentalException e1("err", 1);
    CHECK(e1.isSystemError());

    ItemNotAvailableException e2("Авто");
    CHECK(!e2.formatNotice().empty());

    InvalidClientAgeException e3(15);
    CHECK_EQUAL(3, e3.yearsToWait());

    ExpiredLicenseException e4("AA123");
    CHECK(e4.canRenewOnline());

    InsufficientFundsException e5(50.0);
    CHECK_CLOSE(60.0, e5.calcMinDeposit(), 0.01);

    BlacklistedClientException e6(7);
    CHECK(e6.isPermanentBan());

    DepositFreezeException e7(200.0);
    CHECK_CLOSE(100.0, e7.calcRetrySum(), 0.01);

    ContractClosedException e8(101);
    CHECK(e8.isArchived());

    OverdueReturnException e9(3);
    CHECK_CLOSE(60.0, e9.calcPenalty(), 0.01);

    CriticalDamageException e10(1500.0);
    CHECK(e10.needsCourt());

    InvalidTariffException e11("");
    CHECK(e11.isDeprecated());

    PromoExpiredException e12("WIN26");
    CHECK(e12.isSeasonal());
}

int main() {
    setlocale(LC_ALL, "Russian");
    return UnitTest::RunAllTests();
}