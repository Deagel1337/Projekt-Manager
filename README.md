# Projekt Manager

## Beschreibung

Das Programm ermöglicht es zwischen verschiedenen Projekten zu wechseln, ohne jedes mal manuell die Entwicklungsumgebung neu aufzusetzen.
Man gibt beim Anlegen eines Projekts den Pfad zur Anwendung und den Pfad zum Skript Ordner. Im Skript Ordner sind die Skripte mit dem folgenden Namensmuster hinterlegt:

'00_first_step_script.sh': Die ersten zwei Zahlen bestimmen den Ablauf in den die Skripte ausgeführt werden.

Das Programm hinterlegt die Einträge in der '.projects.proj'

## Anwendung kompilieren

### Voraussetzungen

Folgende Tools müssen installiert sein:

- CMake
- Ein C Compiler

Zum Kompelieren führe zuerst 'cmake . .' aus, danach 'cmake --build build' aus.

## Benutzung

```bash
Benutzung: proj <command>

Befehle:
  add      Speichert den Projektnamen und den Pfad
  delete   Löscht den Projekteintrag
  ls       Zeigt alle Einträge
  edit     Bearbeitet einen Eintrag
  switch   Wechsel zum neuen Projekt
```