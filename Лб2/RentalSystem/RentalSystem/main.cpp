#include <iostream>
#include <vector>
#include <string>
#include <clocale>
#include "RentalSystem.h"

using namespace std;

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка: введите целое число." << endl;
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка: введите число." << endl;
    }
}

void printClients(const vector<Client*>& clients, int activeIndex) {
    cout << "\n--- СПИСОК КЛИЕНТОВ ---" << endl;
    for (size_t i = 0; i < clients.size(); i++) {
        Client* c = clients[i];
        cout << ((int)i == activeIndex ? ">> " : "   ")
            << "ID: " << c->clientId
            << " | " << c->name
            << " | Возраст: " << c->age
            << " | Город: " << c->homeAddress.city
            << " | Права: " << c->license.category
            << " | Баланс: " << c->card.balance << " BYN"
            << " | Бонусы: " << c->bonus.points << endl;
    }
}

void menuClients(vector<Client*>& clients, int& activeIndex, int& nextClientId) {
    int ch = -1;
    while (ch != 0) {
        cout << "\n--- РАЗДЕЛ: КЛИЕНТЫ ---" << endl;
        cout << "1. Показать всех клиентов" << endl;
        cout << "2. Добавить нового клиента" << endl;
        cout << "3. Выбрать активного клиента" << endl;
        cout << "4. Пополнить карту активного клиента" << endl;
        cout << "0. Назад в главное меню" << endl;
        ch = readInt("Выбор: ");

        if (ch == 1) {
            printClients(clients, activeIndex);
        }
        else if (ch == 2) {
            string name, city, cat;
            cout << "Введите ФИО нового клиента: ";
            getline(cin, name);
            int age = readInt("Введите возраст: ");
            double balance = readDouble("Введите начальный баланс карты (BYN): ");
            cout << "Введите город проживания: ";
            getline(cin, city);
            cout << "Введите категорию прав (например, B или AM): ";
            getline(cin, cat);

            Client* newClient = new Client(nextClientId++, name, age, balance);
            newClient->homeAddress.city = city;
            newClient->license.category = cat;
            clients.push_back(newClient);
            activeIndex = (int)clients.size() - 1;

            cout << "Клиент '" << newClient->name << "' добавлен (ID: "
                << newClient->clientId << ") и выбран активным!" << endl;
        }
        else if (ch == 3) {
            printClients(clients, activeIndex);
            int id = readInt("Введите ID клиента для выбора: ");
            bool found = false;
            for (size_t i = 0; i < clients.size(); i++) {
                if (clients[i]->clientId == id) {
                    activeIndex = (int)i;
                    cout << "Активный клиент изменен на: " << clients[i]->name << endl;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Клиент с таким ID не найден." << endl;
        }
        else if (ch == 4) {
            double sum = readDouble("Сумма пополнения (BYN): ");
            clients[activeIndex]->card.deposit(sum);
            cout << "Новый баланс: " << clients[activeIndex]->card.balance << " BYN" << endl;
        }
    }
}

void printCatalog(const RentalBranch& branch) {
    cout << "\n--- КАТАЛОГ: " << branch.branchName << " ---" << endl;
    for (size_t i = 0; i < branch.items.size(); i++) {
        RentalItem* it = branch.items[i];
        cout << "ID: " << it->itemId
            << " | " << it->title
            << " | " << it->getCategory()
            << " | " << it->calculateRate() << " BYN/сут."
            << " | Износ: " << it->wearPercent << "%"
            << " | " << (it->isAvailable ? "[Свободен]" : "[В аренде]") << endl;
    }
}

void menuRental(RentalBranch& branch, Client* activeClient, RentalAgent& agent,
    TariffPlan& tariff, InsurancePolicy& ins, SeasonalPromo& promo,
    BlacklistRegistry& bl, PremiumRentalCar& vipCar,
    vector<RentalContract>& contracts, int& nextContractId) {
    int ch = -1;
    while (ch != 0) {
        cout << "\n--- РАЗДЕЛ: ПРОКАТ И ДОГОВОРЫ ---" << endl;
        cout << "1. Показать каталог предметов" << endl;
        cout << "2. Оформить аренду на активного клиента" << endl;
        cout << "3. Показать договоры и вернуть предмет" << endl;
        cout << "4. Заказ VIP-автомобиля с водителем" << endl;
        cout << "0. Назад в главное меню" << endl;
        ch = readInt("Выбор: ");

        if (ch == 1) {
            printCatalog(branch);
        }
        else if (ch == 2) {
            if (!branch.isClientAllowed(*activeClient, bl)) {
                if (bl.isBanned(activeClient->clientId)) {
                    throw BlacklistedClientException(activeClient->clientId);
                }
                throw InvalidClientAgeException(activeClient->age);
            }

            printCatalog(branch);
            int itemId = readInt("Введите ID предмета: ");
            RentalItem* item = branch.findItemById(itemId);
            if (item == nullptr) {
                cout << "Предмет с таким ID не найден." << endl;
                continue;
            }

            int days = readInt("На сколько дней (1 - 30): ");
            if (!tariff.isDaysAllowed(days)) {
                throw InvalidTariffException(tariff.name);
            }

            RentalContract rc(nextContractId++, activeClient, item, tariff, days);
            Invoice inv(rc.contractId, rc, ins);
            cout << "Аренда: " << inv.rentCost << " BYN | Страховка: " << inv.insuranceCost << " BYN" << endl;

            // Применение промокода прямо при оформлении заказа
            string code;
            cout << "Введите промокод для скидки (Enter - пропустить, например WINTER26): ";
            getline(cin, code);
            if (!code.empty()) {
                if (promo.canUseByClient(*activeClient) && promo.isApplicable(inv.rentCost)) {
                    double discount = promo.calculateDiscount(inv.rentCost);
                    inv.rentCost = promo.applyPromoCode(code, inv.rentCost);
                    cout << "Промокод применен! Скидка: " << discount << " BYN" << endl;
                }
                else {
                    cout << "Промокод неприменим к данному заказу." << endl;
                }
            }

            cout << "Итого к оплате: " << inv.getTotalSum() << " BYN" << endl;

            if (!activeClient->card.canPay(inv.getTotalSum())) {
                throw InsufficientFundsException(inv.getTotalSum());
            }

            rc.startContract(agent);
            inv.payWithCard(activeClient->card);
            activeClient->bonus.addPoints(inv.getTotalSum());
            branch.registerInvoicePayment(inv);
            contracts.push_back(rc);

            cout << "Договор #" << rc.contractId << " оформлен! Остаток на карте: "
                << activeClient->card.balance << " BYN" << endl;
        }
        else if (ch == 3) {
            if (contracts.empty()) {
                cout << "Договоров пока нет." << endl;
                continue;
            }
            for (size_t i = 0; i < contracts.size(); i++) {
                cout << "Договор #" << contracts[i].contractId
                    << " | Клиент: " << contracts[i].client->name
                    << " | Предмет: " << contracts[i].item->title
                    << " | Статус: " << (contracts[i].isActive ? "Активен" : "Закрыт") << endl;
            }
            int cId = readInt("Введите номер договора для закрытия (0 - отмена): ");
            if (cId == 0) continue;

            bool found = false;
            for (size_t i = 0; i < contracts.size(); i++) {
                if (contracts[i].contractId == cId) {
                    double wear = readDouble("Добавленный износ (%): ");
                    contracts[i].closeContract(wear);
                    contracts[i].client->finishRental();
                    cout << "Договор #" << cId << " успешно закрыт!" << endl;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Договор не найден." << endl;
        }
        else if (ch == 4) {
            if (!branch.isClientAllowed(*activeClient, bl)) {
                if (bl.isBanned(activeClient->clientId)) {
                    throw BlacklistedClientException(activeClient->clientId);
                }
                throw InvalidClientAgeException(activeClient->age);
            }

            cout << "\n--- VIP-ПРОКАТ ---" << endl;
            cout << vipCar.getStatus() << endl;
            cout << "GPS-мониторинг: " << (vipCar.hasSignal() ? "Активен" : "Нет сигнала")
                << " | Тариф: " << vipCar.vipDailyRate << " BYN/сут." << endl;

            int days = readInt("На сколько дней нужен VIP-автомобиль (0 - отмена): ");
            if (days <= 0) continue;

            int drv = readInt("Нужен личный водитель (+100 BYN/сут.)? (1 - Да, 0 - Нет): ");
            double total = vipCar.calculateVipTrip(days, drv == 1);
            cout << "Стоимость VIP-аренды: " << total << " BYN" << endl;

            int confirm = readInt("Оплатить с карты активного клиента? (1 - Да, 0 - Отмена): ");
            if (confirm == 1) {
                activeClient->pay(total);
                branch.totalRevenue += total;
                agent.registerContract();
                vipCar.pingCar(0.01, 0.01);
                cout << "VIP-автомобиль успешно забронирован! Остаток на карте: "
                    << activeClient->card.balance << " BYN" << endl;
            }
        }
    }
}

void menuService(RentalBranch& branch, BranchManager& manager, RentalAgent& agent,
    Mechanic& mechanic, BlacklistRegistry& bl, Client* activeClient) {
    int ch = -1;
    while (ch != 0) {
        cout << "\n--- РАЗДЕЛ: СЕРВИС И ФИЛИАЛ ---" << endl;
        cout << "1. Отправить предмет механику на ТО (сброс износа)" << endl;
        cout << "2. Черный список клиентов" << endl;
        cout << "3. Отчет по филиалу и зарплатам сотрудников" << endl;
        cout << "0. Назад в главное меню" << endl;
        ch = readInt("Выбор: ");

        if (ch == 1) {
            printCatalog(branch);
            int id = readInt("Введите ID предмета для ремонта: ");
            RentalItem* item = branch.findItemById(id);
            if (item != nullptr) {
                MaintenanceTicket ticket(1, *item, "Плановое ТО");
                ticket.repairItem(mechanic, *item);
                manager.assignMechanic(mechanic);
                cout << "Предмет '" << item->title << "' обслужен. Износ: " << item->wearPercent << "%" << endl;
            }
            else {
                cout << "Предмет не найден." << endl;
            }
        }
        else if (ch == 2) {
            cout << "Записей в журнале безопасности: " << bl.getLogsCount()
                << " | Последняя: " << bl.getLastMessage() << endl;
            int sub = readInt("1 - Заблокировать активного клиента, 2 - Очистить список, 0 - Отмена: ");
            if (sub == 1) {
                bl.banClient(*activeClient, "Нарушение условий проката");
                cout << "Клиент " << activeClient->name << " внесен в черный список." << endl;
            }
            else if (sub == 2) {
                bl.clearBlacklist();
                cout << "Черный список очищен." << endl;
            }
        }
        else if (ch == 3) {
            cout << "\nФилиал: " << branch.branchName << " (" << branch.address.getFullAddress() << ")" << endl;
            cout << "Свободно предметов: " << branch.getAvailableCount() << " / " << branch.items.size() << endl;
            cout << "Выручка: " << branch.totalRevenue << " BYN" << endl;
            cout << manager.getRole() << " | ЗП: " << manager.calculateSalary() << " BYN" << endl;
            cout << agent.getRole() << " | Договоров: " << agent.signedContracts << " | ЗП: " << agent.calculateSalary() << " BYN" << endl;
            cout << mechanic.getRole() << " | Ремонтов: " << mechanic.repairedCount << " | ЗП: " << mechanic.calculateSalary() << " BYN" << endl;
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    Address branchAddr("Минск", "Независимости", 58);
    BranchManager manager(1, "Орлов И.В.");
    RentalAgent agent(2, "Алексеев Д.С.");
    Mechanic mechanic(3, "Громов П.А.", 5);
    RentalBranch branch(1, "Центральный прокат", branchAddr, &manager);

    PassengerCar car(101, "VW Polo", 75.0, "1234 AB-7", true);
    ElectricScooter scooter(102, "Xiaomi Pro", 25.0, 90);
    Bicycle bike(103, "GT Avalanche", 20.0);
    SkiSet skis(104, "Лыжи Atomic", 30.0, 175, 42);
    CampingTent tent(105, "Палатка Tramp", 18.0, 4);
    PowerTool drill(106, "Перфоратор Bosch", 22.0, 1500);
    PremiumRentalCar vipCar("SN-LUX-777", "Mercedes-Benz S-Class", 350.0);

    branch.addItem(&car);
    branch.addItem(&scooter);
    branch.addItem(&bike);
    branch.addItem(&skis);
    branch.addItem(&tent);
    branch.addItem(&drill);

    vector<Client*> clients;
    int nextClientId = 1;
    clients.push_back(new Client(nextClientId++, "Иванов Иван", 22, 800.0));
    clients.push_back(new Client(nextClientId++, "Смирнова Анна", 27, 1200.0));
    int activeClientIdx = 0;

    TariffPlan tariff("Стандарт", 1, 30, 0.85);
    InsurancePolicy insurance("POL-2026", 3000.0, 6.0);
    SeasonalPromo promo("WINTER26", 20.0);
    BlacklistRegistry blacklist(2);

    vector<RentalContract> contracts;
    int nextContractId = 1001;

    int choice = -1;
    while (choice != 0) {
        Client* cur = clients[activeClientIdx];
        cout << "\n=======================================================" << endl;
        cout << "  СИСТЕМА ПРОКАТА | Активный клиент: " << cur->name
            << " (ID: " << cur->clientId << ", Баланс: " << cur->card.balance << " BYN)" << endl;
        cout << "=======================================================" << endl;
        cout << "1. Клиенты (список, добавить нового, сменить, пополнить)" << endl;
        cout << "2. Прокат и каталог (аренда, возврат, VIP-авто, договоры)" << endl;
        cout << "3. Сервис и филиал (ремонт, черный список, отчеты)" << endl;
        cout << "0. Выход" << endl;

        choice = readInt("Выберите раздел: ");

        try {
            switch (choice) {
            case 1:
                menuClients(clients, activeClientIdx, nextClientId);
                break;
            case 2:
                menuRental(branch, cur, agent, tariff, insurance, promo, blacklist, vipCar, contracts, nextContractId);
                break;
            case 3:
                menuService(branch, manager, agent, mechanic, blacklist, cur);
                break;
            case 0:
                cout << "Выход из программы." << endl;
                break;
            default:
                cout << "Нет такого раздела." << endl;
            }
        }
        catch (const RentalException& ex) {
            cout << "\n[ОШИБКА ПРОКАТА, код " << ex.errorCode << "]: " << ex.what() << endl;
        }
        catch (const exception& ex) {
            cout << "\n[ОШИБКА]: " << ex.what() << endl;
        }
    }

    for (size_t i = 0; i < clients.size(); i++) {
        delete clients[i];
    }

    return 0;
}