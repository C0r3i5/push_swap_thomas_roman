# 🧭 Push_Swap Sortier-Dispatcher & Mini-Sorts (`sort_selector.c`) – Dummy-Guide (Der Verkehrsregler)

## 💡 Die Grundidee in 30 Sekunden

Bevor wir große Kanonen wie den Sanduhr- oder Radix/Turk-Algorithmus auffahren, schaut `sort_selector.c` zuerst, wie viel Arbeit überhaupt vor uns liegt und welche Strategie am besten passt:

1. **Chaos messen & Strategie wählen (`compute_disorder` + `resolve_algo`):** Wir berechnen den Unordnungsgrad (`0.0` bis `1.0`) und entscheiden, ob wir `SIMPLE`, `MEDIUM` oder `COMPLEX` nehmen (falls der Nutzer kein festes Flag erzwungen hat).
2. **Abkürzungen für Mini-Stapel (`sort_3` & `sort_4_5`):** Wenn die Liste schon sortiert ist (`disorder == 0.0`) oder nur `2` bis `5` Zahlen hat, lösen wir sie mit hartcodierten **Minimal-Zügen** (maximal 2 Züge bei 3 Zahlen!), statt einen komplexen Algorithmus anzuwerfen.
3. **Große Stapel weiterleiten (`start_sort`):** Ab `6` Zahlen schickt `start_sort` den Stack direkt an `sort_simple`, `sort_medium` oder `sort_complex`.

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: start_sort(mode)"]) --> Chaos["1. mode->disorder = compute_disorder(*mode)<br/>2. resolve_algo(mode)<br/>(SIMPLE, MEDIUM oder COMPLEX festlegen)"]
    Chaos --> Sorted{"disorder == 0.0<br/>oder size_a < 2?"}
    Sorted -- Ja --> Done(["Sofort fertig! (0 Operationen)"])

    Sorted -- Nein --> Size2{"size_a == 2?"}
    Size2 -- Ja --> Do2["sa(mode) (1 Zug)"] --> Done

    Size2 -- Nein --> Size3{"size_a == 3?"}
    Size3 -- Ja --> Do3["sort_3(mode) (max. 2 Züge)"] --> Done

    Size3 -- Nein --> Size5{"size_a <= 5?"}
    Size5 -- Ja --> Do5["sort_4_5(mode)<br/>Kleinste auf B schieben ──► sort_3 ──► pa"] --> Done

    Size5 -- Nein --> Dispatch{"Welches mode->used_algo?"}
    Dispatch -- SIMPLE --> RunS["sort_simple(mode) O(n²)"] --> Done
    Dispatch -- MEDIUM --> RunM["sort_medium(mode) O(n√n)"] --> Done
    Dispatch -- COMPLEX --> RunC["sort_complex(mode) O(n log n)"] --> Done
