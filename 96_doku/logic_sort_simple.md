# 🧠 Push_Swap Simple-Algorithmus – Dummy-Guide (Bubble Sort & Min-Extraction)

## 💡 Teil 1: Dein aktueller Ansatz (Bubble Sort auf Stack A)

### Die Grundidee in 30 Sekunden

Dein aktueller Code ist der klassische **Bubble Sort** (Luftblasen-Sortierung), übersetzt auf einen einzigen Stapel (**Stack A**):

* **Das Ziel:** Die größte Zahl soll wie ein schwerer Stein bis ganz nach **unten** sinken, während kleine Zahlen nach **oben** steigen.
* **Das Problem auf einem Stack:** Du kannst direkt nur die **obersten beiden Karten** vergleichen und vertauschen (`sa`).
* **Dein Trick:** Du vergleichst oben, tauschst bei Bedarf (`sa`) und schiebst die oberste Karte mit `ra` nach ganz unten. So drehst du den kompletten Stapel einmal um **360° im Kreis**, bis jedes benachbarte Zahlenpaar einmal oben an dir vorbeigekommen ist.

---

### 🗺️ Grafischer Ablauf (Flowchart)

```mermaid
flowchart TD
    Start([Start: sort_simple]) --> OuterInit["Äußere Schleife: Runde 0 bis size_a - 2<br/>(count_array_loop1)"]
    OuterInit --> OuterCheck{"Noch eine Runde<br/>nötig?"}
    OuterCheck -- Nein --> Ende([Fertig: Stack A ist sortiert!])

    OuterCheck -- Ja --> ResetSwap["swapped = 0 setzen<br/>Innere Schleife starten (count_array_loop2 = 0)"]
    ResetSwap --> InnerCheck{"count_array_loop2 < size_a - 1 ?"}

    InnerCheck -- Ja --> Compare{"Oberste Zahl > Zweite Zahl?<br/>(head_a->value > head_a->bottom->value)"}
    Compare -- Ja --> DoSwap["sa (oberste zwei tauschen)<br/>swapped = 1 merken"]
    DoSwap --> DoRot["ra (Stapel 1 Schritt nach unten drehen)<br/>count_array_loop2++"]
    Compare -- Nein --> DoRot
    DoRot --> InnerCheck

    InnerCheck -- "Nein (Runde durch)" --> ExtraRA["Extra ra!<br/>(360°-Kreis schließen, damit wieder<br/>die richtige Zahl oben liegt)"]
    ExtraRA --> CheckSwapped{"Wurde in dieser Runde<br/>getauscht (swapped == 1)?"}
    CheckSwapped -- "Nein (swapped == 0)" --> Ende
    CheckSwapped -- Ja --> OuterCheck
```

---

### 🔍 Warum steht da am Ende der inneren Schleife noch ein extra `ra(mode)`?

Das ist der entscheidende Kniff in deinem Code:
* Bei `size_a = 4` Zahlen gibt es nur **3 Nachbar-Paare** (1–2, 2–3, 3–4).
* Deshalb läuft deine innere Schleife `3`-mal (`size_a - 1`) und macht `3`-mal `ra`.
* Nach 3 Drehungen fehlt aber genau **1 Schritt zur vollen 360°-Drehung** – die ursprünglich letzte Zahl liegt jetzt oben.
* Durch das **zusätzliche `ra(mode)`** nach der inneren Schleife rutscht diese Zahl noch nach unten, und dein Stapel steht wieder in der Ausgangsposition (nur dass die größte Zahl jetzt ganz unten parkt).

---

### 🎮 Mini-Beispiel zum Nachspielen (`Stack A = [ 3, 1, 2 ]`)

Schau dir an, wie viele Schritte dein Code schon für **nur 3 Zahlen** braucht:

#### Runde 1 (`count_array_loop1 = 0`, `swapped = 0`)
1. **Vergleich 1 (`3` vs `1`):** `3 > 1` stimmt $\rightarrow$ **`sa`** (`[1, 3, 2]`, `swapped = 1`), dann **`ra`** $\rightarrow$ `[3, 2, 1]`
2. **Vergleich 2 (`3` vs `2`):** `3 > 2` stimmt $\rightarrow$ **`sa`** (`[2, 3, 1]`, `swapped = 1`), dann **`ra`** $\rightarrow$ `[3, 1, 2]`
3. **Extra-Drehung nach der Schleife:** **`ra`** $\rightarrow$ **`[1, 2, 3]`** *(Die `3` liegt jetzt ganz unten!)*

