# Лабораторная работа №2. Настройка протокола STP (IEEE 802.1D)

Модуль 4, лабораторная работа 2. Эмулятор GNS3, коммутаторы Cisco IOSv (L2), 6 компьютеров VPCS.

Автор: Шахид Шоаиб

## Важно: где лежат материалы

- Итоговый отчёт: **`Лабораторная работа 2 .pdf`** (в корне этого каталога).
- **Все скриншоты и сопутствующие файлы лежат в каталоге [`STP/`](STP/).**
- В самом отчёте приведена только **часть скриншотов, добавленных для пояснения**. Для подробной проверки работы (захваты по каждому линку, пинги с каждого ПК, настройка каждого коммутатора) нужно смотреть файлы в каталоге `STP/`.

## Структура каталога

```
module_4/2/
├── Лабораторная работа 2 .pdf          итоговый отчёт (с избранными скриншотами)
└── STP/
    ├── Network_diagram_root_1.png      схема с BID, ролями портов и стоимостями (п. 3)
    ├── Cost change 3-1.png             изменение стоимости порта на SW3 и show spanning-tree после него (п. 5)
    ├── after cost change.png           схема с разметкой после изменения стоимости (п. 5)
    ├── switch_config_set_ups/          config-s1..s5.png (настройка коммутаторов), show-1..5.png (show spanning-tree)
    ├── ping_check_from_all_vpcs/       ping-1..6.png: пинги с каждого ПК до остальных пяти (п. 2)
    ├── cost_to_root_sw1_for_all_switches/
    │                                   14 скриншотов Wireshark: расшифровка BPDU (hello) по каждому линку (п. 4)
    ├── saved_wireshark_files_for_all_14_links/
    │                                   14 файлов .pcapng: захват трафика на каждом линке (п. 4)
    └── saved_configs_as_text/          switch1..5-config.txt и PC1..6_startup.vpc (п. 6)
```

## Топология

- Пять коммутаторов: **SW1** и **SW2** (ядро), **SW3**, **SW4**, **SW5** (доступ).
- Каждый из SW3–SW5 подключён к SW1 и к SW2 **двумя параллельными линками**, SW1 и SW2 соединены между собой двумя линками. Всего **14 межкоммутаторных линков**.
- К каждому из SW3, SW4, SW5 подключено по два ПК (PC1–PC6, адреса 192.168.1.1–192.168.1.6 с маской /24).
- Порты Gi2/0 на SW1 и SW2 не подключены.

В файлах захвата и скриншотах Wireshark порты названы по GNS3: `Ethernet0`–`Ethernet7` на SW1/SW2 соответствуют `Gi0/0`–`Gi1/3` (`EthernetN` = `Gi(N div 4)/(N mod 4)`).

| № | Линк | Файл захвата `.pcapng` |
|---|---|---|
| 1 | SW1 Gi0/0 – SW2 Gi0/0 | `Switch-1_Ethernet0_to_Switch-2_Ethernet0` |
| 2 | SW1 Gi0/1 – SW2 Gi0/1 | `Switch-1_Ethernet1_to_Switch-2_Ethernet1` |
| 3 | SW1 Gi0/2 – SW3 Gi0/0 | `Switch-1_Ethernet2_to_Switch-3_Ethernet0` |
| 4 | SW1 Gi0/3 – SW3 Gi0/1 | `Switch-1_Ethernet3_to_Switch-3_Ethernet1` |
| 5 | SW1 Gi1/0 – SW4 Gi0/0 | `Switch-1_Ethernet4_to_Switch-4_Ethernet0` |
| 6 | SW1 Gi1/1 – SW4 Gi0/1 | `Switch-1_Ethernet5_to_Switch-4_Ethernet1` |
| 7 | SW1 Gi1/2 – SW5 Gi0/0 | `Switch-1_Ethernet6_to_Switch-5_Ethernet0` |
| 8 | SW1 Gi1/3 – SW5 Gi0/1 | `Switch-1_Ethernet7_to_Switch-5_Ethernet1` |
| 9 | SW2 Gi0/2 – SW3 Gi0/2 | `Switch-3_Ethernet2_to_Switch-2_Ethernet2` |
| 10 | SW2 Gi0/3 – SW3 Gi0/3 | `Switch-3_Ethernet3_to_Switch-2_Ethernet3` |
| 11 | SW2 Gi1/0 – SW4 Gi0/2 | `Switch-2_Ethernet4_to_Switch-4_Ethernet2` |
| 12 | SW2 Gi1/1 – SW4 Gi0/3 | `Switch-2_Ethernet5_to_Switch-4_Ethernet3` |
| 13 | SW2 Gi1/2 – SW5 Gi0/2 | `Switch-2_Ethernet6_to_Switch-5_Ethernet2` |
| 14 | SW2 Gi1/3 – SW5 Gi0/3 | `Switch-2_Ethernet7_to_Switch-5_Ethernet3` |

Скриншоты расшифровки BPDU в каталоге `cost_to_root_sw1_for_all_switches/` названы по тем же линкам (для линков 9 и 10 порядок имён в названии обратный).

## Выполненные пункты задания

### 1. Настройка STP, корневой коммутатор

На всех коммутаторах режим `spanning-tree mode pvst` (для VLAN 1 соответствует IEEE 802.1D, в `show spanning-tree` отображается как `protocol ieee`).

