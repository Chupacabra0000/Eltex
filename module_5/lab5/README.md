# Модуль ядра Linux: обмен данными через Netlink

## 1. Цель работы

Разработать модуль ядра Linux, обеспечивающий двусторонний обмен сообщениями между Kernel Space и User Space с использованием механизма **Netlink Sockets**.

Модуль принимает сообщения от пользовательского приложения, обрабатывает их и отправляет ответ обратно отправителю.

**Среда разработки:**
- ОС: Ubuntu Linux
- Версия ядра: `6.8.0-155-generic`
- Архитектура: x86_64
- Язык программирования: C
- Механизм обмена: Netlink Sockets
- Протокол: `NETLINK_USER (31)`

## 2. Структура проекта

```text
lab5/
├── netlink_module.c  # Модуль ядра
├── user_app.c        # Пользовательское приложение
├── Makefile          # Сборка проекта
├── README.md         # Документация
└── .gitignore        # Исключение файлов сборки
```

## 3. Принцип работы

Обмен данными реализован по следующей схеме:

1. Модуль ядра создаёт Netlink socket с помощью `netlink_kernel_create()`.
2. Пользовательское приложение создаёт Netlink socket через `socket()`.
3. Приложение отправляет сообщение ядру с помощью `sendmsg()`.
4. Ядро принимает сообщение в callback-функции `netlink_receive()`.
5. Модуль формирует ответ и отправляет его через `nlmsg_unicast()`.
6. Пользовательское приложение получает ответ с помощью `recvmsg()`.

### Схема обмена

```text
       USER SPACE
    ┌─────────────────┐
    │    user_app.c   │
    │                 │
    │    sendmsg()    │
    └────────┬────────┘
             │
             │ Netlink
             ▼
       KERNEL SPACE
    ┌─────────────────┐
    │ netlink_module  │
    │                 │
    │ netlink_receive │
    │                 │
    │  Process data   │
    │                 │
    │  nlmsg_unicast  │
    └────────┬────────┘
             │
             │ Netlink response
             ▼
       USER SPACE
    ┌─────────────────┐
    │    user_app.c   │
    │                 │
    │    recvmsg()    │
    └─────────────────┘
```

## 4. Сборка проекта

Установка необходимых инструментов и заголовков текущего ядра:

```bash
apt update
apt install build-essential linux-headers-$(uname -r)
```

Переход в каталог проекта:

```bash
cd ~/Eltex/module_5/lab5
```

Сборка модуля ядра и пользовательского приложения:

```bash
make
```

В результате создаются:
- `netlink_module.ko` — загружаемый модуль ядра;
- `user_app` — пользовательское приложение.

### Результат сборки

![Сборка проекта](screenshots/01-make.png)

## 5. Загрузка модуля ядра

Загрузка модуля:

```bash
insmod netlink_module.ko
```

Проверка наличия загруженного модуля:

```bash
lsmod | grep netlink_module
```

Проверка сообщений ядра:

```bash
dmesg | tail -10
```

После успешной загрузки ожидается сообщение:

```text
netlink_module: initializing
netlink_module: Netlink socket created
```

### Результат загрузки модуля

![Загрузка модуля](screenshots/02-insmod.png)

## 6. Проверка обмена сообщениями

Запуск пользовательского приложения:

```bash
./user_app
```

Пример отправки сообщения:

```text
Connected to Netlink kernel module!
Enter a message (type exit to quit).

You: Hello from userspace
Sending to kernel: Hello from userspace
Kernel: Kernel received: Hello from userspace
```

Дополнительная проверка:

```text
You: Testing Netlink communication
Sending to kernel: Testing Netlink communication
Kernel: Kernel received: Testing Netlink communication
```

Приложение поддерживает отправку нескольких сообщений без повторного запуска.

Для завершения работы введите:

```text
exit
```

### Результат обмена сообщениями

![Обмен сообщениями между User Space и Kernel Space](screenshots/03-communication.png)

## 7. Проверка сообщений ядра

Для проверки получения и обработки сообщений модулем используется:

```bash
dmesg | tail -20
```

Пример ожидаемого вывода:

```text
netlink_module: received from PID 1234: Hello from userspace
netlink_module: response sent to PID 1234
netlink_module: received from PID 1234: Testing Netlink communication
netlink_module: response sent to PID 1234
```

PID процесса будет отличаться.

### Результат проверки dmesg

![Сообщения ядра](screenshots/04-dmesg.png)

## 8. Выгрузка модуля

Перед выгрузкой необходимо завершить пользовательское приложение командой `exit`.

Выгрузка модуля:

```bash
rmmod netlink_module
```

Проверка отсутствия модуля:

```bash
lsmod | grep netlink_module
```

Проверка сообщения о выгрузке:

```bash
dmesg | tail -10
```

Ожидаемое сообщение:

```text
netlink_module: module unloaded
```

### Результат выгрузки модуля

![Выгрузка модуля](screenshots/05-rmmod.png)

## 9. Очистка файлов сборки

Для удаления сгенерированных файлов:

```bash
make clean
```

Команда удаляет объектные файлы, промежуточные файлы сборки модуля и исполняемый файл `user_app`.

## 10. Основные используемые функции

| Функция | Назначение |
|---|---|
| `netlink_kernel_create()` | Создание Netlink socket в ядре |
| `netlink_kernel_release()` | Освобождение Netlink socket |
| `nlmsg_hdr()` | Получение заголовка Netlink-сообщения |
| `nlmsg_data()` | Получение полезной нагрузки сообщения |
| `nlmsg_new()` | Выделение буфера для Netlink-сообщения |
| `nlmsg_put()` | Формирование заголовка сообщения |
| `nlmsg_unicast()` | Отправка сообщения одному получателю |
| `socket()` | Создание сокета в userspace |
| `bind()` | Привязка сокета к локальному адресу |
| `sendmsg()` | Отправка сообщения |
| `recvmsg()` | Получение сообщения |

## 11. Вывод

В ходе работы был разработан и протестирован модуль ядра Linux для двустороннего обмена информацией с пользовательским приложением через Netlink Sockets.

Реализованы:
- Создание и освобождение Netlink socket.
- Приём сообщений от пользовательского процесса.
- Обработка полученных данных в Kernel Space.
- Отправка ответных сообщений в User Space.
- Проверка работы модуля с помощью `dmesg`.
- Загрузка и выгрузка модуля ядра.

В результате продемонстрирован обмен данными между Kernel Space и User Space без использования символьных устройств и файлового интерфейса `/dev`.