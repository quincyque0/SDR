<div style="text-align: center; margin-top: 150px; margin-bottom: 250px;">
  <p style="font-size: 14px; text-transform: uppercase; letter-spacing: 2px;">Федеральное государственное образовательное бюджетное
учреждение высшего образования<br>
«Сибирский государственный университет телекоммуникаций и
информатики» (ФГОБУ ВО «СибГУТИ»)</p>
  <h1 style="font-size: 36px; margin-top: 40px;">Отчёт SDR №6</h1>
  <p style="font-size: 18px; color: gray;">Реализация модуляций BPSK и QPSK, формирование IQ-отсчётов для ADALM-PLUTO и обновление визуализатора.</p>
</div>

<div style="text-align: right; margin-right: 50px;">
  <p><b>Выполнил:</b> Студент / Рудометов Д. Р. ИКС-433</p>
  <p><b>Проверил:</b> Преподаватель / Калачиков Александр Александрович</p>
</div>

<div style="text-align: center; margin-top: 150px;">
  <p>Новосибирск — 2026</p>
</div>

<div style="page-break-after: always;"></div>

---



Релизована qpsk/bpsk модуляция и upsapling

## Выбор модуляции при запуске

В консольной программе добавлен необязательный второй аргумент для выбора модуляции. Первый аргумент `0` задаёт режим TX.

```bash
./build/main 0 bpsk
./build/main 0 qpsk
```

При запуске `./build/main 0` используется QPSK. Команды запуска и описание формата файла обновлены в `README.md`.

## Обновление визуализатора

В интерфейсе `sdr_gui` обновлена цветовая схема Dear ImGui и ImPlot. Оранжевые акценты применены к активным элементам управления, графику компоненты I, спектру и точкам созвездия.