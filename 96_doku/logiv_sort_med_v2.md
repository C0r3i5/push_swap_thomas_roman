# 🧠 Push_Swap Medium-Algorithmus – Dummy-Guide (Sanduhr / Sliding Window)

## 💡 Die Grundidee in 30 Sekunden

Stell dir vor, du hast 500 unsortierte Spielkarten auf **Stapel A** und willst sie sortiert auf **Stapel A** liegen haben (kleinste oben, größte unten).

Würdest du immer die kleinste Karte suchen, müsstest du 500-mal den ganzen Stapel durchwühlen – das dauert ewig.  
Stattdessen nutzen wir einen Trick in **3 Phasen**:

1. **Nummerieren (`normalize_stack`):** Wir geben jeder Zahl ihren echten Platz (von `0` bis `499`), egal wie krumm die Zahlen vorher waren.
2. **Die Sanduhr bauen (`push_window_to_b`):** Wir schieben alle Karten in einem Rutsch auf **Stapel B** – aber clever: Mittelgroße Karten bleiben **oben**, kleine wandern nach **unten**. Dadurch liegen am Ende die **größten Zahlen ganz oben und ganz unten** in Stapel B!
3. **Einsammeln (`pa`):** Da die größten Zahlen in Stapel B schon griffbereit an den Rändern liegen, holen wir sie der Reihe nach mit minimalen Drehungen zurück auf **Stapel A**.

---

## 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start([Start: sort_medium]) --> Norm["1. normalize_stack<br/>Jede Zahl bekommt ihren Rang (0 bis size-1)<br/>in node->helper"]
    Norm --> Range["2. get_range<br/>Fensterbreite festlegen<br/>(z.B. 15 bei 100 | 34 bei 500)"]
    Range --> Init["Zähler i = 0 setzen"]
    Init --> CheckA{"Ist Stack A<br/>noch voll?"}

    CheckA -- Ja --> Cond1{"Oberste Zahl on A:<br/>helper <= i ?"}
    Cond1 -- "Ja (sehr klein)" --> Act1["pb (nach B schieben)<br/>rb (in B nach unten drehen)<br/>i++"]
    Act1 --> CheckA

    Cond1 -- Nein --> Cond2{"Oberste Zahl on A:<br/>helper <= i + range ?"}
    Cond2 -- "Ja (passt ins Fenster)" --> Act2["pb (nach B schieben,<br/>bleibt oben liegen)<br/>i++"]
    Act2 --> CheckA

    Cond2 -- "Nein (noch zu groß)" --> Act3["ra (in A nach unten drehen,<br/>später nochmal prüfen)"]
    Act3 --> CheckA

    CheckA -- "Nein (A ist leer!)" --> CheckB{"Ist Stack B<br/>noch voll?"}
    CheckB -- Ja --> Back["find_max_pos_b: Größte Zahl in B suchen<br/>rotate_b_to_pos: Per rb oder rrb nach oben drehen<br/>pa: Zurück auf Stack A legen"]
    Back --> CheckB

    CheckB -- "Nein (B ist leer!)" --> Ende([Fertig: Stack A ist aufsteigend sortiert!])
```

---

## 🔍 Die 3 Phasen im Detail

### Phase 1: `normalize_stack` – Hässliche Zahlen in Ränge übersetzen

Dem Sortier-Algorithmus ist es völlig egal, ob deine Zahlen `-9482`, `42` und `100000` heißen – wichtig ist nur, **wer größer als wer ist**. Deshalb zählt `normalize_stack` für jede Zahl, wie viele Zahlen kleiner sind, und speichert diesen Platz in `node->helper`:

```text
Echte Werte (value):   [ -500 ]   [ 999 ]   [  12 ]   [  84 ]
                          │          │         │         │
                          ▼          ▼         ▼         ▼
Ränge (helper):        [   0  ]   [  3  ]   [  1  ]   [  2  ]
                       (Kleinste) (Größte)
