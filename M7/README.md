# Giga-HMI-Terminal – M7

Touch-GUI (Arduino Giga R1 WiFi + Giga Display Shield, 800×480) nach **Entwurf B „Nacht“**
aus dem Design-Canvas „Giga-HMI-Terminal – Designs“ (Single Point of Truth fürs Design).
Zeigt Temperatur, Feuchte und Luftdruck eines Bluetooth-Sensors (Environmental Sensing Service 0x181A).

## Bauen

```
pio run -e giga_r1_m7          # bauen
pio run -e giga_r1_m7 -t upload  # flashen (J-Link)
```

LVGL ist auf 9.4.0 festgelegt, die Konfiguration liegt im Projekt (`include/lv_conf.h`).

## GUI am PC simulieren

Voraussetzung: `sudo apt install build-essential libsdl2-dev`.

```
pio run -e native -t exec      # Fenster mit Testdaten, Bedienung per Maus
SDL_VIDEODRIVER=dummy .pio/build/native/program --shot live.bmp 0   # Bild speichern, Tab 0 bis 2
```

Gleicher UI-Code und gleiche `lv_conf.h` wie auf dem Giga. BLE, WLAN und Display-Hardware sind durch `sim/` ersetzt.
Tempo, Thread-Fehler und Speichergrenzen des Boards zeigt der Simulator nicht.

## Struktur

```
src/main.cpp            Start, loop(): Aufträge der UI an die Dienste verteilen
include/app_config.h    Display-Größe, Firmware-Version, ESS-UUIDs
include/lv_conf.h       LVGL-Konfiguration (nur genutzte Widgets, wegen Flash)
lib/ui_port/            UI-Thread + rekursiver LVGL-Mutex (Guard)
lib/app_model/          Datenmodell: LVGL-Subjects, Verlauf, Geräte-/Netzlisten, Auftrags-Queue
lib/ui_theme/           Farben, Maße, Styles von Entwurf B
lib/fonts/              Inter + Space Grotesk als LVGL-Fonts (mit Umlauten und °)
lib/ui_components/      wiederverwendbare Bausteine (siehe unten)
lib/ui_pages/           Seiten: Live, Verlauf, Einstellungen (+ 5 Bereiche), Gesamtlayout
sim/                    PC-Simulator (SDL-Fenster, Testdaten, Ersatz für Arduino/mbed)
lib/services/           ble_service (ESS-Central), wifi_service, display_service (Helligkeit/Dimmen)
```

### Datenfluss

```mermaid
flowchart LR
  BLE[ble_service] -- publish_* --> M[(app_model<br>Subjects)]
  WIFI[wifi_service] -- publish_* --> M
  M -- Observer/Bindings --> UI[Seiten + Komponenten]
  UI -- send(Command) --> Q[[Auftrags-Queue]]
  Q -- poll() in loop --> BLE & WIFI
```

* UI läuft im eigenen Thread, Dienste in `loop()`. `publish_*()` holt sich den UI-Lock selbst.
* Die UI ruft nie direkt Dienste auf, sondern schickt Aufträge (`model::send`).

### Komponenten (`lib/ui_components`)

| Komponente | Zweck |
|---|---|
| `ui_widgets` | Container, Kachel, Label, Buttons (Accent/Outline/Danger/Pill) |
| `nav_rail` | Seitenleiste mit Symbol-Buttons, an ein int-Subject gebunden |
| `segmented` | Auswahlgruppe (Pills), an ein int-Subject gebunden |
| `status_dot`, `status_bar` | Zustandspunkt, Statuszeile (BT, WLAN, Laufzeit) |
| `metric_card` | Messwert-Kachel, Layout Ring oder Balken, mit Trend, Min/Max, Alarm |
| `history_chart` | Verlauf der letzten 60 Messungen |
| `setting_row` | Einstellungszeile: Titel, Beschreibung, Bedienelemente rechts |
| `toggle`, `stepper` | Schalter und −/+-Zahlenwahl, an Subjects gebunden |
| `dynamic_list` | Liste aus Datenquelle (Geräte, Netze) mit Aktions-Button |
| `banner` | Hinweisleiste mit Button |
| `osk` | Bildschirmtastatur für Textfelder |

## BLE-Ablauf

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Scanning : Start / „Suchen“ / Auto-Reconnect (5 s)
    Scanning --> Idle : nach 4 s
    Scanning --> Connected : Auto-Connect (letztes Gerät, sonst stärkstes Signal)
    Idle --> Connected : „Verbinden“ (Gerät aus Liste)
    Connected --> Idle : Verbindung verloren / „Trennen“
```

Werte nach GATT-Spezifikation: Temperatur sint16 (0,01 °C), Feuchte uint16 (0,01 %), Druck uint32 (0,1 Pa).
