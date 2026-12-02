# 🧭 Push_Swap Radix-Sort (`sort_complex.c`) – Dummy-Guide (Der Binär-Sortierer)

## 💡 Die Grundidee in 30 Sekunden

Wenn der Stack groß und stark durchmischt ist (`COMPLEX`), nutzt `sort_complex.c` den **binären Radix-Sort** (\(O(n \log n)\)), um alle Zahlen Bit für Bit in zwei Körbe (Stack A und Stack B) zu sortieren:

1. **Zahlen vereinfachen (`calculate_rank`):** Statt mit negativen oder riesigen `int`-Werten zu hantieren, bekommt jede Zahl ihren **Rang** (`0` bis `size_a - 1`) in `cur->helper`.
2. **Bit-Länge bestimmen (`count_digits_bin`):** Wir zählen, wie viele Binärstellen der höchste Rang (`size_a - 1`) maximal hat – so wissen wir, wie viele Durchläufe wir brauchen.
3. **Bit für Bit aufteilen & einsammeln (`sort_inner` + `get_digits_bin`):** Von rechts nach links (kleinstes Bit bis größtes Bit) schieben wir alle Zahlen mit einer **`0`** an der aktuellen Bit-Position nach **Stack B (`pb`)** und lassen alle mit einer **`1`** auf **Stack A (`ra`)**. Danach wandert alles von B zurück nach A (`pa`). Sobald `disorder == 0.0` erreicht ist, brechen wir vorzeitig ab!

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: sort_complex(mode)"]) --> Rank["1. calculate_rank(mode)<br/>Jeder Zahl Rang 0 .. (n-1) in helper geben"]
    Rank --> Digits["2. digits = count_digits_bin(size_a - 1)<br/>Maximale Bit-Anzahl berechnen"]
    Digits --> Loop{"idx_digit < digits?"}

    Loop -- Nein --> Done(["Fertig! Stack A ist sortiert"])
    Loop -- Ja --> Inner["sort_inner(mode, idx_digit):<br/>Alle Elemente von Stack A prüfen"]

    Inner --> BitCheck{"Bit an idx_digit == 0?"}
    BitCheck -- "Ja (0)" --> PushB["pb(mode)<br/>Auf Stack B parken"]
    BitCheck -- "Nein (1)" --> RotA["ra(mode) & idx_list++<br/>Auf Stack A nach unten drehen"]

    PushB --> NextElem{"Noch Elemente<br/>auf A ungeprüft?"}
    RotA --> NextElem
    NextElem -- Ja --> BitCheck

    NextElem -- Nein --> PushBack["Solange size_b > 0:<br/>pa(mode) (Alles zurück auf A)"]
    PushBack --> EarlyExit{"compute_disorder(*mode) == 0.0?"}
    EarlyExit -- Ja --> Done
    EarlyExit -- Nein --> IncDigit["idx_digit++"] --> Loop