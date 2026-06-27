# AeroPort — Система за управление на летище

Конзолно приложение на C++ за управление на летищен бизнес.  

---

## Описание

Системата симулира основните операции на летище и поддържа три потребителски роли:

- **Пътник** — преглежда полети и купува билети
- **Диспечер** — управлява въздушното движение и разпределя писти
- **Администратор** — управлява инфраструктурата, авиокомпаниите, самолетите и финансите

---

## Потребителски роли и команди

Всички потребители поддържат: `help`, `view-profile`, `logout`

### Пътник
`add-funds`, `list-flights`, `filter-flights`, `book-ticket`, `upgrade-ticket`, `add-baggage`, `cancel-ticket`, `my-tickets`

### Диспечер
`list-airspace`, `list-runways`, `assign-runway`, `delay-flight`, `free-runway`, `undo`

### Администратор
`build-runway`, `build-hangar`, `close-runway`, `set-weather`, `register-airline`, `buy-aircraft`, `clone-aircraft`, `send-to-hangar`, `schedule-flight`, `retrieve-from-hangar`, `cancel-flight`, `flight-revenue`, `list-fleet`, `airport-report`, `audit-airline`, `save`, `load`

---

## Типове самолети

| Тип | Мин. писта | Изисквания | Health спад | Летищна такса |
|---|---|---|---|---|
| PassengerPlane | 2000 м | — | 35% | 10% от билетите |
| CargoPlane | 3000 м | HeavyDuty | 45% | 15 EUR на тон |
| PrivateJet | 1000 м | VIP Terminal | 25% | 5000 EUR фиксирано |

---

## Типове билети

| Тип | Цена | Багаж | Възстановяване |
|---|---|---|---|
| Standard | Базова цена | 0 кг | Да (100%) |
| LastMinute | 50% отстъпка | 0 кг | Не |
| VIP | 200% от базова | 20 кг безплатно | Да (100%) |

---

## Запазване на състояние

Състоянието на приложението се сериализира бинарно във файл `aeroport_data.bin` при `save` и се възстановява при `load`.
