# Задание 4. Character Device Driver

## Описание

Разработан модуль ядра Linux, реализующий символьное устройство (Character Device) для обмена данными между kernel space и userspace.

**Версия ядра:** `6.8.0-155-generic`

## Структура проекта

```text
lab4/
├── char_device.c
├── user_app.c
└── Makefile
```

## Реализованные возможности

- Динамическое выделение major и minor номеров устройства (`alloc_chrdev_region`).
- Регистрация символьного устройства (`cdev_init`, `cdev_add`).
- Создание класса устройства и файла `/dev/simple_char`.
- Реализация операций:
  - `open()` — открытие устройства.
  - `release()` — закрытие устройства.
  - `read()` — передача данных из kernel space в userspace.
  - `write()` — передача данных из userspace в kernel space.
- Безопасное копирование данных с помощью `copy_to_user()` и `copy_from_user()`.
- Защита общего буфера от одновременного доступа с помощью mutex.
- Корректное освобождение ресурсов при выгрузке модуля.

## Компиляция

```bash
make
```
![alt text](images/make.png)

## Запуск и проверка

Загрузка модуля:

```bash
sudo insmod char_device.ko
```
![alt text](images/load.png)

Проверка загрузки и создания устройства:

```bash
lsmod | grep char_device
ls -l /dev/simple_char
```

Запуск userspace-приложения:

```bash
sudo ./user_app
```
![alt text](images/user_app.png)

Передача собственного сообщения:

```bash
sudo ./user_app "Hello from userspace!"
```

Просмотр сообщений ядра:

```bash
sudo dmesg | tail -20
```

Выгрузка модуля:

```bash
sudo rmmod char_device
```
![alt text](images/unload.png)

## Очистка

```bash
make clean
```

## Результат

Реализован и проверен обмен данными между пользовательским приложением и модулем ядра Linux через символьное устройство `/dev/simple_char` с использованием системных вызовов `read()` и `write()`.