#### Runde 2 (`count_array_loop1 = 1`, `swapped = 0` – reine Kontrollrunde!)
4. **Vergleich 1 (`1` vs `2`):** `1 > 2` falsch $\rightarrow$ **`ra`** $\rightarrow$ `[2, 3, 1]`
5. **Vergleich 2 (`2` vs `3`):** `2 > 3` falsch $\rightarrow$ **`ra`** $\rightarrow$ `[3, 1, 2]`
6. **Extra-Drehung nach der Schleife:** **`ra`** $\rightarrow$ **`[1, 2, 3]`**
7. `swapped` ist `0` geblieben $\rightarrow$ **`break`**!

👉 **Ergebnis:** Für **3 Zahlen** hat dein Code **8 Operationen** verbraucht.

---

## ⚖️ Teil 2: Warum der Bubble Sort in der 42-Eval scheitert

Deine Implementierung ist logisch **richtig**, verbraucht aber für die 42-Evaluation **viel zu viele Operationen**:

* **Bei 3 Zahlen:** Dein Code braucht bis zu **8 Operationen** (übliches Eval-Limit: maximal **2–3**).
* **Bei 5 Zahlen:** Dein Code braucht typischerweise **25–30 Operationen** (übliches Eval-Limit: maximal **12**).
* **Bei 100 Zahlen:** Dein Code braucht meist **12.000–15.000 Operationen** (selbst ein einfacher $O(n^2)$-Algorithmus sollte hier bei **ca. 1.400** liegen).

### Die 4 Bremsen in deinem Bubble Sort:
1. **Du drehst jedes Mal den kompletten Stapel (`size_a - 1`):** Nach 50 Runden liegen unten schon 50 fertig sortierte Zahlen. Trotzdem dreht dein Code in Runde 51 wieder durch alle 100 Zahlen hindurch, statt den sortierten Teil in Ruhe zu lassen.
2. **Kein Rückwärtsgang (`rra`):** Du nutzt nur `ra`. Um eine Zahl nahe am Ende nach oben zu holen, drehst du den ganzen Stapel vorwärts durch.
3. **Stack B bleibt komplett ungenutzt:** Du sortierst alles auf engstem Raum auf Stack A, statt Stack B als Zwischenspeicher zu nutzen.
4. **Edge-Case bei leerem Stack (`size_a == 0`):** Da `size_a` vom Typ `size_t` (unsigned) ist, führt `mode->size_a - 1` bei `0` Elementen zu einem Integer-Underflow (`SIZE_MAX`) und einer Endlosschleife.

---

## 🚀 Teil 3: Die bessere $O(n^2)$-Lösung (Selection Sort / Min-Extraction)

Das Prinzip bleibt ein leicht verständlicher $O(n^2)$-Algorithmus, nutzt aber **Stack B** und **`rra`** – und drückt die Operationen auf einen Bruchteil:

1. Suche in **Stack A** die **kleinste Zahl** (`find_min_pos_a`).
2. Drehe sie auf dem **kürzesten Weg** nach oben (obere Hälfte $\rightarrow$ `ra`, untere Hälfte $\rightarrow$ `rra`) und schiebe sie mit **`pb`** auf **Stack B**.
3. Wiederhole das, bis nur noch **3 Zahlen** in Stack A übrig sind. Sortiere diese 3 Zahlen in maximal **2 Zügen** (`sort_three`).
4. Schiebe alle Zahlen von Stack B mit **`pa`** zurück nach Stack A.

### Operationen-Vergleich (Richtwerte)

| Anzahl Zahlen | Dein Bubble Sort | Min-Extraction (Selection Sort) | Übliches 42-Eval-Ziel |
| :--- | :---: | :---: | :---: |
| **3 Zahlen** | ~8 Ops | **max. 2 Ops** | $\le 3$ Ops |
| **5 Zahlen** | ~25–30 Ops | **ca. 9–11 Ops** | $\le 12$ Ops |
| **100 Zahlen** | ~12.000–15.000 Ops | **ca. 1.400 Ops** | Deutlich im Rahmen |

---

### 💻 Norm-konformer C-Code für `sort_simple`

