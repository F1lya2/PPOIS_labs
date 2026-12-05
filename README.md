# Лабораторная работа №1: Машины Поста и Тьюринга

## О проекте
Данный проект реализует абстрактные машины Поста и Тьюринга на языке C++ (стандарт C++17).
Программа поддерживает загрузку начального состояния ленты и правил из файла, пошаговое выполнение, режим логирования, а также интерактивное меню для управления.
В проекте настроены юнит-тесты (Catch2), генерация документации (Doxygen), подсчет покрытия кода (lcov) и CI/CD (GitHub Actions).

## Структура проекта
- `lab1/app/` — исходный код интерактивного меню (`main.cpp`).
- `lab1/include/` — заголовочные файлы классов (`Post.h`, `Turing.h`).
- `lab1/src/` — реализация логики машин (`Post.cpp`, `Turing.cpp`).
- `lab1/tests/` — юнит-тесты и тестовые файлы для запуска.


## Сборка проекта
Выполните следующие команды из папки `lab1`:
- `cmake -S . -B build`
- `cmake --build build`

- `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON`
- `cmake --build build --target coverage`

## Запуск проекта
- `./build/lab1_app tests/test_post.txt -log`
- `./build/lab1_app tests/test_turing.txt -log`

## Запуск проекта из любой точки
- `./lab1_app /home/f1lya2/PPOIS/PPOIS_labs/lab1/tests/test_post.txt -log`

## Запуск тестов
- `./build/lab1_tests`

## Проверка покрытия кода (локально)

- `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON`
- `cmake --build build`

- `./build/lab1_tests`

- `cd build`


## Генерация документации
- `doxygen Doxyfile`
- `xdg-open docs/html/index.html`

## Принятие файла исполняемым
- `chmod +x lab1_app`

# Lab 2 – Theater

This C++17 project models a theater venue, its troupe, and the process of staging a performance. It covers schedules, casting, rehearsals, costumes, props, stage equipment, ticket sales, refunds, and admissions.

## Build and run

From the directory containing the extracted `lab2` folder, run:

```sh
cmake -S lab2 -B lab2/build
cmake --build lab2/build --parallel 2
./lab2/build/theater
ctest --test-dir lab2/build --output-on-failure
```

These commands require CMake 3.20 or later and a compiler with C++17 support. For a multi-configuration generator, pass `--config Debug` to the build command and `-C Debug` to CTest. The project registers each of its **24** test cases by name. Use `ctest --test-dir lab2/build -N` to list them or add `-R '^testCli'` to run only the console tests. On Linux, `./lab2/build/theater_tests` also runs all cases directly.

The [GitHub Actions workflow](../.github/workflows/lab2.yml) compiles with `-DENABLE_COVERAGE=ON`, runs CTest, and uses LCOV to check executable lines in `src/` and `app/TheaterCli.cpp`. The required coverage is **strictly greater than 90%**. A local run with GCC 14.2 measured **99.10% (1,537 of 1,551 executable lines)**. The workflow also runs Cppcheck and Doxygen, then packages and smoke-tests the Linux executable. A tag matching `lab2-v*` triggers release publication.

## Doxygen API reference

Install Doxygen and run these commands from the directory containing `lab2/`:

```sh
cd lab2
mkdir -p build
doxygen doxyfile
```

Open `lab2/build/docs/html/index.html` in a browser. The Topics tab groups the classes by area. Documentation comments live in the corresponding `.h` files. The generated reference includes header and source listings and works without Graphviz.

## Console commands

Use `help` to see the syntax. Enclose names with spaces in double quotes. A fresh session starts on 15 January 2027 with a showing of Hamlet at 18:00, six seats, three actors and a customer balance of 120 BYN. Commands change the current session, which stays in memory until exit.