```

---

### Phase 2: `push_window_to_b` – Das Türsteher-Prinzip & die Sanduhr

Stell dir `push_window_to_b` wie einen **Türsteher vor einem Club (Stack B)** vor:
* **`i`** ist der Zähler, wie viele Leute schon im Club sind (startet bei `0` und wächst mit jedem `pb` um `+1`).
* **`range`** ist die Toleranz des Türstehers (z. B. `34` bei 500 Zahlen).

Für die oberste Zahl auf **Stack A** gibt es genau **3 Fälle**:

1. **`helper <= i` (VIP / Sehr kleine Zahl):**  
   Darf sofort rein (`pb`) und wird direkt auf die Tanzfläche nach ganz unten geschickt (`rb`). Danach `i++`.
2. **`helper <= i + range` (Passt ins aktuelle Fenster):**  
   Darf rein (`pb`) und bleibt vorne an der Bar (oben auf Stack B) stehen. Danach `i++`.
3. **`helper > i + range` (Noch zu groß):**  
   Muss draußen warten! Sie wird ans Ende der Schlange geschickt (`ra`) und kommt später dran, wenn `i` gewachsen ist.

#### Warum entsteht dabei eine Sanduhr auf Stack B?
Weil `i` immer größer wird, wandern am Anfang die **kleinen** Zahlen rein und werden nach unten gedrückt, während am Ende fast nur noch **große** Zahlen übrig sind:

```text
So sieht Stack B aus, wenn Stack A leer ist (Sanduhr-Form):

   OBEN (Top)  ──►  [ 485 ]  ◄── Große Zahlen (blieben oben liegen)
                    [ 410 ]
                    [ 230 ]  ◄── Mittlere Zahlen
                    [  12 ]  ◄── Kleinste Zahlen (sitzen in der Mitte!)
                    [ 195 ]
                    [ 390 ]
   UNTEN (Bot) ──►  [ 499 ]  ◄── Große Zahlen (wurden mit rb nach unten gedreht)
```

---

### 🎮 Mini-Beispiel zum Nachspielen (6 Zahlen, `range = 2`)

Start: **`Stack A = [ 3, 0, 5, 1, 4, 2 ]`** | **`Stack B = leer`** | **`i = 0`** | **`range = 2`**

| Schritt | Top von A | Fenster (`i` bis `i+2`) | Entscheidung | Aktion | Stack A danach | Stack B danach |
| :--- | :---: | :---: | :--- | :--- | :--- | :--- |
| **1** | `3` | `0` bis `2` | `3 > 2` (zu groß) | `ra` | `[0, 5, 1, 4, 2, 3]` | `[]` |
| **2** | `0` | `0` bis `2` | `0 <= 0` (klein!) | `pb` + `rb`, `i=1` | `[5, 1, 4, 2, 3]` | `[0]` |
| **3** | `5` | `1` bis `3` | `5 > 3` (zu groß) | `ra` | `[1, 4, 2, 3, 5]` | `[0]` |
| **4** | `1` | `1` bis `3` | `1 <= 1` (klein!) | `pb` + `rb`, `i=2` | `[4, 2, 3, 5]` | `[0, 1]` |
| **5** | `4` | `2` bis `4` | `4 <= 4` (Fenster!) | `pb`, `i=3` | `[2, 3, 5]` | `[4, 0, 1]` |
| **6** | `2` | `3` bis `5` | `2 <= 3` (klein!) | `pb` + `rb`, `i=4` | `[3, 5]` | `[4, 0, 1, 2]` |
| **7** | `3` | `4` bis `6` | `3 <= 4` (klein!) | `pb` + `rb`, `i=5` | `[5]` | `[4, 0, 1, 2, 3]` |
| **8** | `5` | `5` bis `7` | `5 <= 5` (klein!) | `pb` + `rb`, `i=6` | `[]` | **`[4, 0, 1, 2, 3, 5]`** |

👉 **Schau dir Stack B am Ende an:** `[ 4, 0, 1, 2, 3, 5 ]`  
Die beiden größten Zahlen (`5` und `4`) liegen **ganz unten** (`5`) und **ganz oben** (`4`)!

---

### Phase 3: Zurück nach A (`find_max_pos_b` + `pa`)

Jetzt läuft die letzte Schleife in `sort_medium`:

```c
while (mode->head_b != NULL)
{
    rotate_b_to_pos(mode, find_max_pos_b(mode));
    pa(mode);
}
```

1. `find_max_pos_b` sucht die größte Zahl in Stack B (z. B. die `5` ganz unten).
2. `rotate_b_to_pos` merkt, dass die `5` in der unteren Hälfte liegt, macht **1-mal `rrb`** (statt 5-mal `rb`!) und holt sie nach ganz oben.
3. `pa` schiebt die `5` auf Stack A.
4. Als Nächstes ist die `4` dran – die liegt schon ganz oben (`0` Rotationen!) und wandert mit `pa` direkt auf die `5`.

**Ergebnis:** Auf Stack A liegt `[ 0, 1, 2, 3, 4, 5 ]` – perfekt aufsteigend sortiert und mit einem Bruchteil der Operationen!