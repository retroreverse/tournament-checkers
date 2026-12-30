# Tournament Checkers 3.20 for Worldgroup 3 DOS (1997-02-05): HANDOFF (2026-12-23)

**Status: byte-identical.** `TTICHEK.DLL` is TLINK's own output, 47,620 bytes, `cmp -s` exit 0.
SHA-256, built and released: `038b5e83e6080902ed3846dc750898bd8812e322d92e599e0961f18765357db2`.

    python3 build.py        # deletes build/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

## Files

- `SRC/CHECKERS.C`: the game (code segment 2, data segment 4). `SRC/CHECKERS.H`: records, constants, shared variables.
- `SRC/CHKAGENT.C`: the agent for the Windows client program (segments 3 and 5).
- `SRC/LICENSE.H`: the activation check, included by `CHECKERS.C`. **Do not publish or commit it.**
  The same goes for `TTICHEK.DLL`, `ref/` and `build/` (vendor files).
- `archive.py` reads the release, `prepare.py` stages the inputs, `dos.py` runs DOSBox, `ne.py` reads NE files.

The message numbers come from the release's `TTICHEK.MSG`, through the SDK's `WGSMSX.EXE`.

## Toolchain

| Tool | Version | SHA-256 starts |
|---|---|---|
| `BCC.EXE` | Borland C++ 5.0, run under Wine | `572bd0ef40a380cc` |
| `TLINK.EXE` | 7.1.28.1 (Borland C++ 5.0, January 1996), DOSBox | `2c08d71aa70892d7` |
| `IMPLIB.EXE` | same kit, DOSBox | `76bf4f869de38ccd` |
| `TASM.EXE` | 4.0, start-up object only, DOSBox | `30b5dd70bb8d9770` |
| `PHAPI.LIB` | Phar Lap 286 3.12, BC4 set | `9a3858381611d55b` |

Headers, `.DEF` files and `WGSMSX.EXE` are the Worldgroup 3.00 DOS SDK's. The flags are its `GCRULES.MAK`
(`OS=DOS MODEL=P`): `-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op`, plus
warning switches and `-g0`. Link: `C0WGDLL CHECKERS CHKAGENT`, `PHAPI WGSERVER GALGSBL`, `/m /n /s /Twd`, `NODEF.DEF`.
No run-time library and no `FPDMY.OBJ` is linked. Other Borland versions were not tried.

**Reconstructed input:** the SDK links `bc5\lib\c0phdll.obj`, and no copy is known here. `C0WGDLL.OBJ` is assembled from
`research/dos-gsbl-wg3/src96/c0wgdll.asm` plus an empty `FARORDER` segment. It is the only assembly in the build.

## What the bytes say about the source

- This compiler lays out data in the order of the first declaration, so `CHECKERS.H` declares the shared variables
  in the order of the data segment. The `extern` also makes it load the segment for each array access.
- The match proves code and data, not names, comments or layout.

## Found in the original, and kept

- `leader` returns 0 whichever player has more pieces.
- `make_move` counts a draw twice for player 0 and not for player 1.
- `store_move_text` can run past its 30-byte buffer.
- `king_jumps` compares the wrong two steps when it takes a jump back, and never sets `tried[0][4]`.
- `piece_jumps` calls `outmlt` inside its search loop. `delete_game` is never called.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
