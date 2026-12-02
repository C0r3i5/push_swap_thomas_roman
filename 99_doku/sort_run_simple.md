# 🧭 Push_Swap Selection-Sort (`sort_simple.c`) – Dummy-Guide (Der Minimum-Sammler)

## 💡 Die Grundidee in 30 Sekunden

Wenn die Liste schon fast sortiert ist (`disorder < 0.2`) oder explizit `--simple` gewählt wurde, nutzt `sort_simple.c` eine klassische **Minimum-Extraktion (Selection Sort)** in \(O(n^2)\):

1. **Kleinste Zahl aufspüren (`find_min_pos_a`):** Wir laufen einmal von oben nach unten durch Stack A und merken uns den 0-basierten Index (`0` bis `size_a - 1`) des kleinsten Werts.
2. **Auf kürzestem Weg nach Stack B schieben (`push_min_to_b`):** `rotate_to_pos` dreht die kleinste Zahl per `ra` (obere Hälfte) oder `rra` (untere Hälfte) an die Spitze und parkt sie mit `pb` auf Stack B.
3. **Alles einsammeln (`sort_simple`):** Das wiederholen wir, bis nur noch **1 Element** (das größte!) auf Stack A übrig ist. Danach holen wir mit `pa` alle Zahlen von Stack B zurück – da die kleinsten zuerst geparkt wurden, liegen die größeren auf B oben und kommen perfekt sortiert nach A!

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: sort_simple(mode)"]) --> LoopA{"mode->size_a > 1?"}

    LoopA -- Ja --> FindMin["1. pos = find_min_pos_a(mode)<br/>Index der kleinsten Zahl auf A suchen"]
    FindMin --> RotTop["2. rotate_to_pos(mode, pos)<br/>Per ra (oben) oder rra (unten) nach oben drehen"]
    RotTop --> PushB["3. pb(mode)<br/>Kleinste Zahl auf Stack B parken"]
    PushB --> LoopA

    LoopA -- "Nein (nur Maximum auf A)" --> LoopB{"mode->size_b > 0?"}
    LoopB -- Ja --> PushA["pa(mode)<br/>Zahlen absteigend von B nach A zurückholen"]
    PushA --> LoopB

    LoopB -- Nein --> Done(["Fertig! Stack A ist aufsteigend sortiert"])