```c
static void	sort_three(t_mode *mode)
{
	int	a;
	int	b;
	int	c;

	a = mode->head_a->value;
	b = mode->head_a->bottom->value;
	c = mode->head_a->bottom->bottom->value;
	if (a > b && b < c && a < c)
		sa(mode);
	else if (a > b && b > c)
	{
		sa(mode);
		rra(mode);
	}
	else if (a > b && b < c && a > c)
		ra(mode);
	else if (a < b && b > c && a < c)
	{
		sa(mode);
		ra(mode);
	}
	else if (a < b && b > c && a > c)
		rra(mode);
}

static size_t	find_min_pos_a(t_mode *mode)
{
	t_node	*cur;
	size_t	pos;
	size_t	min_pos;
	int		min_val;

	cur = mode->head_a;
	min_val = cur->value;
	min_pos = 0;
	pos = 0;
	while (cur)
	{
		if (cur->value < min_val)
		{
			min_val = cur->value;
			min_pos = pos;
		}
		cur = cur->bottom;
		pos++;
	}
	return (min_pos);
}

static void	push_min_to_b(t_mode *mode)
{
	size_t	pos;

	pos = find_min_pos_a(mode);
	if (pos <= mode->size_a / 2)
	{
		while (pos-- > 0)
			ra(mode);
	}
	else
	{
		while (pos++ < mode->size_a)
			rra(mode);
	}
	pb(mode);
}

void	sort_simple(t_mode *mode)
{
	if (!mode || mode->size_a <= 1)
		return ;
	if (mode->size_a == 2)
	{
		if (mode->head_a->value > mode->head_a->bottom->value)
			sa(mode);
		return ;
	}
	while (mode->size_a > 3)
		push_min_to_b(mode);
	sort_three(mode);
	while (mode->size_b > 0)
		pa(mode);
}
```

<br>
<br>
<br>


### 🐸 Vorschlag Chati 

