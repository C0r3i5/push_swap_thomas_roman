# 📊 Push_Swap Benchmark-Ausgabe (`bench.c`) – Dummy-Guide (Der Flugschreiber)

## 💡 Die Grundidee in 30 Sekunden

Wenn `push_swap` läuft, gibt es alle Sortier-Befehle (`sa`, `pb`, `ra`, …) auf **Kanal 1 (`stdout`)** aus, damit der `checker` sie lesen kann. Würden wir dort auch Statistiken hineinschreiben, würde der `checker` sofort mit `Error` abbrechen!

Deshalb arbeitet `bench.c` wie ein **Flugschreiber (Blackbox)** auf dem zweiten Kanal – **`stderr` (File Descriptor `2`)**:

1. **Nur auf Anfrage (`bench_active`):** Wenn das Flag `--bench` nicht gesetzt wurde, passiert gar nichts.
2. **Kommazahl ohne `printf("%f")` (`print_disorder`):** Da unser `ft_printf` keine Floats (`double`) kann, rechnen wir den Wert mit einem Ganzzahl-Trick auf 2 Nachkommastellen um.
3. **Strategie & Zähler ausgeben (`print_strategy` + `print_operators`):** Wir zeigen an, welche Strategie gewählt wurde, wie viele Züge insgesamt nötig waren und wie oft jede einzelne Operation ausgeführt wurde.

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: print_bench(mode)"]) --> Check{"Ist mode.bench_active<br/>aktiv (!= 0)?"}
    Check -- Nein --> EndSkip(["Sofort beenden (return)"])

    Check -- Ja --> Total["1. total berechnen<br/>Summe aller 11 Operations-Zähler<br/>(sa bis rrr)"]
    Total --> Disorder["2. print_disorder(mode.disorder)<br/>Double in Prozent mit 2 Nachkommastellen<br/>auf fd 2 ausgeben"]
    Disorder --> Strat{"3. print_strategy(mode)<br/>Was steht in mode.algo?"}

    Strat -- "SIMPLE / MEDIUM / COMPLEX" --> Fixed["Name + print_complexity(mode.algo)<br/>auf fd 2 ausgeben"]
    Strat -- "ADAPTIVE" --> Adapt["'Adaptive / ' + print_complexity(mode.used_algo)<br/>auf fd 2 ausgeben"]

    Fixed --> Ops["4. print_operators (fd 2)<br/>Zeile 1: total_ops<br/>Zeile 2: sa, sb, ss, pa, pb<br/>Zeile 3: ra, rb, rr, rra, rrb, rrr"]
    Adapt --> Ops

    Ops --> End(["Fertig: Alle 5 Bench-Zeilen auf stderr"])
```

---

## 🔍 Die 4 Tricks im Detail

### 1. Warum alles auf File Descriptor `2` (`stderr`) geschrieben wird

In Linux/C hat jedes Programm standardmäßig zwei getrennte Text-Kanäle:

```text
push_swap
  ├── fd 1 (stdout) ──► "pb\nra\nsa\npa\n"       ──► geht an ./checker_linux
  └── fd 2 (stderr) ──► "[bench] disorder: ..."  ──► erscheint im Terminal (oder 2> bench.txt)
```

Deshalb steht bei jedem `ft_putstr_fd(..., 2)` und `ft_putnbr_fd(..., 2)` am Ende die **`2`** – so bleiben Sortierbefehle und Statistik sauber getrennt.

---

### 2. `print_disorder` – Kommazahlen ohne Float-Printf

`mode.disorder` ist ein `double` zwischen `0.0` und `1.0` (z. B. `0.49934`). Da `ft_putnbr_fd` nur Ganzzahlen (`int`) drucken kann, nutzt `print_disorder` einen cleveren Skalierungs-Trick:

```text
Beispiel: disorder = 0.49934

1. Mit 10000 multiplizieren & runden (+ 0.5):
   0.49934 * 10000.0 + 0.5  =  4993.9  ──► als size_t: 4993

2. Vorkommastellen ( / 100 ):
   4993 / 100  =  49

3. Nachkommastellen ( % 100 ):
   4993 % 100  =  93   ──► Ausgabe: "49.93%"
```

* **Wichtiger Sonderfall (führende Null bei Nachkommastellen):**
  Wäre `disorder_percent = 504` (`5.04%`), ergibt `504 % 100` nur `4` (nicht `04`!).
  Deshalb prüft `if (disorder_percent % 100 < 10)` und druckt vorher eine `'0'`, damit aus `5.4%` korrekt **`5.04%`** wird.

---

### 3. `print_strategy` & `print_complexity` – Gewünscht vs. Tatsächlich genutzt

In `t_mode` gibt es zwei Strategie-Felder:
* **`mode.algo`**: Was der User per Flag verlangt hat (`SIMPLE`, `MEDIUM`, `COMPLEX` oder `ADAPTIVE`).
* **`mode.used_algo`**: Welcher Algorithmus am Ende wirklich gelaufen ist.

| Fall | `mode.algo` | Ausgabe in `[bench] strategy:` | Woher kommt die Komplexität? |
| :--- | :--- | :--- | :--- |
| **Festes Flag** | `SIMPLE` | `Simple / O(n^2)` | Direkt aus `mode.algo` |
| **Festes Flag** | `MEDIUM` | `Medium / O(n*sqrt(n))` | Direkt aus `mode.algo` |
| **Festes Flag** | `COMPLEX` | `Complex / O(n log n)` | Direkt aus `mode.algo` |
| **Auto-Modus** | `ADAPTIVE` | `Adaptive / O(n*sqrt(n))` *(Beispiel)* | Aus **`mode.used_algo`** (zeigt, wofür sich Adaptive entschieden hat!) |

---

### 4. `print_operators` – Der Zähler-Baustein

Statt 12-mal `ft_putstr_fd` und `ft_putnbr_fd` hintereinander zu schreiben, kapselt `print_operators(name, count)` Label + Zahl in einer Mini-Funktion und baut damit die 3 Statistik-Zeilen zusammen:

```text
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n*sqrt(n))
[bench] total_ops: 7997
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 4840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0
```

---

## 🎮 Mini-Beispiel: Testen im Terminal

So kannst du die Ausgabe beim Evaluieren getrennt prüfen:

```bash
# 1. Bench-Ausgabe live im Terminal ansehen, während der Checker prüft:
ARG="4 67 3 87 23"; ./push_swap --bench \(ARG \vert{} ./checker_linux\)ARG

# 2. Bench-Ausgabe (fd 2) in eine Datei umleiten und prüfen:
ARG="4 67 3 87 23"; ./push_swap --bench \(ARG 2> bench.txt \vert{} ./checker_linux\)ARG
cat bench.txt
```