| Area | Commands |
|---|---|
| Repertoire and scheduling | `program`, `schedule`, `start`, `finish`, `cancel` |
| Tickets and box office | `seats`, `buy`, `refund`, `admit`, `balance` |
| Actors and casting | `actors`, `actor`, `cast`, `assign`, `unavailable`, `available` |
| Costumes and props | `wardrobe`, `costume-add`, `costume-select`, `costume-damage`, `costume-repair`, `props`, `prop-add`, `prop-move`, `prop-use` |
| Rehearsals | `rehearsals`, `rehearsal-add`, `rehearsal-invite`, `rehearsal-finish` |
| Venue and equipment | `staff`, `theater`, `equipment`, `evacuate`, `reset` |
| Reports and help | `report`, `rehearsal-report`, `help`, `quit` |

### Demonstration session

```text
program
cast
unavailable A1 16 1 2027
schedule 16 1 2027 19 30
available A1 16 1 2027
schedule 16 1 2027 19 30
costume-add Hamlet M
costume-select A1 Hamlet
prop-move Lantern Stage
prop-use "The ghost" Stage
rehearsal-add "The ghost" 15 1 2027 16 0
rehearsal-invite 1 A1
rehearsal-finish 1
rehearsal-report
buy 1 1 1 STAGE
start 1
admit 1
report 1
finish 1
quit
```

The first scheduling attempt fails because A1 is unavailable on 16 January. The next attempt creates showing #2 after A1 becomes available. Moving the lantern makes the ghost scene ready at the stage, and finishing its rehearsal leaves 45 minutes in the rehearsal plan. The promo code reduces the ticket price to 20 BYN. The report after admission shows one sale and one attendee.

`app/main.cpp` starts the console. `app/TheaterCli.cpp` parses commands and delegates to the model in `include/` and `src/`. The model checks dates and actor availability, applies ticket rules, and tracks the state of the venue.

## Assignment requirements

| Item | Minimum | Implemented |
|---|---:|---:|
| Domain classes | 50 | 50 |
| Fields | 150 | 176 instance fields |
| Domain behaviors | 100 | 142 listed below |
| Associations | 30 | 109 distinct pairs through fields or parameters |
| Custom exceptions | 12 | 12 specialized exceptions plus the base exception |

The class tables show 54 directed field associations. The assignment total counts each unordered pair once
and includes associations introduced by method parameters. Inherited instance fields count once in their declaring class.
Static constants are marked separately.

