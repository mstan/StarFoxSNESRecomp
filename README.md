# Star Fox

The Mods page exposes Widescreen, crosshair colors, God Mode, God Nuke, presentation cadence, Show FPS and the Star Fox 64 Arwing. The Arwing picker validates the original USA Rev A / v1.1 ROM and extracts its assets locally; extracted assets are not distributed. Native rendering remains title code. Diagnostic builds offer picture-history stepping through the shared host.

Clone recursively and use the engine build entry with the original ROM:

```sh
python snesrecomp/tools/build_game.py --title . --rom /path/to/original.sfc \
  --build-dir /work/build/game --cache /work/cache/snesrecomp
```

Windows uses MinGW, CMake and Ninja. Quick is the development profile; the
engine packager selects the release profile and checks the resulting archive:

```sh
python snesrecomp/tools/package_game.py --title . --rom /path/to/original.sfc \
  --build-dir /work/build/game-release --cache /work/cache/snesrecomp \
  --stage /work/stage/game --output /work/releases/game.zip
```

On Linux use a `.tar.gz` output. See
[the shared build documentation](snesrecomp/docs/TITLE_BUILD.md).
The launcher asks for the original game image. Generated C stays in the build
tree, and the original file is opened read-only. Player builds retain the
counted interpreter fallback. Engine and UI pins identify the shared build,
launcher and packager; there are no private release wrappers.

## License

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.

PolyForm Noncommercial 1.0.0. See `LICENSE`. Vendored dependencies retain
their own licenses. The *Star Fox* ROM and all data extracted from it are not
part of this repository and are not licensed for redistribution.

---

<p align="center">
  <sub><b>R.A.I.D. â€” Retro AI Development</b> Â· a Discord for AI-assisted retro reverse-engineering, decomp &amp; recomp</sub><br>
  <a href="https://discord.gg/Ad9BwSzctP">Join the R.A.I.D. community</a>
</p>