```

---

## 🔍 Die 4 Bausteine im Detail

### 1. `resolve_algo` – Die Strategie-Weiche

Zuerst prüft `resolve_algo`, ob der Nutzer ein Flag mitgegeben hat:
* War kein Flag angegeben (`NONE`), wird automatisch `ADAPTIVE` gesetzt.
* Wurde ein festes Flag erzwungen (`--simple`, `--medium`, `--complex`), übernimmt `used_algo` genau diesen Wunsch.
* Im **`ADAPTIVE`-Modus** entscheidet `mode->disorder`:

| Disorder-Wert | Gewähltes `used_algo` | Ziel-Komplexität |
| :--- | :---: | :---: |
| `disorder < 0.2` (fast sortiert) | `SIMPLE` | O(n²) |
| `0.2 <= disorder < 0.5` (halbwegs gemischt) | `MEDIUM` | \(O(n\sqrt{n})\) |
| `disorder >= 0.5` (stark durcheinander) | `COMPLEX` | \(O(n \log n)\) |

*(Wichtig: `resolve_algo` läuft **vor** dem `if (mode->disorder == 0.0)`-Check, damit `mode->used_algo` auch bei schon sortierten Listen sauber gesetzt ist, falls `--bench` aktiv ist!)*

---

### 2. `sort_3` – 3 Zahlen in maximal 2 Zügen sortieren

Bei genau 3 Zahlen (`a` = oben, `b` = mitte, `c` = unten) gibt es nur **6 mögliche Reihenfolgen**.
`sort_3` löst **alle** davon mit einer simplen 2-Schritt-Regel:

1. **Größte Zahl nach ganz unten (`c`) bringen:**
   * Liegt die größte Zahl **oben** (`a > b && a > c`) → **1x `ra`** dreht sie nach unten.
   * Liegt die größte Zahl in der **Mitte** (`b > a && b > c`) → **1x `rra`** zieht sie nach unten.
   * Liegt sie schon unten → nichts tun!
2. **Die oberen beiden Zahlen prüfen:**
   * Jetzt liegt das Maximum garantiert ganz unten. Falls oben noch `a > b` gilt → **1x `sa`** tauscht die beiden!

#### Alle 6 Fälle im Überblick:

| Start (`a, b, c`) | Schritt 1 (Max nach unten) | Danach | Schritt 2 (`a > b`?) | Ergebnis | Züge |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **`1, 2, 3`** | — | `1, 2, 3` | — | `1, 2, 3` | **0** |
| **`2, 1, 3`** | — | `2, 1, 3` | `sa` | `1, 2, 3` | **1** |
| **`3, 1, 2`** | `ra` (3 nach unten) | `1, 2, 3` | — | `1, 2, 3` | **1** |
| **`3, 2, 1`** | `ra` (3 nach unten) | `2, 1, 3` | `sa` | `1, 2, 3` | **2** |
| **`1, 3, 2`** | `rra` (3 nach unten) | `2, 1, 3` | `sa` | `1, 2, 3` | **2** |
| **`2, 3, 1`** | `rra` (3 nach unten) | `1, 2, 3` | — | `1, 2, 3` | **1** |

---

### 3. `get_min_pos` & `sort_4_5` – Der Kürzeste-Weg-Trick

Bei **4 oder 5 Zahlen** reduziert `sort_4_5` das Problem einfach auf `sort_3`:

1. **Kleinste Zahl suchen (`get_min_pos`):** Findet den 0-basierten Index (`0` bis `size_a - 1`) der kleinsten Zahl auf Stack A.
2. **Kürzesten Drehweg wählen:**
   ```text
   Stack A (5 Elemente):   [ Pos 0 ]  [ Pos 1 ]  [ Pos 2 ]  │  [ Pos 3 ]  [ Pos 4 ]
                            ◄────── obere Hälfte ───────►  │  ◄── untere Hälfte ──►
                                  ra (nach oben)            │    rra (rückwärts)
   ```
   * Liegt `min_pos <= size_a / 2` (obere Hälfte) → per `ra` nach oben drehen.
   * Liegt `min_pos > size_a / 2` (untere Hälfte) → rückwärts per `rra` nach oben drehen.
3. **Auf Stack B parken (`pb`):** Sobald die kleinste Zahl oben liegt, wandert sie mit `pb` auf Stack B. Bei 5 Zahlen passiert das zweimal (zuerst die kleinste, dann die zweitkleinste).
4. **Rest sortieren & zurückholen:** Die übrig gebliebenen 3 Zahlen werden mit `sort_3` sortiert, danach holen `pa`-Züge die geparkten kleinen Zahlen wieder exakt in richtiger Reihenfolge nach oben!

---

## 🎮 Mini-Beispiel: `sort_4_5` mit 5 Zahlen (`[ 4, 2, 5, 1, 3 ]`)

| Phase | Aktion | Stack A | Stack B | Erklärung |
| :--- | :--- | :---: | :---: | :--- |
| **Start** | — | `[4, 2, 5, 1, 3]` | `[]` | 5 Zahlen (`size_a = 5`) |
| **1. Min (`1`)** | `rra`, `rra`, `pb` | `[3, 4, 2, 5]` | `[1]` | `1` lag auf Pos `3` (`> 5/2`) → 2x `rra` ist schneller als 3x `ra` |
| **2. Min (`2`)** | `rra`, `rra`, `pb` | `[5, 3, 4]` | `[2, 1]` | `2` lag auf Pos `2` (`<= 4/2`) → 2x `ra` (oder `rra`), dann `pb` |
| **3. Rest (3)** | `sort_3` (`ra`) | `[3, 4, 5]` | `[2, 1]` | Die 3 verbliebenen Zahlen sind sortiert |
| **4. Zurück** | `pa`, `pa` | **`[1, 2, 3, 4, 5]`** | `[]` | `2` und `1` kommen in richtiger Reihenfolge zurück |
