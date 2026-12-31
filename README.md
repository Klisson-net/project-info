<h1 align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/klisson-logo-title-dark.png">
    <img src="assets/klisson-logo-title.png" alt="Klisson" width="480">
  </picture>
</h1>

Klisson (pronounced /kli.sɔ̃/, "K-Li-SSON") is a planned, free C and C++ workspace for the browser and desktop. Choose the language standard your class or project uses, run the program on your own computer, and take your files with you. The name comes from the *calisson* (/ka.li.sɔ̃/), the almond sweet from Aix-en-Provence in the south of France.

> [!IMPORTANT]
> **Klisson continues as [Clover Notebook](https://clover-notebook.net/)**, a free and open source C and C++ environment for the browser and the desktop. The work goes on there. By December 2026, Klisson had a working preview of its [browser IDE](https://github.com/Klisson-net/website_ide), which compiles and runs one C17 file in the browser. This handbook stays here as a record of its design, decisions and [test evidence](evidence/README.md), and describes the plans as they stood then.
>
> Clover Notebook's code is at [clover-notebook on GitHub](https://github.com/clover-notebook). It uses [C23_compat](https://github.com/S-L-A-K-E-R/C23_compat), the C23 library made for Klisson, which stays maintained.

**Project stage — design and a first preview.** This repository holds Klisson's product and engineering documentation. Beyond the browser preview, the IDE, notebook runner and Academy described here are plans. **TypeScript is the primary web language; Rust is reserved for native integration and justified performance-critical components.** Stability, security and professional code quality apply from the first prototype.

## What you will be able to do

| Area | Intended experience |
| --- | --- |
| Browser IDE | Open a C or C++ project without a local compiler installation. Choose a supported standard, edit multiple files, run them locally and export a copy. |
| Desktop IDE | Work in a real project folder with the same editor conventions. Use a sandbox for classroom work or deliberately choose a native toolchain for a trusted project. |
| Klisson notebooks | Open a `.ccnb` file, read a note, then run individual cells in the order you choose. Ordinary statements should work as if written inside `main`. |
| Academy | Explore a top-down pixel-art world, zoom into matching isometric chapter areas and choose an exercise. Open a short lesson on the website or in the IDE's Academy tab. Watch an integrated French or English chapter video, practice on runnable examples, then tackle deeper problems, including file challenges with your own input data. An optional learning companion should guide debugging without giving away solutions. |

Local saving is part of the core experience. Optional account sync is a later possibility. Advanced subject tracks and, eventually, Klisson certificates belong after the tools and courses have proved themselves.

## Where to start

| If you want to… | Read |
| --- | --- |
| Picture your first session, save your work or bring it to class | [User guide](docs/user-guide.md) |
| Understand the editor and the Academy's ASCII-inspired visual direction | [Interface design](docs/interface.md) |
| Prepare an interface for other languages, scripts and right-to-left writing | [Interface languages and writing directions](docs/languages.md) |
| Explore the Academy's world and chapter maps | [World map and chapter exploration](docs/academy/world-map.md) |
| Follow a C or C++ learning path and find the standard for your course | [Academy curriculum](docs/academy/curriculum.md) · [Standards by edition](docs/academy/standards.md) |
| Write a lesson or see how individual challenge files work | [Authoring and sources](docs/academy/authoring.md) · [Worked file challenge](docs/academy/press-log.md) |
| Understand the planned AI tutor, local inference and guardrails | [Academy learning companion](docs/academy/companion.md) |
| Understand the chosen web stack, hosting, compiler profiles or local storage | [Technology stack](docs/technology-stack.md) · [Technical architecture](docs/architecture.md) · [Security and engineering quality](docs/security-and-quality.md) |
| Design or test the notebook | [Notebook proposal](docs/notebooks.md) · [Example .ccnb file](examples/first-session.ccnb) |
| See the proposed build order and outstanding decisions | [Roadmap and decisions](docs/roadmap.md) · [Implementation checklist](TODO.md) |
| Check which long-term qualities every new feature must respect from the start | [Foundations that are costly to add later](docs/long-term-foundations.md) |
| Plan one small implementation task and review AI-assisted changes | [Incremental development](docs/development-workflow.md) |
| Contribute, brief an AI assistant or ask about commercial reuse | [Contributor guide](CONTRIBUTING.md) · [Agent instructions](AGENTS.md) · [Licences and permissions](docs/source-and-permissions.md) |

Throughout the handbook, **direction** means the founder's stated intent, **proposal** means a design to test, and **open** means a choice still to be made. A roadmap milestone describes the evidence needed to call a feature usable.

The organization also has dedicated repositories for the [desktop IDE](https://github.com/Klisson-net/desktop-ide) and [browser IDE](https://github.com/Klisson-net/website_ide). A course website repository is planned.

## Licence

Klisson is open source. Platform code is licensed under [AGPL-3.0-or-later](LICENSES/AGPL-3.0-or-later.txt). Course material and this handbook are licensed under [CC BY-SA 4.0](LICENSES/CC-BY-SA-4.0.txt). Code examples, including the files in `examples/`, are licensed under [MIT-0](LICENSES/MIT-0.txt). The Klisson name and logo are not covered by these licences. Klisson's software stays free forever and is never sold; no commercial licence is offered. [Klisson stays free](docs/free-forever.md) [Klisson-net on GitHub](https://github.com/Klisson-net) · [What each licence covers and how to ask](docs/source-and-permissions.md)
