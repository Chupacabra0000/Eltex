# Управление индикаторами клавиатуры через ioctl и sysfs

## Описание

Модуль ядра Linux для управления индикаторами клавиатуры (Scroll Lock, Num Lock, Caps Lock) с использованием `ioctl` и `sysfs`.

Управление осуществляется с помощью двоичной маски. Для мигания используется таймер ядра (`timer_list`) с периодом 500 мс.

## Используемые технологии

- **ioctl (`KDSETLED`)** — управление индикаторами клавиатуры.
- **sysfs** — интерфейс управления из пользовательского пространства.
- **timer_list** — периодическое включение и выключение индикаторов.
- **kobject** — создание каталога в `/sys/kernel/`.

## Структура проекта

```text
keyboard_leds/
├── kbleds.c
└── Makefile
```

## Компиляция

Установка необходимых пакетов:

```bash
sudo apt install build-essential linux-headers-$(uname -r)
```

Сборка модуля:

```bash
make
```
![alt text](<images/make & modinfo.png>)
## Загрузка модуля

```bash
sudo insmod kbleds.ko
```

После загрузки создаётся sysfs-файл:

```text
/sys/kernel/kbleds/leds
```
![alt text](<images/loading and checking.png>)
## Управление индикаторами

Для управления используется двоичная маска:

| Значение | Индикаторы |
|---|---|
| 0 (`000`) | Мигание выключено |
| 1 (`001`) | Scroll Lock |
| 2 (`010`) | Num Lock |
| 3 (`011`) | Scroll Lock + Num Lock |
| 4 (`100`) | Caps Lock |
| 5 (`101`) | Scroll Lock + Caps Lock |
| 6 (`110`) | Num Lock + Caps Lock |
| 7 (`111`) | Все три индикатора |

Примеры:

```bash
echo 1 | sudo tee /sys/kernel/kbleds/leds
echo 2 | sudo tee /sys/kernel/kbleds/leds
echo 4 | sudo tee /sys/kernel/kbleds/leds
echo 7 | sudo tee /sys/kernel/kbleds/leds
```

Остановка мигания:

```bash
echo 0 | sudo tee /sys/kernel/kbleds/leds
```

Получение текущего значения:

```bash
cat /sys/kernel/kbleds/leds
```
![alt text](<images/changing led states.png>)
## Удаление модуля

```bash
sudo rmmod kbleds
```
![alt text](images/unloading.png)
## Принцип работы

1. При загрузке модуля создаётся каталог `/sys/kernel/kbleds/` и файл `leds`.
2. При записи значения в sysfs вызывается функция `leds_store()`.
3. Значение сохраняется как битовая маска.
4. Запускается таймер ядра.
5. Callback-функция таймера попеременно включает выбранные индикаторы через `KDSETLED` и выключает их.
6. При записи `0` мигание останавливается.
7. При выгрузке модуля таймер удаляется, а управление индикаторами возвращается системе.

**Примечание:** для работы необходима виртуальная консоль Linux с поддержкой `KDSETLED`. Работа через SSH или обычный графический терминал не гарантируется. Доступность внутренних символов `vc_cons` и `fg_console` зависит от конфигурации и экспорта символов конкретного ядра.