# 🧭 Push_Swap Sanduhr-Sort (`sort_medium.c`) – Dummy-Guide (Der Chunk- & Sanduhr-Bauer)

## 💡 Die Grundidee in 30 Sekunden

Wenn der Stack mittelstark durchmischt ist (`0.2 <= disorder < 0.5`) oder `--medium` gewählt wurde, nutzt `sort_medium.c` den **Sanduhr-Algorithmus (Sliding Window / Chunk Sort)** in \(O(n\sqrt{n})\):

1. **Zahlen blitzschnell in Ränge übersetzen (`normalize_stack` + `ft_sort_int_array` + `rank_of`):** Wir kopieren alle Werte in ein Array, sortieren es mit einem eigenen **Insertion Sort** (`ft_sort_int_array`) und suchen für jeden Knoten per **Binärsuche** seinen Rang (`0` bis `size - 1`) in `node->helper`.
2. **Fenstergröße berechnen (`get_range`):** Wir bestimmen die optimale Fensterbreite `range` als aufgerundete Quadratwurzel ($\lceil\sqrt{n}\rceil$) – z. B. `10` bei 100 Zahlen oder `23` bei 500 Zahlen.
3. **Sanduhr auf Stack B bauen (`push_window_to_b`):** Ein gleitendes Fenster (`[i, i + range]`) schaufelt alle Zahlen von A nach B: Sehr kleine Zahlen wandern nach unten (`pb` + `rb`), mittlere bleiben oben (`pb`), zu große warten auf A (`ra`). Dadurch entsteht auf B eine **Sanduhr-Form** (große Zahlen an beiden Enden, kleine in der Mitte).
4. **Maximalwerte einsammeln (`sort_medium`):** Da die größten Zahlen auf B immer ganz oben oder ganz unten liegen, holen wir sie mit minimalen Drehungen (`rotate_b_to_pos`) und `pa` der Reihe nach zurück nach A!

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start(["Start: sort_medium(mode)"]) --> Norm["1. normalize_stack(head_a, size)<br/>Kopieren ──► ft_sort_int_array ──► Binärsuche (rank_of)"]
    Norm --> Range["2. range = get_range(size)<br/>Fensterbreite ⌈√size⌉ berechnen"]
    Range --> PushWin["3. push_window_to_b(mode, range)<br/>Gleitendes Fenster baut Sanduhr auf B"]

    PushWin --> LoopB{"mode->head_b != NULL?"}
    LoopB -- Ja --> FindMax["pos = find_max_pos_b(mode)<br/>Größten Rang auf B suchen"]
    FindMax --> RotB["rotate_b_to_pos(mode, pos)<br/>Per rb oder rrb nach oben drehen"]
    RotB --> PushA["pa(mode)<br/>Zurück auf Stack A legen"]
    PushA --> LoopB

    LoopB -- Nein --> Done(["Fertig! Stack A ist aufsteigend sortiert"])