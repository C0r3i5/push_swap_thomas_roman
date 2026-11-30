# 🧠 Push_Swap Complex-Algorithmus – Dummy-Guide (Binary Radix Sort)

## 💡 Die Grundidee in 30 Sekunden

Stell dir vor, du bist eine Post-Sortiermaschine und musst 500 Briefe sortieren – aber du hast **nur zwei Fächer**: Fach `0` (**Stack B**) und Fach `1` (**Stack A**).

Anstatt Zahlen direkt miteinander zu vergleichen (`ist 42 größer als 17?`), schaut sich der **Radix Sort** die **Binärschreibweise** (also nur `0` und `1`) jeder Rang-Nummer an – **Stelle für Stelle von rechts nach links**:

1. **Ränge vergeben (`calculate_rank`):** Jede Zahl bekommt ihren Platz von `0` bis `size - 1` in `helper`. Diese Platznummer übersetzen wir gedanklich in Binärcode (`0` und `1`).
2. **Bit-Filter (`sort_inner`):** Wir gehen von der hintersten Bit-Stelle (`idx_digit = 0`) nach vorne durch:
   * Steht an dieser Stelle eine **`0`**, wandert die Zahl auf **Stack B** (`pb`).
   * Steht dort eine **`1`**, bleibt sie auf **Stack A** (`ra`).
   * Danach kippen wir alle `0`-Zahlen von B wieder oben auf A (`pa`).
3. **Wiederholen bis sortiert:** Nach jedem Durchgang ist die Liste ein Stück mehr sortiert. Sobald `compute_disorder == 0.0` meldet, bricht die Schleife sofort ab!

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start([Start: sort_complex]) --> MaxBits["1. find_longest_number & count_digits_bin<br/>Maximale Bit-Anzahl bestimmen (digits)"]
    MaxBits --> Rank["2. calculate_rank<br/>Jeder Zahl ihren Rang (0 bis size-1)<br/>in node->helper geben"]
    Rank --> InitDigit["Bit-Position idx_digit = 0 setzen<br/>(ganz rechtes Bit)"]

    InitDigit --> LoopDigit{"idx_digit < digits ?"}
    LoopDigit -- Nein --> Ende([Fertig: Stack A ist sortiert!])

    LoopDigit -- Ja --> InnerStart["3. sort_inner starten<br/>idx_list = 0"]
    InnerStart --> LoopList{"idx_list < size_a ?"}

    LoopList -- Ja --> CheckBit{"Bit an Stelle idx_digit<br/>von head_a->helper == 0 ?"}
    CheckBit -- "Ja (Bit ist 0)" --> PushB["pb (nach Stack B schieben)<br/>(size_a sinkt automatisch um 1)"]
    PushB --> LoopList

    CheckBit -- "Nein (Bit ist 1)" --> RotA["ra (in Stack A nach unten drehen)<br/>idx_list++"]
    RotA --> LoopList

    LoopList -- "Nein (alle geprüft)" --> PushBack{"Ist Stack B<br/>noch voll (size_b > 0)?"}
    PushBack -- Ja --> ActPA["pa (alle 0er-Zahlen zurück<br/>oben auf Stack A legen)"]
    ActPA --> PushBack

    PushBack -- "Nein (B ist leer)" --> CheckSorted{"compute_disorder == 0.0 ?<br/>(Schon komplett sortiert?)"}
    CheckSorted -- "Ja (Abkürzung!)" --> Ende
    CheckSorted -- Nein --> NextDigit["idx_digit++ (nächstes Bit links)"]
    NextDigit --> LoopDigit
```

---

## 🔍 Die 3 Phasen im Detail

### Phase 1: `calculate_rank` & Binärzahlen – Alles wird zu `0` und `1`

Computer speichern Zahlen intern sowieso als `0` und `1`. Da negative Zahlen im Binärsystem sehr unhandlich sind, wandelt `calculate_rank` deine Zahlen zuerst in positive Ränge (`0`, `1`, `2`, `3`, ...) um:

```text
Rang (helper)   │ Binär (Bit 2 | Bit 1 | Bit 0)
────────────────┼───────────────────────────────
       0        │         0       0       0
       1        │         0       0       1
       2        │         0       1       0
       3        │         0       1       1
       4        │         1       0       0
