# 🎟️ Booking Service

**Booking Service** — это высокопроизводительный, многопоточный бэкенд-сервис бронирования мест (для коворкингов, кинотеатров и площадок), разработанный на C++ с использованием современных стандартов и асинхронного сетевого стека.

---

### Технологический стек

<p align="left">
  <img src="https://img.shields.io/badge/C%2B%2B-20-blue?style=for-the-badge&logo=c%2B%2B" alt="C++20" />
  <img src="https://img.shields.io/badge/Boost.Asio-1.82-red?style=for-the-badge&logo=boost" alt="Boost.Asio" />
  <img src="https://img.shields.io/badge/Boost.Beast-HTTP-orange?style=for-the-badge&logo=boost" alt="Boost.Beast" />
  <img src="https://img.shields.io/badge/PostgreSQL-15-blue?style=for-the-badge&logo=postgresql" alt="PostgreSQL" />
  <img src="https://img.shields.io/badge/Docker-Compose-blue?style=for-the-badge&logo=docker" alt="Docker" />
  <img src="https://img.shields.io/badge/CMake-3.20+-green?style=for-the-badge&logo=cmake" alt="CMake" />
</p>

---

## Ключевые особенности

* **Асинхронный сетевой стек (Boost.Asio & Beast):** Обработка сетевых HTTP-запросов без блокировки основного потока.
* **Пул потоков (Thread Pool):** Фоновые воркеры параллельно обрабатывают входящие запросы клиентов, обеспечивая высокую пропускную способность.
* **Пул соединений с БД (Connection Pool):** Безопасная утилизация и распределение дескрипторов соединений к PostgreSQL между потоками.
* **Предотвращение Double-Booking:** Реализована строгая транзакционность на уровне СУБД с использованием пессимистической блокировки строк (`SELECT ... FOR UPDATE`).
* **Многоэтапный Docker-сборщик:** Контейнеризация приложения с использованием *multi-stage builds*, минимизирующая размер финального образа.

---

## Архитектура приложения

Сервис спроектирован по канонам трехслойной архитектуры (*Three-Tier Architecture*), что обеспечивает слабую связанность компонентов и простоту масштабирования:



1. **Network Layer (`HttpServer`)** — принимает входящие TCP/HTTP соединения, парсит JSON/URL-encoded тела запросов с помощью Boost.Beast и передает задачи в пул потоков.
2. **Business Logic Layer (`BookingManager`)** — обрабатывает бизнес-правила (проверка лимитов пользователей, валидация параметров).
3. **Database Layer (`SeatRepository` & `DbPool`)** — абстрагирует работу со схемой данных, управляет жизненным циклом соединений и выполняет защищенные транзакции.

---

## Структура проекта

```text
booking-service/
├── src/
│   ├── database/        # Слой данных (Пул соединений, Репозитории)
│   │   ├── DbPool.hpp / .cpp
│   │   └── SeatRepository.hpp / .cpp
│   ├── logic/           # Бизнес-логика (Менеджер бронирования)
│   │   └── BookingManager.hpp / .cpp
│   ├── network/         # Сетевой слой (Сервер, Пул потоков-воркеров)
│   │   └── HttpServer.hpp / .cpp
│   └── main.cpp         # Точка входа и инициализации системы
├── CMakeLists.txt       # Конфигурация сборки CMake
├── Dockerfile           # Инструкция сборки легковесного Docker-контейнера
├── docker-compose.yml   # Оркестрация сервиса бронирования и СУБД
├── init.sql             # Автоматическая инициализация схемы данных и прав
└── README.md            # Документация проекта