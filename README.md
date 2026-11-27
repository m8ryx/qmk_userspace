# m8ryx QMK userspace

My keymaps, built outside the main QMK tree. This is a fork of the
[qmk/qmk_userspace](https://github.com/qmk/qmk_userspace) template; its
[README](https://github.com/qmk/qmk_userspace#readme) covers the general mechanics, and the
[QMK docs](https://docs.qmk.fm/newbs_external_userspace) cover external userspace in depth.

## Keyboards

| Board | Keymap | MCU | Flash file | Layout |
|---|---|---|---|---|
| ai03 Altair X | [`m8ryx`](keyboards/ai03/altair_x/keymaps/m8ryx/) | RP2040, one per half | `.uf2` | Colemak-DH, home-row mods, six layers ([diagrams](keyboards/ai03/altair_x/keymaps/m8ryx/README.md#layers)) |
| Input Club Whitefox | [`m8ryx`](keyboards/input_club/whitefox/keymaps/m8ryx/) | Kinetis MK20 | `.bin` | 65%, same layers as the Altair ([diagrams](keyboards/input_club/whitefox/keymaps/m8ryx/README.md#layers)) |

Only keymaps live here. The keyboard definitions come from upstream `qmk_firmware`, and
build targets are listed in `qmk.json` (`qmk userspace-add -kb <board> -km m8ryx`).

## Building

**GitHub Actions (normal path).** Every push that touches more than docs builds every
target in `qmk.json` against upstream `qmk_firmware` master and replaces the `latest`
release with the new files. Pushes that only change Markdown or `viz/` skip the build, so
`latest` keeps matching the last keymap change. Run the workflow by hand from the Actions tab
to rebuild anyway.

**Locally, in Docker.** No toolchain to install. Run as yourself, or git refuses the repo
and the build dies with `multiple target patterns`:

```bash
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
  -v ~/Projects/QMK/qmk_firmware:/qmk_firmware \
  -v ~/Projects/QMK/qmk_userspace:/qmk_userspace \
  -e QMK_USERSPACE=/qmk_userspace -w /qmk_firmware \
  ghcr.io/qmk/qmk_cli qmk compile -kb ai03/altair_x -km m8ryx
```

The firmware file lands in this folder (gitignored).

## Flashing the Altair X

1. Download the build: `gh release download latest -R m8ryx/qmk_userspace -p 'ai03_altair_x*' --clobber`
2. Put the half with the USB cable into the bootloader: Space + `Boot` on the Sym layer, or
   hold the bootmagic key while plugging in (Tab on the left half, the top inner key on the
   right).
3. Copy the `.uf2` to the `RPI-RP2` drive that appears. The half reboots when the copy finishes.

That's all a keymap change needs. The half on USB runs the keymap for both sides; the other
half only scans its keys and reports them over the cable between the halves, so it keeps working on its
older firmware. Reflash the other half too (same file, cable moved to it) when you want the
two in sync, or if a QMK upgrade makes it act up, because the two halves' link protocol can
change between QMK versions.

If `RPI-RP2` never mounts, check `journalctl -k` for `usb_storage` failing to load: after a
kernel update without a reboot, new modules won't load until you restart.

## Releases

`latest` is overwritten on every push. Once a build has been on the board for a while and
feels right, keep it as a tag with its firmware attached:

```bash
gh release create altair-x-YYYY-MM-DD -R m8ryx/qmk_userspace --target <commit> \
  --title "Altair X YYYY-MM-DD" --notes "<what changed>" ai03_altair_x_m8ryx.uf2
```

Tag builds that have been flashed and lived with, not every green CI run. Pass `-R`, because
`gh` in a fork defaults to the upstream repo.

## Layer diagrams

The diagrams in each keymap's README are generated from its `keymap.c`. Key widths for each
board live in `viz/layers.py`.

```bash
python3 viz/layers.py           # after editing keymap.c
python3 viz/layers.py --check   # what the Layer docs workflow runs
```

The Layer docs workflow fails if the README and `keymap.c` disagree.
