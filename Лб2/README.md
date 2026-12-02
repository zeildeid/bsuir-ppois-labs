# Лабораторная работа №2. Предметная область: «Прокат» (Rental System)

## Описание объектной модели

Проект реализует систему управления пунктом проката транспорта, спортивного инвентаря и электроинструмента. В иерархии классов применены открытое (`public`), защищённое (`protected`), закрытое (`private`), виртуальное и множественное наследование (ромбовидная иерархия `TrackableAsset` -> `GpsBeacon`, `InsuredObject` -> `PremiumRentalCar`), виртуальные методы и `using`-директивы для разрешения имён.

Формат строки: `Класс | число полей | число методов | связанные классы`.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| GPSCoord | 3 | 3 | — |
| Address | 4 | 3 | GPSCoord |
| Passport | 4 | 2 | — |
| DriverLicense | 4 | 3 | — |
| ContactInfo | 4 | 2 | — |
| BankCard | 4 | 3 | — |
| BonusAccount | 3 | 3 | — |
| Person | 4 | 2 | ContactInfo, Passport |
| Client | 6 | 5 | DriverLicense, BankCard, BonusAccount, Address |
| VIPClient | 3 | 4 | BankCard |
| CorporateClient | 4 | 3 | Address |
| AuditLogger | 3 | 4 | — |
| BlacklistRegistry | 3 | 3 | Client |
| Employee | 4 | 3 | — |
| RentalAgent | 3 | 3 | Client |
| Mechanic | 3 | 3 | — |
| BranchManager | 4 | 4 | RentalAgent, Address, Mechanic |
| TrackableAsset | 3 | 2 | — |
| GpsBeacon | 3 | 3 | GPSCoord |
| InsuredObject | 3 | 3 | — |
| PremiumRentalCar | 3 | 3 | — |
| RentalItem | 5 | 4 | — |
| Vehicle | 4 | 4 | — |
| PassengerCar | 4 | 3 | — |
| ElectricScooter | 3 | 3 | — |
| Bicycle | 3 | 2 | — |
| SportEquipment | 3 | 2 | — |
| SkiSet | 3 | 2 | — |
| CampingTent | 3 | 2 | — |
| PowerTool | 3 | 2 | — |
| TariffPlan | 4 | 3 | — |
| DiscountPolicy | 3 | 2 | — |
| SeasonalPromo | 3 | 3 | Client |
| InsurancePolicy | 3 | 3 | RentalItem |
| SecurityDeposit | 4 | 3 | BankCard, RentalItem |
| RentalContract | 6 | 3 | Client, RentalItem, TariffPlan, RentalAgent |
| Invoice | 4 | 2 | RentalContract, InsurancePolicy, BankCard |
| MaintenanceTicket | 4 | 2 | RentalItem, Mechanic |
| RentalBranch | 6 | 5 | Address, BranchManager, RentalItem, Invoice, Client, BlacklistRegistry |
| Exceptions (12 классов) | 12 | 12 | — |

### Исключения (12)

- `RentalException` (базовое исключение системы проката)
- `ItemNotAvailableException`
- `InvalidClientAgeException`
- `ExpiredLicenseException`
- `InsufficientFundsException`
- `BlacklistedClientException`
- `DepositFreezeException`
- `ContractClosedException`
- `OverdueReturnException`
- `CriticalDamageException`
- `InvalidTariffException`
- `PromoExpiredException`

### Итоговая статистика

| Показатель | Требование | Значение в проекте |
|---|---|---|
| Классы (всего) | >= 50 | 51 (39 предметных + 12 исключений) |
| Поля | >= 150 | 155 |
| Поведения (содержательные методы) | >= 100 | 126 |
| Ассоциации | >= 30 | 34 |
| Исключения | >= 12 | 12 |