# 🔗 Push_Swap Listen-Management (`node_functions.c`) – Dummy-Guide (Der Ring-Baumeister)

## 💡 Die Grundidee in 30 Sekunden

In `push_swap` sind beide Stacks (`A` und `B`) keine starren Arrays, sondern **doppelt verkettete Ringe (Circular Doubly-Linked Lists)**. Jeder Knoten (`t_node`) kennt seinen Vorgänger (`top`) und seinen Nachfolger (`bottom`) – und der letzte Knoten zeigt direkt wieder auf den ersten!

Warum ist das so praktisch? Weil das Drehen (`ra` / `rra`) nur einen einzigen Zeiger verschiebt, statt alle 500 Zahlen im Speicher umzukopieren.
Deine 4 Funktionen in `node_functions.c` bauen diesen Ring auf und messen das Chaos:

1. **Knoten bauen (`new_node`):** Erschafft ein einzelnes Kettenglied, das im ersten Moment noch auf sich selbst zeigt.
2. **Duplikate jagen (`find_dub`):** Läuft einmal im Kreis durch den Ring und prüft, ob die Zahl schon drinsteckt.
3. **In den Ring einhängen (`append_unique`):** Fügt den neuen Knoten blitzschnell in O(1) ganz hinten ein – aber nur, wenn `find_dub` grünes Licht gibt!
4. **Chaos-Faktor messen (`compute_disorder`):** Vergleicht alle Zahlenpaare im Ring und berechnet einen Wert zwischen `0.0` (perfekt sortiert) und `1.0` (komplett verkehrt herum).

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: append_unique(lst_a, node, mode)"]) --> Empty{"Ist Liste noch leer<br/>(*lst_a == NULL)?"}

    Empty -- Ja --> First["1. Ersten Ring-Knoten setzen:<br/>mode->head_a = node<br/>node->top = node & bottom = node<br/>size_a = 1"]
    First --> RetOk(["return (0) (Erfolg)"])

    Empty -- Nein --> Dup{"2. find_dub(lst_a, node->value)<br/>Existiert der Wert schon?"}
    Dup -- "Ja (== 1)" --> RetErr(["return (-1) (Duplikat-Fehler!)"])

    Dup -- "Nein (== 0)" --> Link["3. Knoten hinten einhängen (O(1)):<br/>last = node_start->top<br/>4 Zeiger neu verknüpfen<br/>mode->size_a += 1"]
    Link --> RetOk

    subgraph Chaos ["Später nach dem Einlesen: compute_disorder(mode)"]
        DStart(["Start: compute_disorder"]) --> DCheck{"size_a < 2?"}
        DCheck -- Ja --> DZero(["return (0.0)"])
        DCheck -- Nein --> DPairs["Alle Paare (node_1, node_2) vergleichen:<br/>Wenn node_1->value > node_2->value ──► mistakes++"]
        DPairs --> DCalc(["return (mistakes / total_pairs)"])
    end
```

---

## 🔍 Die 4 Funktionen im Detail

### 1. `new_node` – Das einzelne Kettenglied

Wenn eine neue Zahl eingelesen wird, reserviert `new_node` Speicher mit `malloc` und biegt beide Zeiger auf den Knoten selbst zurück. So entstehen niemals uninitialisierte `NULL`-Zeiger:

```text
        ┌──────── top ────────┐
        ▼                     │
   ┌─────────────────────────────┐
   │  value: 42                  │
   │  top: self  |  bottom: self │
   └─────────────────────────────┘
        │                     ▲
        └─────── bottom ──────┘
```

---

### 2. `find_dub` – Der Kreis-Kontrolleur

Da unsere Liste ein **geschlossener Ring** ist (es gibt kein `NULL` am Ende!), würde eine normale `while (curr != NULL)`-Schleife unendlich weiterlaufen.
Deshalb merkt sich `find_dub` den Startpunkt (`node_start`):

1. Prüft zuerst direkt `node_start->value == value`.
2. Setzt `node_current = node_start->bottom` und läuft so lange weiter, bis `node_current == node_start` wieder den Anfang erreicht hat.
3. Findet sie die Zahl → `return (1)` (Duplikat!). Kommt sie ohne Treffer herum → `return (0)` (eindeutig!).

---

### 3. `append_unique` – Die 4-Zeiger-Operation in O(1)

Dank des Rings liegt der **letzte Knoten** (`node_current_last`) immer direkt bei `node_start->top` – wir müssen also **nicht** durch die ganze Liste laufen, um das Ende zu finden!

Um den neuen `node` zwischen `last` und `start` einzuklinken, werden genau **4 Zeiger** umgehängt:

```text
VORHER:   ... ◄──► [ last ] ◄════════════► [ start (head_a) ] ◄──► ...

NACHHER:  ... ◄──► [ last ] ◄──(1 & 3)──► [ NEW NODE ] ◄──(2 & 4)──► [ start ] ◄──► ...
```

| Schritt | Code-Zeile | Was passiert? |
| :---: | :--- | :--- |
| **1** | `node_current_last->bottom = node;` | Der bisherige Letzte zeigt nach unten auf den neuen Knoten. |
| **2** | `node_start->top = node;` | Der Anfang zeigt nach oben (rückwärts) auf den neuen Knoten. |
| **3** | `node->top = node_current_last;` | Der neue Knoten zeigt nach oben auf den bisherigen Letzten. |
| **4** | `node->bottom = node_start;` | Der neue Knoten schließt den Ring nach unten zum Anfang. |

*(Sonderfall: War `*lst_a == NULL`, wird `node` einfach selbst als erster Ein-Element-Ring eingetragen und `size_a = 1` gesetzt.)*

---

### 4. `compute_disorder` – Der Chaos-Detektor

Bevor `sort_selector` entscheidet, welcher Algorithmus laufen soll, misst `compute_disorder`, wie stark Stack A durcheinander ist.
Dafür vergleicht es **jedes Element mit jedem nachfolgenden Element** (Inversionen):

* **Gesamtzahl aller Paare:**
  $$\text{total\_pairs} = \frac{n \cdot (n - 1)}{2}$$
* **Fehler (`mistakes`):** Jedes Mal, wenn eine größere Zahl **vor** einer kleineren Zahl steht (`node_current_1->value > node_current_2->value`), zählt `mistakes` um `+1` hoch.

---

## 🎮 Mini-Beispiel: Chaos-Berechnung (`[ 3, 1, 2 ]`)

Bei **`n = 3`** Zahlen gibt es genau `3 * 2 / 2 = 3` mögliche Paare:

| Paar (`node_1` vs. `node_2`) | Bedingung (`node_1 > node_2`) | Fehler? |
| :--- | :---: | :---: |
| **`3` vs. `1`** | `3 > 1` | ✅ `mistakes = 1` |
| **`3` vs. `2`** | `3 > 2` | ✅ `mistakes = 2` |
| **`1` vs. `2`** | `1 > 2` (falsch) | ❌ bleibt `2` |

👉 **Ergebnis:** `2 / 3 = 0.6666...` (`66.67%` Disorder) → `disorder >= 0.5` → `push_swap` wählt automatisch den **Complex-Algorithmus** ($O(n \log n)$)!
