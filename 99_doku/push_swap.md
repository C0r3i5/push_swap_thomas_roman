# 🚀 Push_Swap Einstieg & Speicher-Cleanup (`push_swap.c`) – Dummy-Guide (Der Dirigent)

## 💡 Die Grundidee in 30 Sekunden

`push_swap.c` ist die **Schaltzentrale** des gesamten Programms. Hier wird nicht selbst sortiert oder geparst – stattdessen gibt `main` den Takt an, in welcher Reihenfolge alle Module zusammenspielen, und sorgt dafür, dass am Ende **kein einziges Byte Speicher (Memory Leak)** übrig bleibt:

1. **Sauberer Start (`ft_bzero`):** Bevor irgendetwas passiert, werden alle Zähler, Zeiger und Flags in `mode` sicher auf `0` bzw. `NULL` gesetzt.
2. **Einlasskontrolle (`parse_arguments`):** Alle Argumente werden eingelesen. Gibt es einen Fehler (Buchstaben, Überlauf, Duplikat), schreibt das Programm `"Error\n"` auf `stderr` (`fd 2`), räumt schon eingelesene Knoten auf und bricht mit Exit-Code `1` ab.
3. **Sortieren, Messen & Aufräumen (`start_sort` → `print_bench` → `free_stack`):** Stack A wird sortiert, falls `--bench` aktiv war wird die Statistik ausgegeben, und zum Schluss wird der komplette Ring-Speicher beider Stacks sauber freigegeben.

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: main(argc, argv)"]) --> ArgCheck{"argc < 2?<br/>(Keine Argumente)"}
    ArgCheck -- Ja --> ExitZero1(["return (0) (Nichts ausgeben)"])

    ArgCheck -- Nein --> Init["1. Initialisieren:<br/>ft_bzero(&mode, sizeof(t_mode))<br/>lst_a = NULL"]
    Init --> Parse{"2. parse_arguments(...) == -1?<br/>(Ungültige Eingabe / Duplikat)"}

    Parse -- Ja --> Err["ft_putendl_fd('Error', 2)<br/>free_stack(&mode.head_a, &mode.size_a)<br/>return (1)"]

    Parse -- Nein --> EmptyCheck{"mode.size_a == 0?<br/>(Nur Flags, keine Zahlen)"}
    EmptyCheck -- Ja --> ExitZero2(["return (0)"])

    EmptyCheck -- Nein --> Sort["3. start_sort(&mode)<br/>Disorder berechnen & Sortier-Algorithmus starten"]
    Sort --> Bench["4. print_bench(mode)<br/>Statistik auf fd 2 (falls --bench aktiv)"]
    Bench --> Cleanup["5. Speicher freigeben:<br/>free_stack(&mode.head_a, &mode.size_a)<br/>free_stack(&mode.head_b, &mode.size_b)"]
    Cleanup --> End(["Programmende (return 0)"])
```

---

## 🔍 Die 2 Funktionen im Detail

### 1. `free_stack` – Einen geschlossenen Ring sicher abbauen

In einer normalen (linearen) Liste läuft man bis `NULL` und gibt jeden Knoten frei. Bei einer **zirkulären Liste (Ring)** gibt es aber kein `NULL` – würde man einfach `while (curr != NULL)` schreiben, entstünde eine Endlosschleife oder ein **Use-After-Free-Crash**!

Deshalb nutzt `free_stack` den **3-Zeiger-Trick (`node_head`, `node_current`, `node_next`)**:

```text
Schritt-für-Schritt Abbau des Rings:

   [ node_head ] ──► [ node_current ] ──► [ node_next ] ──► ... ──► zurück zu node_head
     (bleibt bis        (wird jetzt         (nächstes Opfer
     ganz zum Schluss!)  mit free() gelöscht) schon gemerkt!)
```

1. **Anker merken (`node_head = *head`):** Der allererste Knoten bleibt vorerst am Leben, damit wir erkennen, wann wir einmal komplett im Kreis gelaufen sind (`node_current != node_head`).
2. **Nächsten Knoten sichern (`node_next = node_current->bottom`):** Bevor wir `node_current` mit `free()` löschen, merken wir uns zwingend seinen Nachfolger – danach dürfen wir `node_current->bottom` nicht mehr anfassen!
3. **Anker löschen & zurücksetzen:** Erst wenn alle anderen Knoten weg sind, wird `free(node_head)` aufgerufen, `*head = NULL` gesetzt und `*size = 0` zurückgesetzt (Schutz vor *Dangling Pointers*).

---

### 2. `main` – Die 4 wichtigen 42-Regeln im Ablauf

| Schritt in `main` | Code | Warum ist das bei 42 entscheidend? |
| :--- | :--- | :--- |
| **Keine Argumente** | `if (argc < 2) return (0);` | Laut 42-Subject darf `./push_swap` ohne Parameter **gar nichts** ausgeben (weder `Error` noch eine Leerzeile) und muss `0` zurückgeben. |
| **Alles nullen** | `ft_bzero(&mode, sizeof(t_mode));` | Garantiert, dass alle 11 Operations-Zähler (`sa`–`rrr`), `bench_active`, `head_a` und `head_b` sauber auf `0`/`NULL` starten. |
| **Teil-Cleanup bei Fehler** | `free_stack(&mode.head_a, ...)` im `if (parse_arguments == -1)` | Wenn z. B. das 1. bis 4. Argument gültig war, aber das 5. ein Duplikat ist, hängen schon 4 Knoten in `head_a`. Ohne `free_stack` gäbe es einen Memory Leak vor `return (1)`! |
| **Nur Flags übergeben** | `if (mode.size_a == 0) return (0);` | Falls jemand `./push_swap --bench` ohne Zahlen aufruft, stürzt `start_sort` nicht ab, sondern beendet sich sauber. |

---

## 🎮 Mini-Beispiel: Was passiert bei welchen Aufrufen?

| Terminal-Aufruf | Ablauf in `main` | Ausgabe (`stdout` / `stderr`) | Exit-Code |
| :--- | :--- | :--- | :---: |
| `./push_swap` | `argc < 2` greift sofort | *(keine Ausgabe)* | `0` |
| `./push_swap 4 2 4` | 3. Zahl ist Duplikat → `parse_arguments` gibt `-1` → `free_stack` löscht `4` und `2` | `stderr`: `Error` | `1` |
| `./push_swap --simple` | `size_a == 0` greift nach dem Parsen | *(keine Ausgabe)* | `0` |
| `./push_swap --bench 3 1 2` | `start_sort` → `print_bench` → `free_stack` für A & B | `stdout`: Sortier-Ops<br/>`stderr`: `[bench] ...` | `0` |