```

* **`get_digits_bin(helper, 0)`** schaut sich die **ganz rechte Spalte (Bit 0)** an (gerade vs. ungerade Zahlen).
* **`get_digits_bin(helper, 1)`** schaut sich die **mittlere Spalte (Bit 1)** an.
* **`get_digits_bin(helper, 2)`** schaut sich die **linke Spalte (Bit 2)** an.

---

### Phase 2: `sort_inner` – Der clevere Doppel-Umkehr-Trick

In `sort_inner` passiert für jede Bit-Spalte folgendes:

1. **Alle Zahlen mit `0` an dieser Stelle** werden mit `pb` auf Stack B gelegt.
2. **Alle Zahlen mit `1` an dieser Stelle** werden mit `ra` nach unten rotiert und bleiben in Stack A.
3. Am Ende schiebt `while (mode->size_b > 0) pa(mode);` alle Zahlen aus B wieder **oben** auf A.

#### Warum gerät die Reihenfolge dabei nicht durcheinander?
* Beim `pb` wird die Reihenfolge der `0`-Zahlen umgedreht (die oberste landet unten in B).
* Beim `pa` wird sie ein **zweites Mal** umgedreht – und landet damit wieder in der **exakt ursprünglichen Reihenfolge** oben auf Stack A!
* Alle Zahlen mit `0` stehen jetzt **vor** allen Zahlen mit `1`, ohne dass ihre bisherige Sortierung kaputtgeht.

> **Schlauer Detail-Trick in deiner Schleife:**  
> Wenn du `pb(mode)` aufrufst, erhöhst du `idx_list` **nicht**, weil `mode->size_a` gleichzeitig um `1` schrumpft. So prüfst du jede Zahl auf Stack A genau einmal!

---

### 🎮 Mini-Beispiel zum Nachspielen (4 Zahlen: `[ 3, 1, 2, 0 ]`)

Wir übersetzen die Ränge ins Binärsystem (2 Bits reichen für `0` bis `3`):
* `3` = **`11`**
* `1` = **`01`**
* `2` = **`10`**
* `0` = **`00`**

Start: **`Stack A = [ 3 (11), 1 (01), 2 (10), 0 (00) ]`** | **`Stack B = leer`**

#### Durchgang 1: `idx_digit = 0` (wir schauen nur auf das **rechte** Bit)
* `3 (11)` $\rightarrow$ rechtes Bit ist **`1`** $\rightarrow$ bleibt in A (`ra`)
* `1 (01)` $\rightarrow$ rechtes Bit ist **`1`** $\rightarrow$ bleibt in A (`ra`)
* `2 (10)` $\rightarrow$ rechtes Bit ist **`0`** $\rightarrow$ ab nach B (`pb`)
* `0 (00)` $\rightarrow$ rechtes Bit ist **`0`** $\rightarrow$ ab nach B (`pb`)

Zwischenstand vor `pa`:
* **Stack A (alle mit `...1`):** `[ 3 (11), 1 (01) ]`
* **Stack B (alle mit `...0`):** `[ 0 (00), 2 (10) ]` *(0 liegt oben, weil 0 zuletzt gepusht wurde)*

Jetzt `pa` bis B leer ist (`0` zuerst nach A, dann `2` oben drauf):
* **Stack A nach Durchgang 1:** **`[ 2 (10), 0 (00), 3 (11), 1 (01) ]`**  
*(Alle geraden Zahlen stehen jetzt oben, alle ungeraden unten!)*

---

#### Durchgang 2: `idx_digit = 1` (wir schauen nur auf das **linke** Bit)
* `2 (10)` $\rightarrow$ linkes Bit ist **`1`** $\rightarrow$ bleibt in A (`ra`)
* `0 (00)` $\rightarrow$ linkes Bit ist **`0`** $\rightarrow$ ab nach B (`pb`)
* `3 (11)` $\rightarrow$ linkes Bit ist **`1`** $\rightarrow$ bleibt in A (`ra`)
* `1 (01)` $\rightarrow$ linkes Bit ist **`0`** $\rightarrow$ ab nach B (`pb`)

Zwischenstand vor `pa`:
* **Stack A (alle mit `1...`):** `[ 2 (10), 3 (11) ]`
* **Stack B (alle mit `0...`):** `[ 1 (01), 0 (00) ]`

Jetzt `pa` bis B leer ist (`1` zuerst nach A, dann `0` oben drauf):
* **Stack A nach Durchgang 2:** **`[ 0 (00), 1 (01), 2 (10), 3 (11) ]`**  
🎉 **Fertig sortiert!** `compute_disorder` gibt `0.0` zurück und beendet den Algorithmus.

---

### 💡 Kleiner Optimierungs-Tipp für deinen Code

Schau dir in `sort_complex` noch diese Zeile an:
```c
digits = count_digits_bin(find_longest_number(mode));
```
* `find_longest_number` sucht das größte Bit im rohen `cur->value` (z. B. `1000000` oder `-5`). Wenn eine **negative Zahl** dabei ist, macht `(unsigned int)value` daraus eine 32-Bit-Zahl (`digits = 32`).
* Deine Funktion `sort_inner` sortiert aber gar nicht `cur->value`, sondern **`cur->helper`** (die Ränge `0` bis `size - 1`)!
* Für `500` Zahlen ist der höchste Rang `499` (binär `111110011` = **9 Bits**). Dank `if (compute_disorder(*mode) == 0.0) break;` bricht dein Code zwar trotzdem nach 9 Runden ab, aber du kannst `find_longest_number` komplett weglassen und direkt schreiben:
  ```c
  digits = count_digits_bin(mode->size_a - 1);
  ```