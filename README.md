# CrowPanel-Wetterstation
CrowPanel Advance 7“ HMI ESP32S3 Wetterstation 

Projektbeschreibung: 
Intelligente Wetterstation mit Uhr auf Basis des Elecrow CrowPanel 7 Zoll
1. Projektübersicht
Ziel dieses Projektes ist die Entwicklung einer modernen, WLAN-basierten Wetterstation mit integrierter digitaler Uhr auf Basis des Elecrow CrowPanel 7-Zoll-Touchdisplays mit ESP32-S3.

Die Wetterstation kombiniert die Erfassung lokaler Klimadaten mit aktuellen Wetterinformationen aus dem Internet. Das 7-Zoll-Farbdisplay dient als zentrale Anzeige- und Bedieneinheit. Über eine übersichtliche grafische Benutzeroberfläche werden sämtliche Messwerte, Wettervorhersagen sowie Uhrzeit und Datum dargestellt.

Die Programmierung erfolgt mit Visual Studio Code, PlatformIO und der Arduino-Entwicklungsumgebung.

2. Hardwareaufbau
Als zentrale Steuereinheit kommt das Elecrow CrowPanel 7 Zoll mit integriertem ESP32-S3 zum Einsatz. Das Display besitzt eine Auflösung von 800 × 480 Pixeln und ermöglicht eine komfortable Bedienung über den Touchscreen.

Für die lokale Messung der Umgebungsbedingungen wird ein SHT3x-Sensor eingesetzt. Dieser erfasst die Raumtemperatur und die relative Luftfeuchtigkeit. Die Kommunikation zwischen Sensor und ESP32 erfolgt über die I²C-Schnittstelle.

Über die integrierte WLAN-Funktion wird eine Verbindung zum Internet hergestellt. Dadurch können zusätzliche Wetterinformationen und Wettervorhersagen von einem Online-Wetterdienst abgerufen werden.


3. Funktionen der Wetterstation
Die Wetterstation umfasst folgende Funktionen:

Lokale Klimamessung
- Messung der Innentemperatur über den SHT3x.
- Erfassung der relativen Raumluftfeuchtigkeit.
- Regelmäßige Aktualisierung und Darstellung der Messwerte.
Online-Wetterdaten
- Abruf der aktuellen Außentemperatur.
- Anzeige der Außenluftfeuchtigkeit.
- Darstellung des Luftdrucks.
- Darstellung der aktuellen Wetterlage.
- Wettervorhersage für die kommenden Stunden und Tage.
Integrierte digitale Uhr

Ein wesentlicher Bestandteil der Wetterstation ist eine integrierte digitale Uhr. Die Uhrzeit wird automatisch über einen NTP-Zeitserver synchronisiert und auf die Zeitzone Europe/Berlin eingestellt.

Die Uhr bietet folgende Funktionen:
- Digitale Uhrzeitanzeige im 24-Stunden-Format.
- Anzeige von Stunden, Minuten.
- Anzeige des aktuellen Datums.
- Darstellung des Wochentages.
- Anzeige der Kalenderwoche.
- Automatische Sommer- und Winterzeitumstellung.
Die synchronisierte Systemzeit wird auch bei einem kurzzeitigen Ausfall der WLAN-Verbindung weitergeführt.

4. Grafische Benutzeroberfläche
Die gesamte Darstellung erfolgt auf dem 7-Zoll-Touchdisplay. Die Benutzeroberfläche wird modern und übersichtlich gestaltet, sodass alle wichtigen Informationen auf einen Blick erkennbar sind.

Die Startseite beinhaltet eine gut sichtbare digitale Uhr mit Datum und Wochentag. Ergänzend werden die Innenraumtemperatur und Luftfeuchtigkeit sowie die aktuellen Außentemperatur- und Wetterdaten angezeigt.

Weitere Bildschirmseiten können zusätzliche Informationen wie Wettervorhersagen, Messwertverläufe und Systemeinstellungen darstellen.

5. Software und Programmierung
Die Software wird modular mit Visual Studio Code und PlatformIO unter Verwendung des Arduino-Frameworks entwickelt.

Für die einzelnen Funktionen kommen folgende Softwarekomponenten zum Einsatz:
- Arduino Framework: Steuerung des ESP32-S3.
- LVGL: Erstellung der grafischen Benutzeroberfläche.
- ArduinoJson: Verarbeitung der Online-Wetterdaten.
- WiFi: Aufbau und Verwaltung der WLAN-Verbindung.
- HTTPClient: Kommunikation mit dem Wetterdienst.
- NTP: Synchronisierung der Uhrzeit.
- Sensirion SHT3x: Kommunikation mit dem Temperatur- und Feuchtigkeitssensor.
Als Online-Wetterdienst ist Open-Meteo vorgesehen. Die Wetterdaten werden über eine HTTP-Schnittstelle abgerufen und anschließend verarbeitet und auf dem Display dargestellt.
