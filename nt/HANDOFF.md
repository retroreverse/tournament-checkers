# Tournament Checkers 3.20 for Worldgroup NT (1997-02-05): HANDOFF (2026-12-23)

**Status: byte-identical.** `out/ttichek.DLL` is TLINK32's own output, 36,864 bytes, `cmp -s` exit 0.
SHA-256, built and released: `4fa05b4e218c482b6d43b518d31c99cdb8bc5a3ab6e650483cec4166ac752b17`.

    python3 build.py             # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py -r        # whole file against a fresh extraction, then section by section
    python3 -B tools/fdiff.py    # function by function, addresses masked

The reference is `help/TTICHEK.DLL` in `CHECKERS.Z` (InstallShield 3) of `Tournament Checkers 3.20 NT.zip`.
`TTICHEK.Z` in the same zip is the Windows client program.

## Files

- `src/CHECKERS.C`, `src/CHECKERS.H`: the game. `src/CHKAGENT.C`: the agent for the client program.
- `src/LICENSE.H`: the activation check, included by `CHECKERS.C`. **Do not publish or commit it.**
  The same goes for `ref/`, `obj/`, `out/` and `vendor/` (vendor files).
- `TTICHEK.H` (message numbers) is generated in `obj/` from the archive's `TTICHEK.MSG`.
- `vendor/`: headers, `WGSERVER.DEF` and `GALGSBL.DEF` of the Worldgroup 3.00 NT source CD, with their hashes.
- `tools/`: `iszextract.py` is part of the build, the rest are working aids. `fdiff.py` never shows `is_activated()`;
  `dis.py` would, so keep it away from that function.

## Toolchain

Borland C++ 5.0, first release, under Wine: the kit and flags of `../wheel-of-fame-nt`. `build.py` checks the hashes.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om`
- `TLINK32 -Tpd -ap -c -m -V3.10`, no `.DEF` file: `c0d32.obj CHECKERS.OBJ CHKAGENT.OBJ`, then
  `cw32mti import32 WGSERVER GALGSBL`. The export table has the name as `ttichek.DLL`, so that is the output's name.
- libfaketime holds 1997-02-05 10:57:08 (UTC). TimeDateStamp `57242245` is Borland's: DOS date in the low word, DOS time
  in the high word. Tools that read it as Unix time show 2016.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.
- Some switches make no difference here (`-Ot` or `-Os`, `-3` or `-4`, `-Ol`, `-Z`, `-Om`), so the match does not prove them.

## Differences from the DOS source (`../tournament-checkers-dos/SRC`)

The game, its texts and its commands are the same. What differs:

- Types: records, session data, flags and game numbers are `SHORT`; loop variables, squares, `me`, `other`, the taken
  pieces and `old_board` are 32-bit `int`.
- `LICENSE.H`: other constants, a 32-bit local, and the result is returned as an expression.
- `last_move_text` is uninitialized and comes first; the client's field tables have the aligned offsets.
- Same logic, other form, because BCC32 compiles the forms differently: `leader`, `is_in_game`, `is_player`, `is_square`,
  `check_move`, `can_move`, `try_jump`, `make_move`, `store_move_text`, `rip_number`, `list_open_and_own`,
  `checkers_input`, `agent_read`, `agent_write`, and the `client_` functions `talk`, `next`, `list`, `move`, and
  `announce_turn`. Whether these forms also give the DOS module was not tried.

## Found in the NT original, and kept

- **`make_move` copies the board of shorts (128 bytes) into `old_board`, which has ints.** The squares do not line up, so
  `update_rip_boards` compares the wrong values and redraws the wrong set of RIP squares.
- The DLL opens `TTICHEKG.DAT` with 278 bytes and `TTICHEKH.DAT` with 48. The empty databases in the archive have records
  of 277 and 46. What that does on a BBS was not tested.
- The oddities in the DOS handoff are in this DLL too.

## Limits

- The match proves code and data, not names, comments or layout.
- The DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
