# 🧠 Push_Swap Argument-Parsing – Dummy-Guide (Türsteher & Einlasskontrolle)

## 💡 Die Grundidee in 30 Sekunden

Bevor `push_swap` überhaupt eine einzige Zahl sortieren kann, muss es alles prüfen, was der Benutzer ins Terminal tippt (z. B. `./push_swap "42 -5 100" 7`).

Würden wir blind `atoi` aus der Standardbibliothek nehmen, würde `"42abc"` still zu `42` werden, `"999999999999"` würde überlaufen und doppelte Zahlen würden das Sortieren zerstören.
Deshalb arbeiten unsere 3 Funktionen wie eine **strenge 3-stufige Sicherheitskontrolle**:

1. **Zerlegen (`parse_number_arg`):** Wenn jemand mehrere Zahlen in Anführungszeichen übergibt (`"42 -5 100"`), schneidet `ft_split` den String an den Leerzeichen in einzelne Schnipsel.
2. **Streng prüfen (`atoi_strict_node`):** Jeder einzelne Schnipsel wird Zeichen für Zeichen durchleuchtet – nur echte `int`-Zahlen (ohne Buchstaben, ohne Überlauf) bekommen ein Ticket (`t_node`).
3. **Einreihen & Aufräumen (`append_unique` + `free_split`):** Die Zahl wird nur auf **Stack A** gesetzt, wenn sie noch nicht existiert. Sobald auch nur **ein** Fehler passiert, wird sofort alles sauber freigegeben (`free`) und abgebrochen!

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: parse_number_arg(arg)"]) --> Split["1. ft_split(arg, ' ')<br/>String an Leerzeichen zerlegen"]
    Split --> CheckEmpty{"Ist parts NULL<br/>oder leer (parts[0] == NULL)?"}

    CheckEmpty -- Ja --> ErrEmpty["free_split(parts)<br/>return (-1) (Fehler!)"]

    CheckEmpty -- Nein --> Loop{"Nächstes Wort<br/>parts[idx] vorhanden?"}
    Loop -- Nein --> Success["free_split(parts)<br/>return (0) (Alles gültig!)"]

    Loop -- Ja --> Atoi["2. atoi_strict_node(parts[idx])<br/>Vorzeichen, Ziffern & INT-Grenzen prüfen"]
    Atoi --> CheckNode{"node == NULL?<br/>(ungültig / Overflow)"}

    CheckNode -- Ja --> Cleanup["free_split(parts)<br/>free(node)<br/>return (-1) (Fehler!)"]

    CheckNode -- Nein --> Append["3. append_unique(lst_a, node, mode)<br/>Duplikat-Check & ans Ende von Stack A hängen"]
    Append --> CheckDup{"Rückgabe == -1?<br/>(Zahl existiert schon!)"}

    CheckDup -- Ja --> Cleanup
    CheckDup -- Nein --> Next["idx++"]
    Next --> Loop
```

---

## 🔍 Die 3 Funktionen im Detail

### 1. `parse_number_arg` – Der Paketzusteller (`ft_split`)

In `push_swap` darf der Nutzer Argumente gemischt übergeben:
* Einzeln: `./push_swap 3 1 2`
* Als ein String: `./push_swap "3 1 2"`
* Gemischt: `./push_swap "3 1" 2`

`parse_number_arg` nimmt sich jeweils **ein** `argv`-Argument und zerlegt es mit `ft_split(arg, ' ')` in ein `NULL`-terminiertes String-Array (`parts`):

```text
Input (arg):      "  42   -7   100  "
                         │
                    ft_split(' ')
                         ▼
parts:        [ "42" ] ──► [ "-7" ] ──► [ "100" ] ──► [ NULL ]
               idx=0        idx=1        idx=2         Ende
```

* **Sonderfall leeres Argument (`""` oder `"   "`):** `parts[0]` ist sofort `NULL` → `free_split(parts)` räumt auf und gibt `-1` zurück.

---

### 2. `atoi_strict_node` – Der strenge Ausweis-Kontrolleur

Anders als das normale `atoi` verzeiht `atoi_strict_node` **gar nichts**. Es baut die Zahl in einem `long` (`num_value`) auf, um Überläufe rechtzeitig abzufangen, bevor ein `int` kaputtgeht:

1. **Vorzeichen-Check (`+` oder `-`):**
   Steht ganz vorne ein `-`, wird `sign = -1` gesetzt. Danach **muss** mindestens eine Ziffer folgen (`if (arg[idx] == '\0') return (NULL);` – ein einzelnes `"+"` oder `"-"` fliegt raus!).
2. **Ziffern-Check (`'0'` bis `'9'`):**
   Taucht irgendwo ein Buchstabe, Punkt oder zweites Vorzeichen auf (z. B. `"12a"` oder `"--5"`), gibt die Funktion sofort `NULL` zurück.
3. **INT-Grenzen-Check (32-Bit Limit):**
   Nach **jeder** angehängten Ziffer wird geprüft:
   ```c
   if (num_value * sign > 2147483647 || num_value * sign < -2147483648)
       return (NULL);
   ```
   Dadurch kann selbst `num_value` (als 64-Bit `long`) nicht überlaufen, weil sofort beim Überschreiten von `INT_MAX` oder `INT_MIN` abgebrochen wird.
4. **Ticket ausstellen:**
   Wenn alle Zeichen sauber waren, wird mit `new_node((int)(num_value * sign))` ein neuer Knoten erstellt und zurückgegeben.

---

### 3. `free_split` & Leak-freies Aufräumen

In C (und besonders bei **42 mit Valgrind**) darf bei einer falschen Eingabe kein einziges Byte im Speicher liegen bleiben:

```text
parts (char **)
  ├── parts[0] ──► "42\0"   (1. free)
  ├── parts[1] ──► "-7\0"   (2. free)
  ├── parts[2] ──► "abc\0"  (3. free)
  └── parts[3] ──► NULL
        │
        ▼
  free(parts)               (4. free des Haupt-Arrays)
```

* Tritt bei `parts[2]` ein Fehler auf (z. B. ungültiges Zeichen oder Duplikat in `append_unique`), werden **sowohl** `free_split(parts)` **als auch** `free(node)` aufgerufen, bevor `-1` zurückgegeben wird. *(Hinweis: `free(NULL)` ist in C sicher und macht einfach nichts!)*

---

## 🎮 Mini-Beispiel: Was passiert bei welchen Eingaben?

| Eingabe (`arg`) | `ft_split` Ergebnis | Was passiert in `atoi_strict_node` / `append_unique`? | Ergebnis |
| :--- | :--- | :--- | :---: |
| `"42 -5 0"` | `["42", "-5", "0"]` | Alle 3 gültig & eindeutig → werden an `lst_a` angehängt | `0` (OK) |
| `"   "` | `[NULL]` | `parts[0] == NULL` → `free_split` & Abbruch | `-1` (Error) |
| `"10 + 5"` | `["10", "+", "5"]` | Bei `"+"`: nach Vorzeichen kommt `'\0'` → `NULL` | `-1` (Error) |
| `"10 2147483648"` | `["10", "2147483648"]` | `2147483648 > 2147483647` (INT_MAX) → `NULL` | `-1` (Error) |
| `"7 3 7"` | `["7", "3", "7"]` | Zweite `7` erzeugt erst `node`, `append_unique` erkennt Duplikat (`-1`) → `free_split` + `free(node)` | `-1` (Error) |