| Коммутатор | Команда | BID (с sys-id-ext) |
|---|---|---|
| SW1 | `spanning-tree vlan 1 priority 4096` | 4097, 0c1e.f147.0000 (**корень**) |
| SW2 | `spanning-tree vlan 1 priority 8192` | 8193, 0c08.af88.0000 |
| SW3 | приоритет по умолчанию | 32769, 0c38.2da2.0000 |
| SW4 | приоритет по умолчанию | 32769, 0cc0.1740.0000 |
| SW5 | приоритет по умолчанию | 32769, 0c65.361e.0000 |

**nb!** MAC-адрес SW2 меньше MAC-адреса SW1, поэтому при равных приоритетах корнем стал бы SW2. Явная настройка приоритета обязательна.

Скриншоты: `STP/switch_config_set_ups/`. Итоговые конфигурации: `STP/saved_configs_as_text/`.

### 2. Проверка доступности каждого с каждым

С каждого из шести VPCS выполнен `ping` до остальных пяти. Скриншоты: `STP/ping_check_from_all_vpcs/ping-1.png` … `ping-6.png`.

### 3. Разметка схемы: BID, роли портов, стоимости

Схема с разметкой: `STP/Network_diagram_root_1.png`.

- **SW1** (корень): все порты Designated, стоимость 4.
- **SW2**: Root Port Gi0/0 (линк 1), Gi0/1 (линк 2) заблокирован (Alternate), остальные порты Designated.
- **SW3, SW4, SW5**: Root Port Gi0/0 (к SW1), Gi0/1 – Alternate (второй линк к SW1), Gi0/2 и Gi0/3 – Alternate (оба линка к SW2), Gi1/0 и Gi1/1 (к ПК) – Designated.
- Стоимость каждого порта 4 (Gigabit Ethernet), Root Path Cost всех некорневых коммутаторов равна 4.

Итог: из 14 линков активны 4 (линки 1, 3, 5, 7), заблокированы 10 портов, петель нет.

Почему именно так: внутри пары параллельных линков к SW1 побеждает линк с меньшим Port ID на стороне SW1. На линках SW2–SW3/4/5 стоимость пути до корня у обоих мостов одинакова (4), поэтому Designated становится мост с меньшим BID, то есть SW2 (8193 < 32769).

### 4. Hello (BPDU) в Wireshark

Захват выполнен на всех 14 линках (`STP/saved_wireshark_files_for_all_14_links/`), расшифровки BPDU приведены в `STP/cost_to_root_sw1_for_all_switches/`. Фильтр Wireshark: `stp`.

**nb!** BPDU передаётся Designated-портом, поэтому на каждом линке hello идёт в одну сторону:

| Линки | Отправитель | Root ID | Root Path Cost | Bridge ID | Port ID |
|---|---|---|---|---|---|
| 1–8 | SW1 (корень) | 4096/1, 0c1e.f147.0000 | 0 | 4096/1, 0c1e.f147.0000 | 0x8001–0x8008 |
| 9–14 | SW2 (ретрансляция информации о корне) | 4096/1, 0c1e.f147.0000 | 4 | 8192/1, 0c08.af88.0000 | 0x8003–0x8008 |

Во всех BPDU: Protocol Version 0, тип Configuration (0x00), Hello Time 2 с, Max Age 20 с, Forward Delay 15 с.

BPDU приходят и на тот порт, который на другой стороне заблокирован. Именно они удерживают порт в состоянии blocking.

### 5. Изменение стоимости порта Root Port

Выбран SW3, Root Port которого Gi0/0 (линк 3 к SW1). Стоимость порта увеличена командой:

```
SW3(config)# interface gigabitEthernet 0/0
SW3(config-if)# spanning-tree vlan 1 cost 10
```

Результат (`STP/Cost change 3-1.png`, схема `STP/after cost change.png`):

- Root Port SW3 переходит на **Gi0/1** (линк 4 к SW1 Gi0/3, стоимость пути 4 < 10);
- Gi0/0 становится Alternate (blocked), стоимость 10;
- путь через SW2 (4 + 4 = 8) хуже пути по Gi0/1;
- роли портов на остальных коммутаторах не меняются.

### 6. Файлы конфигураций

`STP/saved_configs_as_text/`: `switch1-config.txt` … `switch5-config.txt` (вывод `show running-config`) и `PC1_startup.vpc` … `PC6_startup.vpc`.

## Примечания

- В файлах `.pcapng` кроме BPDU VLAN 1 (Root ID 4097) присутствуют BPDU с приоритетами 32868, 32968, 33068. Это VLAN 100, 200, 300 (32768 + номер VLAN): эти VLAN созданы на коммутаторах из шаблона проекта. Для анализа работы STP по заданию достаточно BPDU с Root ID 4097.


## Как воспроизвести

1. Открыть проект Menzhulin-lab2-template в GNS3 и сделать Duplicate.
2. Применить команды из п. 1 и п. 5 (или взять конфигурации из `STP/saved_configs_as_text/`).
3. На VPCS задать адреса `ip 192.168.1.N/24`.
4. Для каждого линка выполнить Start capture в GNS3 и открыть захват в Wireshark с фильтром `stp`.