```c

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_simple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:52:23 by twalter           #+#    #+#             */
/*   Updated: 2026/11/30 21:50:00 by rulrich          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Selbst fuer nur 3 Zahlen drehte der alte Bubble Sort den kompletten
**   Stapel mehrfach im Kreis (bis zu 8 Operationen statt maximal 2).
** - In der 42-Eval ist bei 3 Zahlen oft bei 2-3 Operationen Schluss.
**
** [VORTEILE - NEU (sort_three)]:
** - Prueft direkt die 5 unsortierten Permutationen von 3 Elementen.
** - Sortiert jeden 3er-Stapel garantiert in maximal 2 Operationen.
** - Wird am Ende auch als Basis-Fall fuer 5 Zahlen wiederverwendet, sodass
**   5 Zahlen immer in hoechstens 10 Operationen sortiert sind (Limit: 12).
*/

/**
 * @brief Sorts a stack of exactly three elements in ascending order.
 *
 * Evaluates the relative order of the top three nodes on stack A and applies
 * the minimal sequence of sa, ra, and rra operations (at most 2 moves).
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
static void	sort_three(t_mode *mode)
{
	int	a;
	int	b;
	int	c;

	a = mode->head_a->value;
	b = mode->head_a->bottom->value;
	c = mode->head_a->bottom->bottom->value;
	if (a > b && b < c && a < c)
		sa(mode);
	else if (a > b && b > c)
	{
		sa(mode);
		rra(mode);
	}
	else if (a > b && b < c && a > c)
		ra(mode);
	else if (a < b && b > c && a < c)
	{
		sa(mode);
		ra(mode);
	}
	else if (a < b && b > c && a > c)
		rra(mode);
}

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Keine Positionsbestimmung: Der Algorithmus wusste nicht, wo kleine oder
**   grosse Zahlen liegen, und musste blind jedes Nachbarpaar vergleichen.
**
** [VORTEILE - NEU (find_min_pos_a)]:
** - Durchlaeuft Stack A nur lesend im Speicher (0 Stack-Operationen!) und
**   liefert den exakten 0-basierten Index der kleinsten Zahl zurueck.
*/

/**
 * @brief Finds the current index position of the minimum value in stack A.
 *
 * Traverses stack A from top to bottom without modifying it and returns the
 * 0-based offset of the node containing the smallest integer value.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 * @return size_t The 0-based position of the smallest element in stack A.
 */
static size_t	find_min_pos_a(t_mode *mode)
{
	t_node	*cur;
	size_t	pos;
	size_t	min_pos;
	int		min_val;

	cur = mode->head_a;
	min_val = cur->value;
	min_pos = 0;
	pos = 0;
	while (cur)
	{
		if (cur->value < min_val)
		{
			min_val = cur->value;
			min_pos = pos;
		}
		cur = cur->bottom;
		pos++;
	}
	return (min_pos);
}

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Nutzte ausschliesslich Vorwaerts-Rotationen (ra): Lag eine Zahl ganz
**   unten, musste sie durch den kompletten Stapel nach oben gedreht werden.
** - Stack B blieb komplett ungenutzt, wodurch bereits sortierte Zahlen in A
**   immer wieder mitgedreht werden mussten.
**
** [VORTEILE - NEU (push_min_to_b)]:
** - Kuerzester Weg: Liegt das Minimum in der oberen Haelfte (pos <= size_a / 2),
**   wird vorwaerts gedreht (ra); liegt es unten, wird rueckwaerts gedreht (rra).
** - Lagert das Minimum sofort per pb nach Stack B aus: Stack A wird mit jedem
**   Schritt kleiner und nachfolgende Suchen brauchen immer weniger Rotationen.
*/

/**
 * @brief Rotates the smallest element of stack A to the top and pushes it to B.
 *
 * Determines the shortest rotation path (ra for the upper half, rra for the
 * lower half) based on find_min_pos_a and moves the minimum node onto stack B.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
static void	push_min_to_b(t_mode *mode)
{
	size_t	pos;

	pos = find_min_pos_a(mode);
	if (pos <= mode->size_a / 2)
	{
		while (pos-- > 0)
			ra(mode);
	}
	else
	{
		while (pos++ < mode->size_a)
			rra(mode);
	}
	pb(mode);
}

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Alter Code (Bubble Sort auf Stack A):
**   while (++count_array_loop1 < mode->size_a - 1)
**   {
**       ...
**       while (++count_array_loop2 < mode->size_a - 1)
**       {
**           if (mode->head_a->value > mode->head_a->bottom->value)
**               sa(mode);
**           ra(mode);
**       }
**       ra(mode);
**   }
** - Verbrauchte ~8 Ops bei 3 Zahlen, ~28 Ops bei 5 Zahlen und ~13.500 Ops
**   bei 100 Zahlen.
** - Bug-Risiko bei size_a == 0: 'mode->size_a - 1' erzeugt bei size_t einen
**   Integer-Underflow (SIZE_MAX) und fuehrt zur Endlosschleife.
**
** [VORTEILE - NEU (Selection Sort / Min-Extraction)]:
** - Drueckt die Operationen um ~90 % (3 Zahlen: max. 2 Ops | 5 Zahlen:
**   max. 10 Ops | 100 Zahlen: ca. 1.400 Ops).
** - Sicherer Guard 'if (!mode || mode->size_a <= 1)' verhindert Underflows.
** - Da die kleinsten Zahlen zuerst auf Stack B gepusht werden, liegen sie dort
**   absteigend (groesste oben) und koennen am Ende ohne Rotationen mit pa
**   direkt sortiert nach A zurueckgeschoben werden.
**
** [NACHTEIL / GRENZE DER NEUEN LOESUNG]:
** - Bleibt mathematisch ein O(n^2)-Algorithmus (pro Element einmal suchen und
**   rotieren). Fuer <= 100 Zahlen und 42-Simple-Benchmarks ideal, aber fuer
**   500 Zahlen (~32.000 Ops) zu langsam -> dort muss sort_medium greifen.
*/

/**
 * @brief Sorts stack A in ascending order using simple min-extraction (O(n^2)).
 *
 * Handles edge cases for 0 to 2 elements directly, repeatedly extracts the
 * smallest elements to stack B until three remain, sorts the final three
 * in place, and pushes all elements back to stack A.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
void	sort_simple(t_mode *mode)
{
	if (!mode || mode->size_a <= 1)
		return ;
	if (mode->size_a == 2)
	{
		if (mode->head_a->value > mode->head_a->bottom->value)
			sa(mode);
		return ;
	}
	while (mode->size_a > 3)
		push_min_to_b(mode);
	sort_three(mode);
	while (mode->size_b > 0)
		pa(mode);
}

```