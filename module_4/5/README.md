# Лабораторная работа №5: Настройка RIP v2 и OSPF

Динамическая маршрутизация RIP v2 и OSPF (зоны 0, 1, 2) с редистрибуцией маршрутов между протоколами. Работа выполнена в GNS3 по схеме `schema-lab5`.

![Схема сети](Network.png)

## Что делается в работе

- **R4, R5, R1** используют RIP v2, авто-суммирование отключено.
- **R1, R2, R3** образуют OSPF Area 0. Они соединены через Layer2Switch-1, каждое соединение вынесено в отдельный VLAN (router-on-a-stick, 802.1Q).
- **Area 1** (R3, R8) полностью тупиковая: R8 получает из OSPF только маршрут по умолчанию.
- **Area 2** (R2, R3, R6, R7) соединена с магистралью через два ABR.
- **R1** является ASBR и выполняет редистрибуцию RIP ↔ OSPF.

Оборудование: R1–R8 (Cisco 3640), Layer2Switch-1 (IOSv), PC1–PC5 (VPCS).

## Адресация

Все сети имеют маску /24. Последний октет адреса маршрутизатора равен его номеру, адреса PC оканчиваются на `.10`.

| Сеть | Область | Устройства |
|---|---|---|
| 10.10.141.0 | RIP | R4 Fa0/0, PC1 |
| 10.10.152.0 | RIP | R5 Fa0/0, PC2 |
| 10.10.45.0 | RIP | R4 Fa1/0, R5 Fa1/0 |
| 10.10.15.0 | RIP | R5 Fa2/0, R1 Fa0/0 |
| 10.20.12.0 (VLAN 12) | Area 0 | R1 Fa1/0.12, R2 Fa0/0.12 |
| 10.20.13.0 (VLAN 13) | Area 0 | R1 Fa1/0.13, R3 Fa0/0.13 |
| 10.20.23.0 (VLAN 23) | Area 0 | R2 Fa0/0.23, R3 Fa0/0.23 |
| 10.30.26.0 | Area 2 | R2 Fa1/0, R6 Fa0/0 |
| 10.30.37.0 | Area 2 | R3 Fa1/0, R7 Fa0/0 |
| 10.30.67.0 | Area 2 | R6 Fa2/0, R7 Fa2/0 |
| 10.30.163.0 | Area 2 | R6 Fa1/0, PC3 |
| 10.30.174.0 | Area 2 | R7 Fa1/0, PC4 |
| 10.40.38.0 | Area 1 | R3 Fa2/0, R8 Fa0/0 |
| 10.40.185.0 | Area 1 | R8 Fa1/0, PC5 |

## Ключевые команды

```
! R1: редистрибуция
router ospf 1
 redistribute rip metric 100 subnets
router rip
 redistribute ospf 1 metric 3

! R3 (ABR зоны 1)
router ospf 1
 area 1 stub no-summary

! R8
router ospf 1
 area 1 stub
```

OSPF включается на интерфейсах командой `ip ospf 1 area <номер>`.

## Результаты

- Все PC доступны друг другу: 20 из 20 проверок `ping` успешны.
- В таблице R8 только две подключенные сети и `O*IA 0.0.0.0/0`.
- RIP v2: перехвачены Request и Response (UDP 520, 224.0.0.9).
- OSPF: перехвачены Hello, DB Description, LS Request, LS Update и LS Acknowledge.
- В Hello зоны 1 бит E равен 0, а R3 передает в зону межзональный маршрут только по умолчанию.

## Как получить файлы

```bash
git clone https://github.com/Chupacabra0000/Eltex.git
cd Eltex/module_4/5
```

## Где что находится

| Путь | Содержимое |
|---|---|
| [Отчет, PDF](<Лабораторная работа №5. RIP v2 и OSPF (1).pdf>) | Ход работы, команды настройки, результаты проверки |
| [Отчет, DOCX](<Лабораторная работа №5. RIP v2 и OSPF (1).docx>) | Редактируемая версия отчета |
| [Network.png](Network.png) | Схема сети с номерами портов |
| [Saved_configs/](Saved_configs) | Конфигурации `R1`–`R8`, `SW1` и вывод `show ip` для `PC1`–`PC5` |
| [routes tables/](<routes tables>) | Таблицы маршрутизации `rt_R2.txt`–`rt_R8.txt` |
| [Screenshots/](Screenshots) | Скриншоты `ping` и пакетов Wireshark |
| [Wireshark_files/](Wireshark_files) | Захваты трафика |

## Захваты трафика

| Файл | Канал | Что смотреть |
|---|---|---|
| [RIP.pcapng](Wireshark_files/RIP.pcapng) | R5 – R1 | Request, Response, метрики маршрутов |
| [OSPF.pcapng](Wireshark_files/OSPF.pcapng) | R1 – Layer2Switch-1 | Все 5 типов сообщений, теги VLAN 12 и 13 |
| [stub area.pcapng](<Wireshark_files/stub area.pcapng>) | R3 – R8 | Бит E = 0, маршрут по умолчанию от R3 |

## Что смотреть в Screenshots

| Что проверяется | Файлы |
|---|---|
| Связь между всеми PC | `PC1-all.png` … `PC5-all.png` |
| Сообщения RIP v2 | `RIP.png`, `RIP-Request.png`, `RIP-Response.png` |
| Сообщения OSPF | `OSPF-hello.png`, `OSPF-DB_description.png`, `OSPF-LS_request.png`, `OSPF-LS_update.png`, `OSPF-LS_acknowledge.png` |
| Тупиковая зона | `OSPF-stub.png` |