[Assignment](https://github.com/alix-zzh/ppois-course/blob/master/ru/lab2.md) · [Course checklist](https://github.com/alix-zzh/ppois-course/blob/master/ru/checklist.md)

## Classes, fields, methods, and associations

### Core types and people

| Class | Fields | Declared methods | Field associations |
|---|---|---|---|
| `Address` | 3: `city`, `street`, `building` | `Address`, `getCity`, `getStreet`, `getBuilding`, `getFullAddress`, `isInCity`, `isComplete` | — |
| `AgeRestriction` | 2: `minAge`, `reason` | `AgeRestriction`, `getMinAge`, `isAllowed`, `requireAge` | — |
| `ContactInfo` | 2: `phone`, `email` | `ContactInfo`, `getPhone`, `getEmail`, `hasValidEmail`, `hasValidPhone`, `canBeContacted` | — |
| `Date` | 3: `day`, `month`, `year` | `Date`, `getDay`, `getMonth`, `getYear`, `operator<`, `toString`, `operator==`, `isLeapYear`, `daysInMonth`, `yearsUntil` | — |
| `Employee` ← `Person` | 3: `salary`, `hireDate`, `position` | `Employee`, `getSalary`, `getHireDate`, `getPosition`, `applyBonus`, `earningsForMonths`, `completedYearsOfService` | `Date`, `Money` |
| `Genre` | 2: `title`, `description` | `Genre`, `getTitle`, `getDescription`, `matchesQuery` | — |
| `Money` | 2: `minorUnits`, `currency` | `requireSameCurrency`, `Money`, `getAmount`, `getCurrency`, `operator+`, `operator-`, `operator==`, `operator<<`, `scaled`, `covers` | — |
| `Name` | 3: `firstName`, `lastName`, `middleName` | `Name`, `getFirstName`, `getLastName`, `getMiddleName`, `getFullName`, `matchesFamilyName` | — |
| `Person` | 3: `name`, `birthDate`, `contact` | `Person`, `~Person`, `getName`, `getBirthDate`, `getContact`, `getAge`, `ageOn` | `ContactInfo`, `Date`, `Name` |
| `Spectator` ← `Person` | 2: `loyaltyPoints`, `isRegular` | `updateLoyaltyStatus`, `Spectator`, `getLoyaltyPoints`, `getIsRegular`, `addLoyaltyPoints`, `redeemLoyaltyPoints` | — |

### Venue and stage infrastructure

| Class | Fields | Declared methods | Field associations |
|---|---|---|---|
| `Costume` | 3: `characterName`, `size`, `isDamaged` | `Costume`, `markAsDamaged`, `repair`, `getIsDamage`, `getCharacterName`, `fits`, `canDressCharacter`, `getSize` | — |
| `Hall` | 3: `name`, `seats`, `capacity` | `requireSeat`, `Hall`, `getName`, `getCapacity`, `getSeats`, `addSeat`, `findAvailableSeat`, `findSeat`, `countSeatsInCategory`, `availableSeatCount`, `reserveSeat`, `releaseSeat` | `Seat` |
| `LightningSystem` | 3: `intensity`, `color`, `isOn` · static: `maximumIntensity` | `LightningSystem`, `turnOn`, `turnOff`, `setIntensity`, `setColor`, `getIsOn`, `getIntensity`, `blackout`, `isReadyForShow` | — |
| `MakeupRoom` | 3: `roomNumber`, `capacity`, `isOccupied` | `MakeupRoom`, `occupy`, `free`, `getIsOccupied`, `getRoomNumber`, `canAccommodate`, `reserveFor` | — |
| `Prop` | 3: `name`, `material`, `currentLocation` | `Prop`, `getName`, `movetTo`, `getInfo`, `moveTo`, `isAt`, `returnToStorage` | — |
| `Scenery` | 3: `description`, `weight`, `sceneName` | `Scenery`, `setScene`, `getWeight`, `getSceneName`, `canBeHandledBy`, `isSetFor` | — |
| `Seat` | 4: `row`, `number`, `category`, `isBooked` | `Seat`, `getRow`, `getNumber`, `getCategory`, `getIsBooked`, `book`, `free`, `matchesPosition` | — |
| `SoundSystem` | 3: `volume`, `microphoneCount`, `isOn` · static: `maximumVolume` | `SoundSystem`, `turnOn`, `turnOff`, `setVolume`, `addMicrophones`, `getVolume`, `canSupport`, `mute`, `getIsOn` | — |
| `Stage` | 4: `width`, `depth`, `hasCurtain`, `isCurtainOpen` | `Stage`, `openCurtain`, `closeCurtain`, `getIsCurtainOpen`, `getArea`, `canFit` | — |
| `Theater` | 9: `name`, `address`, `halls`, `staff`, `stage`, `lighting`, `sound`, `dailyExpenses`, `evacuating` | `Theater`, `addHall`, `hireEmployee`, `fireEmployeesByPosition`, `prepareForShow`, `shutdownAfterShow`, `hasHallWithCapacity`, `getTotalCapacity`, `addExpense`, `getDailyExpenses`, `triggerEmergencyEvacuation`, `resetAfterEvacuation`, `findHall`, `payrollForMonths`, `getName`, `getAddress`, `getStaff`, `getLighting`, `getSound`, `isEvacuating` | `Address`, `Employee`, `Hall`, `LightningSystem`, `SoundSystem`, `Stage` |

### Productions, cast, and rehearsals

| Class | Fields | Declared methods | Field associations |
|---|---|---|---|
| `Actor` | 4: `performerId`, `employee`, `unavailableDates`, `costumeSize` | `Actor`, `getId`, `getEmployee`, `displayName`, `isAvailable`, `markUnavailable`, `restoreAvailability`, `canWear`, `getCostumeSize` | `Date`, `Employee` |
| `Cast` | 3: `productionTitle`, `castingDate`, `assignments` | `Cast`, `assign`, `unassign`, `actorFor`, `isReadyOn`, `getAssignments`, `updateActor` | `Actor`, `Date` |
| `Director` | 3: `employee`, `specialty`, `accreditedRehearsals` | `Director`, `isQualifiedFor`, `assignActor`, `review`, `getAccreditedRehearsals` | `Employee`, `Genre` |
| `Production` | 6: `title`, `genre`, `ageRestriction`, `script`, `cast`, `published` | `Production`, `getTitle`, `isPublished`, `publish`, `requiredMinutes`, `isReadyOn`, `admit`, `matches`, `getCast`, `getScript` | `AgeRestriction`, `Cast`, `Genre`, `Script` |
| `Rehearsal` | 4: `sceneTitle`, `slot`, `participants`, `finished` | `Rehearsal`, `getSlot`, `getSceneTitle`, `invite`, `finish`, `creditedMinutes`, `getParticipants` | `Actor`, `TimeSlot` |
| `RehearsalPlan` | 3: `production`, `targetMinutes`, `rehearsals` | `RehearsalPlan`, `add`, `remainingMinutes`, `completeOn`, `getRehearsals`, `at` | `Rehearsal` |
| `Role` | 3: `name`, `description`, `minimumActorAge` | `Role`, `getName`, `accepts`, `matchesDescription` | — |
| `Scene` | 4: `title`, `durationMinutes`, `requiredMicrophones`, `requiredPropNames` | `Scene`, `getTitle`, `getDuration`, `requireProp`, `canBeHeardThrough`, `hasPropsAt`, `getRequiredPropNames` | — |
| `Script` | 4: `author`, `scenes`, `intermissionMinutes`, `intermissions` | `Script`, `getAuthor`, `appendScene`, `runningTime`, `containsScene`, `hasScenes`, `findScene`, `getScenes` | `Name`, `Scene` |
| `Understudy` | 4: `understudy`, `role`, `requiredMinutes`, `trainedMinutes` | `Understudy`, `creditTraining`, `remainingTraining`, `canReplaceOn` | `Actor`, `Role` |

### Scheduling and repertoire

| Class | Fields | Declared methods | Field associations |
|---|---|---|---|
| `Performance` | 8: `id`, `production`, `hall`, `slot`, `basePrice`, `started`, `finished`, `cancellation` | `reserveSeat`, `releaseSeat`, `Performance` (3 overloads), `operator=` (2 overloads), `getId`, `canCancel`, `getHall`, `getSlot`, `getBasePrice`, `getTitle`, `isCancelled`, `conflictsWith`, `ensureSelling`, `checkAudience`, `cancel`, `start`, `finish`, `isRunning`, `ensureRefundable` | `Hall`, `Money`, `Production`, `TimeSlot` |
| `Repertoire` | 3: `venue`, `productions`, `capacity` | `Repertoire`, `add`, `retire`, `search` | `Production` |
| `Schedule` | 3: `venueName`, `showings`, `nextId` | `conflictingWith`, `Schedule` (2 overloads), `operator=`, `add`, `find`, `agenda`, `cancelOn` | `Performance` |
| `Season` | 4: `title`, `opensOn`, `closesOn`, `targetShowCount` | `Season`, `covers`, `countShowings`, `meetsTarget` | `Date` |
| `TimeSlot` | 3: `date`, `startMinute`, `durationMinutes` | `TimeSlot`, `getDate`, `getStartMinute`, `getDuration`, `endMinute`, `overlaps`, `contains`, `startsBefore` | `Date` |
| `TourStop` | 4: `venueAddress`, `guestHall`, `date`, `travelCost` | `TourStop`, `accepts`, `travelCostPerViewer` | `Address`, `Date`, `Hall` |

### Backstage operations and reporting

| Class | Fields | Declared methods | Field associations |
|---|---|---|---|
| `AttendanceReport` | 3: `performanceId`, `seatCount`, `admissions` | `AttendanceReport`, `getAdmissions`, `refresh`, `occupancyPercent`, `emptySeats` | — |
| `LightCue` | 4: `sceneName`, `triggerMinute`, `intensity`, `color` | `LightCue`, `isDue`, `applyTo` | — |
| `PropInventory` | 3: `storageName`, `shelfLimit`, `props` | `find`, `PropInventory`, `registerProp`, `dispatch`, `receive`, `countInStorage`, `isAt`, `getProps`, `move` | `Prop` |
| `Shift` | 4: `slot`, `requiredPosition`, `targetStaff`, `workers` | `Shift`, `assign`, `shortage`, `canOpenAt` | `Employee`, `TimeSlot` |
| `SoundCue` | 3: `sceneName`, `triggerMinute`, `volume` | `SoundCue`, `isDue`, `applyTo` | — |
| `StageSetup` | 4: `stage`, `crewSize`, `limitPerPerson`, `installed` | `StageSetup`, `install`, `weightFor`, `strike` | `Scenery`, `Stage` |
| `Wardrobe` | 3: `roomName`, `rackLimit`, `costumes` | `Wardrobe`, `store`, `selectFor`, `repairAll`, `getCostumes`, `damage` | `Costume` |

### Ticket sales and admissions

| Class | Fields | Declared methods | Field associations |
|---|---|---|---|
| `Booking` | 4: `performanceId`, `row`, `seatNumber`, `discount` | `Booking`, `getPerformanceId`, `getRow`, `getSeatNumber`, `priceFor`, `duplicates` | `Discount` |
| `BoxOffice` | 3: `schedule`, `tickets`, `nextTicketId` | `registerSale`, `mutableTicket`, `availableSeat`, `checkOwner`, `BoxOffice` (2 overloads), `getSchedule`, `operator=`, `sell`, `refund`, `admit`, `findTicket`, `getTickets` | `Schedule`, `Ticket` |
| `Discount` | 3: `code`, `percent`, `expiresOn` | `Discount`, `isValidOn`, `apply` | `Date` |
| `GroupBooking` | 3: `performanceId`, `minimumSize`, `requests` | `GroupBooking`, `add`, `hasMinimumSize`, `quote` | `Booking` |
| `SalesReport` | 3: `performanceId`, `revenue`, `soldTickets` | `SalesReport`, `getSoldTickets`, `getRevenue`, `refresh`, `averagePrice`, `marginAfter` | `Money` |
| `Ticket` | 7: `id`, `performanceId`, `row`, `seatNumber`, `price`, `customerId`, `checkedIn` | `checkIn`, `Ticket`, `getId`, `getPerformanceId`, `getRow`, `getSeatNumber`, `getPrice`, `isCheckedIn`, `belongsTo`, `matchesSeat` | `Money` |
| `Wallet` | 3: `ownerId`, `balance`, `transactions` | `Wallet`, `getOwnerId`, `getBalance`, `pay`, `credit`, `netSpent` | `Money` |

## Domain behaviors

The count covers rule checks, calculations, lookups, reports, and state changes. Constructors, destructors,
trivial accessors, formatting, and simple forwarding are excluded.

- `Actor` (4) — `isAvailable`, `markUnavailable`, `restoreAvailability`, `canWear`.
- `Address` (2) — `isInCity`, `isComplete`.
- `AgeRestriction` (1) — `requireAge`.
- `AttendanceReport` (3) — `refresh`, `occupancyPercent`, `emptySeats`.
- `Booking` (1) — `duplicates`.
- `BoxOffice` (4) — `sell`, `refund`, `admit`, `findTicket`.
- `Cast` (5) — `assign`, `unassign`, `actorFor`, `isReadyOn`, `updateActor`.
- `ContactInfo` (3) — `hasValidEmail`, `hasValidPhone`, `canBeContacted`.
- `Costume` (1) — `canDressCharacter`.
- `Date` (3) — `isLeapYear`, `daysInMonth`, `yearsUntil`.
- `Director` (3) — `isQualifiedFor`, `assignActor`, `review`.
- `Discount` (2) — `isValidOn`, `apply`.
- `Employee` (3) — `applyBonus`, `earningsForMonths`, `completedYearsOfService`.
- `Genre` (1) — `matchesQuery`.
- `GroupBooking` (3) — `add`, `hasMinimumSize`, `quote`.
- `Hall` (6) — `addSeat`, `findAvailableSeat`, `findSeat`, `countSeatsInCategory`, `availableSeatCount`, `reserveSeat`.
- `LightCue` (1) — `applyTo`.
- `LightningSystem` (1) — `isReadyForShow`.
- `MakeupRoom` (1) — `reserveFor`.
- `Money` (4) — `operator+`, `operator-`, `scaled`, `covers`.
- `Name` (1) — `matchesFamilyName`.
- `Performance` (6) — `conflictsWith`, `ensureSelling`, `cancel`, `start`, `finish`, `ensureRefundable`.
- `Person` (1) — `ageOn`.
- `Production` (4) — `publish`, `isReadyOn`, `admit`, `matches`.
- `Prop` (2) — `moveTo`, `isAt`.
- `PropInventory` (5) — `registerProp`, `dispatch`, `receive`, `countInStorage`, `isAt`.
- `Rehearsal` (3) — `invite`, `finish`, `creditedMinutes`.
- `RehearsalPlan` (3) — `add`, `remainingMinutes`, `at`.
- `Repertoire` (3) — `add`, `retire`, `search`.
- `Role` (1) — `accepts`.
- `SalesReport` (2) — `refresh`, `averagePrice`.
- `Scene` (3) — `requireProp`, `canBeHeardThrough`, `hasPropsAt`.
- `Scenery` (1) — `canBeHandledBy`.
- `Schedule` (4) — `add`, `find`, `agenda`, `cancelOn`.
- `Script` (4) — `appendScene`, `runningTime`, `containsScene`, `findScene`.
- `Season` (3) — `covers`, `countShowings`, `meetsTarget`.
- `Seat` (2) — `book`, `matchesPosition`.
- `Shift` (3) — `assign`, `shortage`, `canOpenAt`.
- `SoundCue` (1) — `applyTo`.
- `SoundSystem` (2) — `addMicrophones`, `canSupport`.
- `Spectator` (2) — `addLoyaltyPoints`, `redeemLoyaltyPoints`.
- `Stage` (2) — `getArea`, `canFit`.
- `StageSetup` (3) — `install`, `weightFor`, `strike`.
- `Theater` (12) — `addHall`, `hireEmployee`, `fireEmployeesByPosition`, `prepareForShow`, `shutdownAfterShow`, `hasHallWithCapacity`, `getTotalCapacity`, `addExpense`, `triggerEmergencyEvacuation`, `resetAfterEvacuation`, `findHall`, `payrollForMonths`.
- `Ticket` (2) — `belongsTo`, `matchesSeat`.
- `TimeSlot` (3) — `overlaps`, `contains`, `startsBefore`.
- `TourStop` (2) — `accepts`, `travelCostPerViewer`.
- `Understudy` (3) — `creditTraining`, `remainingTraining`, `canReplaceOn`.
- `Wallet` (3) — `pay`, `credit`, `netSpent`.
- `Wardrobe` (4) — `store`, `selectFor`, `repairAll`, `damage`.

## Custom exceptions

The exception classes are declared in `include/exceptions/`.

| Class | Condition |
|---|---|
| `TheaterException` | Base exception carrying a theater error message and optional context |
| `ActorUnavailableException` | An actor is unavailable for a scheduled date |
| `HallOvercrowdedException` | Seat allocation would exceed hall capacity |
| `InsufficientFundsException` | The customer has insufficient funds |
| `InvalidAgeException` | The spectator is younger than the minimum age |
| `InvalidDiscountException` | The promotional code or discount is invalid |
| `InvalidPerformanceStateException` | The performance state does not allow an operation |
| `PerformanceCancelledException` | An operation cannot proceed on a cancelled performance |
| `PropNotFoundException` | A requested prop is missing from inventory |
| `RoleAlreadyAssignedException` | A different actor already holds this role |
| `ScheduleConflictException` | Two scheduled events overlap |
| `SeatNotAvailableException` | The seat is missing or unavailable |
| `TicketNotFoundException` | The requested ticket does not exist |
