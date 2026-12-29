# CrowPanel-Wetterstation
CrowPanel Advance 7“ HMI ESP32S3 Wetterstation 



![CrowPanel-Wetterstation](wetterstation.jpg)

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

5. Verwendete Softwarekomponenten und Bibliotheken
Für die einzelnen Funktionen des Projekts kommen folgende Softwarekomponenten und Bibliotheken zum Einsatz:
Softwarekomponente / Bibliothek	Beschreibung
- Arduino Framework	Steuerung und Programmierung des ESP32-S3 sowie Bereitstellung der grundlegenden Hardwarefunktionen.
- LVGL	Erstellung und Verwaltung der grafischen Benutzeroberfläche (GUI).
- ArduinoJson	Einlesen, Verarbeiten und Auswerten von JSON-Daten, insbesondere der Konfiguration und Online-Wetterdaten.
- WiFi	Aufbau und Verwaltung der WLAN-Verbindung.
- HTTPClient	HTTP-Kommunikation mit externen Servern und Abruf der Wetterdaten.
- NTP	Synchronisierung der Systemuhrzeit über einen Zeitserver.
- Sensirion SHT3x	Kommunikation mit dem SHT3x-Sensor zur Erfassung von Temperatur und Luftfeuchtigkeit.
- LodePNG	Dekodierung und Kodierung von PNG-Bilddateien.
Zusätzliche Projektbibliotheken
Folgende Bibliotheken sind Bestandteil der Projektumgebung:
- arduino-core-main
- arduino-i2c-sht3x-master
- lodepng

Die Softwarekomponenten übernehmen gemeinsam die Steuerung des ESP32-S3, die Darstellung der Benutzeroberfläche, die Kommunikation mit externen Diensten sowie die Erfassung und Verarbeitung der Sensordaten.


6: Konfigurationsdatei /config.json
Die Konfigurationseinstellungen des Systems werden auf der SD-Karte in der Datei /config.json gespeichert. Dadurch bleiben alle Einstellungen dauerhaft erhalten und können bei einem Neustart des Gerätes automatisch wieder eingelesen werden.

Die Datei ist im JSON-Format aufgebaut und in zwei Bereiche unterteilt:

1. WLAN-Einstellungen (wifi)

Dieser Bereich enthält die Zugangsdaten für die Verbindung mit einem WLAN-Netzwerk.
- ssid: Name des WLAN-Netzwerks.
- passwort: Passwort des WLAN-Netzwerks.
2. Zeiteinstellungen (ntp)

Dieser Bereich enthält die Einstellungen für die automatische Zeitsynchronisation über einen NTP-Zeitserver.
- server: Haupt-NTP-Server.
- server1: Erster alternativer NTP-Server.
- server2: Zweiter alternativer NTP-Server.
- timeZone: Einstellung der lokalen Zeitzone einschließlich Sommer- und Winterzeit.

Beim Start des Gerätes wird die Datei /config.json von der SD-Karte eingelesen. Die darin gespeicherten Werte werden den entsprechenden Systemfunktionen zugewiesen.
Die WLAN-Einstellungen werden für den Verbindungsaufbau verwendet. Die NTP-Einstellungen dienen zur Synchronisation der Systemzeit und zur korrekten Darstellung der lokalen Uhrzeit.
Änderungen an den Einstellungen können direkt in der JSON-Datei vorgenommen werden, ohne dass dafür der Programmcode geändert werden muss. Dabei muss die gültige JSON-Syntax eingehalten werden.


Beschreibung des Wallpaper-Systems (/wallpaper)
Die Hintergrundbilder des Systems werden auf der SD-Karte im Ordner /wallpapers gespeichert.

Die Bilder müssen folgende Anforderungen erfüllen:
- Dateiformat: BMP
- Farbtiefe: 16 Bit (RGB565)
- Speicherort: /wallpaper
Das Programm durchsucht den Ordner /wallpaper automatisch nach verfügbaren Hintergrundbildern.

Die Auswahl des passenden Bildes erfolgt selbstständig durch das Programm. Dabei wird anhand der jeweiligen Situation bzw. der benötigten Darstellung das geeignete Hintergrundbild ausgewählt.
Es ist somit nicht erforderlich, die Bilddateien fest im Programmcode zu hinterlegen oder die Auswahl manuell vorzunehmen.
Neue Hintergrundbilder können jederzeit auf die SD-Karte kopiert werden, sofern sie das vorgegebene BMP-Format und die Farbtiefe RGB565 besitzen.
