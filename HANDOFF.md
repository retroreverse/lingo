# Lingo 1.00 (The Major BBS 6.25 / Worldgroup 1.01-2.0 DOS) / lingo-dos: HANDOFF (2026-12-23)

**Status: byte-identical.** `WLDLINGO.DLL` is TLINK's own output, 14,485 bytes, `cmp -s` exit 0. No post-link step.
SHA-256, built and released: `fd20f66d3c4825f9607dcaa126845de6548a811b1553422da5ea2a36d000343c`.

    python3 build.py        # deletes obj/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

- Archive (only read): `2 Modules/Games/Lingo/Lingo - WLDLINGO 1.00 DOS.zip`, inner `WLDLINGO.ZIP`. The DLL's own date
  there is 1997-03-17 16:20; 1997-04-11 is the date of the inner ZIP. ELWLGO was not used.

## Files

- `SRC/LINGO.C`, `SRC/LIGAME.H`: the game (code in segment 1, data segment 2).
- `SRC/LICENSE.C`: the activation check (code in segment 1, data segment 3). **Do not publish or commit it, nor the
  `activation_status` call in `LINGO.C`.** The same goes for `WLDLINGO.DLL`, `ref/` and `obj/` (vendor files).
- `prepare.py` (staging), `dos.py` (DOSBox runner), `ne.py` (NE reader). `obj/` holds the last build and the link map.

The header is `LIGAME.H` because the SDK's `MAJORBBS.H` includes a `LINGO.H` of its own (languages).
The message numbers come from the release's `WLDLINGO.MSG`, through the SDK's `BBSMSX`.

## Toolchain

All vendor tools, run in DOSBox Staging from the read-only kit `research/point-patches-fromtag/work/td/build/drive`.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), options of the SDK's `MAKDLL.CFG` (`prepare.py`, `CFG`) |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up object | Phar Lap 286 `BC3\LIB\C0PHDLL.OBJ` (`6a22aed8ab93`), the vendor's own; no `C0WGDLL.OBJ` |
| Libraries | Phar Lap `PHAPI.LIB` (`9a3858381611`); Major BBS 6.2 `GALIMP.LIB` (`f2dbdf67b221`), `GSBLIMP.LIB` (`b2d1d7eba42b`) |
| SDK | The Major BBS 6.2 headers and `BBSMSX.EXE` (`dec916da1c16`) |

Flags: `-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op`, plus warning switches.
Link: `C0PHDLL LINGO LICENSE`, libraries `PHAPI GALIMP GSBLIMP`. TLINK puts the three small code segments into one.
Other Borland versions were not tried.

## What is certain and what is not

The match proves code and data, not names, comments or layout. The two source files' names are guesses.
Two spellings only follow the compiler: `j = i / 7; j++;` in `next_word()` and the first loop of `show_guess()`.

## Found in the original, and kept

- `next_word` marks the word's place in its line (0 to 6) as seen, not the word, so words can repeat.
- `next_word` adds one to the random number. The first word of the list is never chosen by its own number, and the last
  one gives "LIKW Range Error" and "LIKW Word Range Error" (if the list is not cut at 1,001 words).
- `enter_high_score` overwrites the entry it beats instead of moving the list down, and compares the player's best score
  but stores the score of this game.
- `end_game` prints a long with `%d`.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, apart from scratch files. Nothing committed.
