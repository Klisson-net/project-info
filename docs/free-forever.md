# Klisson stays free

**Owner decisions, 2026-12-09.**

1. **Free forever.** Klisson's software is never sold. This covers the browser IDE, the desktop app, the website and the Academy. Its open edition pledge (below) is adopted.
2. **No commercial licence.** A commercial licence beside the AGPL is not planned and not offered. It could only return through a new, public owner decision that keeps the pledge.
3. **Earning only around Klisson.** Any future income comes from offers around the software, such as certificates. Each offer is a separate decision.

This page records those decisions in plain language. It explains what stays free and why, what the contributor agreement still allows, and the rules that keep the software free and reusable. It also records what selling something around Klisson, such as a certificate, would involve, and lists the questions for a lawyer before anything is ever sold. It is not legal advice and contains no licence text. The adopted licences and the contributor agreement are on the [licences and permissions](source-and-permissions.md) page; this page changes none of them.

## In short

- Klisson's code is published under the AGPL. Anyone may use, study, change, share, sell or host it, as long as they share the source of what they distribute or offer over a network. A version once published stays available under the AGPL for good. The pledge keeps every future version free and open too.
- The project itself never charges for the software, never sells a paid edition and offers no commercial licence. A company that wants to build on Klisson does so under the AGPL, like everyone else.
- If the founder ever sells something around Klisson, such as a certificate, a business status, VAT, consumer law and a fuller website legal notice come with it. Nothing on this page applies while nothing is sold.
- Some rules cost little now and a great deal later. Use permissive dependencies, which only ask for credit, and accept anything else only as a rare exception that is never part of learners' programs. Mark the licence and owner of each file. Keep every outside contribution under the contributor agreement.

## The open edition pledge

**Owner decision, 2026-12-09.** The founder promises:

1. **Free of charge.** The browser IDE, the desktop app, the website and the Academy courses, exercises, hints and checking are free to use. There is no paid edition, and no feature, course, exercise or security fix is ever locked behind a payment.
2. **Same software for everyone.** Every user gets the same software, and security fixes reach everyone at the same time.
3. **Always open source.** Klisson's own code stays available under AGPL-3.0-or-later, or another licence approved by the [Open Source Initiative](https://opensource.org/licenses). It is never moved to a "source available" licence that restricts competitors or commercial use. For outside contributions this is already a binding promise in Section 2.3 of the [contributor agreement](contributor-agreement.md). The pledge extends it to the founder's own work.
4. **Learning stays free.** Course material stays under CC BY-SA 4.0, code examples under MIT-0, and learners' programs belong to the learners. Anything ever sold around Klisson, such as a certificate, never makes the learning it is based on paid.

**Why it matters.** Several projects changed their licence to restrict competitors: MongoDB in 2018, Elastic in 2021 and HashiCorp's Terraform in 2023. Large parts of their communities left and maintained open forks, [OpenSearch](https://opensearch.org/) and [OpenTofu](https://opentofu.org/manifesto/). Elastic later [added the AGPL back](https://www.elastic.co/blog/elasticsearch-is-open-source-again). Schools and contributors invest years in a tool; the pledge tells them, before they start, that the investment stays free.

**Later option.** If an association or a company ever holds Klisson's rights, it can be bound by the same promises in writing. The contributor agreement already makes this a condition of any transfer of contributions (Section 6.3). The [KDE Free Qt Foundation](https://kde.org/community/whatiskde/kdefreeqtfoundation/) agreement shows how such a promise can be made enforceable by the community.

**Test that could disprove it.** Any change that would need a payment to use a feature, course or fix, or any change to a non-open licence, breaks the pledge and must be refused in review.

## No commercial licence

The AGPL already lets anyone use Klisson commercially: sell it, bundle it, host it or teach with it in a paid course, provided the source of what they distribute or offer over a network is shared. What it does not allow is a closed, modified Klisson. Until 2026-12-09 the handbook said that the owner could sell a separate licence for that. That option is now closed: anyone who asks is pointed to the AGPL.

### What the contributor agreement still allows, and why it stays

The [contributor agreement](contributor-agreement.md) gives the founder a broad licence to contributions (Harmony 1.0, Option Five). It stays as it is, for reasons that have nothing to do with selling:

- **Moving to an association or company.** The rights can be transferred to an organization that later maintains Klisson, on condition that it keeps the same promises.
- **Opening a part more widely.** A part of Klisson can be released under a more permissive licence when that serves the community. The C23 compatibility module is the first case: it is planned to become a standalone MIT-0 library (REL-11), which is possible only for code whose authors agreed.
- **Defending the licence.** A single rights holder can enforce the AGPL against someone who breaks it.

**Not a dual licence.** The agreement allows other licences; it does not mean any is offered. Klisson offers its software under its open licences only. This matters for some free services for open source projects. [SignPath Foundation's free code signing](https://signpath.org/terms), for example, accepts only projects "without commercial dual-licensing for all components".

## What a licence other than the AGPL could cover

This table explains what the founder could license differently, for example when opening a part under a more permissive licence. It is not an offer.

| Material | Can the founder license it on other terms? | Why |
| --- | --- | --- |
| Platform code written by the founder, including code written with an AI assistant under the founder's direction | Yes | The founder holds the rights, subject to the AI question in the [lawyer questions](#questions-for-a-lawyer). |
| Outside contributions made under the contributor agreement | Yes | Option Five allows any licence, with the promise that the contribution also stays available under its open licence. |
| Outside contributions made without the agreement | No | They are licensed only under the AGPL. Relicensing them needs the author's written permission or a rewrite. |
| Third-party dependencies: compiler, C library, React, Monaco, xterm.js and others | No | They keep their own licences. |
| Code examples and the C23 compatibility runtime (MIT-0) | Not needed | MIT-0 already lets anyone use them in any way. |
| Lessons, hints, datasets and videos written by the founder or contributed under the agreement (CC BY-SA 4.0) | Yes | Same reasoning as for code. A video's licence never covers the presenter's image or voice for another use. |
| Teaching material adapted from third parties | No | It stays under the third party's terms. |
| AI models, if the companion ever ships one | No | Third-party models keep their own licences. Record each one (AI-13). |
| Extensions written by others | No | They belong to their authors (LATER-03). |
| Programs and projects written by learners | Never | They belong to their authors. Klisson's licences cover Klisson, not the user's work. |
| The Klisson name and logo | Separately | Brand use follows the [trademark policy](trademark-policy.md). |

## Rules that keep Klisson free and reusable

### 1. Dependencies are permissive, with rare exceptions

**Why.** Klisson is distributed under the AGPL, so everything shipped with it must be compatible with the AGPL. Some code also ends up inside the programs learners compile, such as the C library and the C23 compatibility runtime. That code must be permissive, otherwise learners' programs would inherit conditions and stop being fully theirs. Packages meant to be reused on their own, such as the C23 module (REL-11), need permissive dependencies too. Permissive licences also keep Klisson simple to reuse and to credit. Replacing a dependency after features rely on it means a rewrite; checking its licence the day it is added costs one look.

**Owner decision, 2026-12-09: permissive first.** Klisson's dependencies are permissive whenever possible: licences that only ask for credit. Anything else is a rare exception. When a library under another licence is the obvious choice, the first answer is to find a permissive alternative or to build the part in Klisson. Only if neither is reasonable does the founder review it case by case. The classes below apply to anything shipped in a Klisson build. A build here means the app, the toolchain bundle, the desktop installer or the course site. Development tools that are not shipped, such as linters and test runners, need only a licence compatible with their use.

| Class | Licences | Rule |
| --- | --- | --- |
| Allowed, the default | MIT, MIT-0, BSD-2-Clause, BSD-3-Clause, ISC, 0BSD, Zlib, Apache-2.0, Apache-2.0 WITH LLVM-exception, Unicode-3.0, CC0-1.0, these combined with OR; CC BY 4.0 and CC BY-SA 4.0 for content | Add after the usual dependency review (F-07), with credit in the notices (F-07a). |
| Case by case, rare exception | Copyleft licences compatible with the AGPL: GPL-3.0-or-later, AGPL-3.0, LGPL-3.0, MPL-2.0, EPL-2.0 with the GPL as secondary licence, EUPL-1.2; any custom licence | Only after no permissive alternative was found and building it was ruled out; founder decision and reason recorded in the dependency review. Never inside learners' compiled programs, such as the C library or the C23 compatibility runtime, nor in a package meant to be MIT-0. |
| Refused | Licences incompatible with the AGPL or not open source: GPL-2.0-only, EPL-1.0, CDDL, SSPL, BUSL, Commons Clause, Elastic License, CC BY-NC or CC BY-ND; unknown or missing licence | Do not ship. Find a permissive alternative or build the part before any work depends on it. |

This table is the "founder-approved list" that F-07a's CI check uses. The check passes the allowed class, fails on the refused class and on any unknown licence, and accepts a case-by-case licence only for a package named in the recorded exceptions.

**State on 2026-12-09.** Every component the browser IDE ships at website_ide `main` (`dc5d101`) is in the allowed class. This comes from each package's `package.json` and the toolchain bundle's notices:

| Component | Licence | Note |
| --- | --- | --- |
| React, React DOM, scheduler | MIT | |
| `@bjorn3/browser_wasi_shim` 0.4.2 | MIT OR Apache-2.0 | |
| `@yowasp/clang` 21.1.4-3 packaging | ISC in `package.json`, Apache-2.0 in its repository | Both allowed; which one applies is still open (F-07) |
| LLVM, Clang, LLD, compiler-rt 21.1.4 | Apache-2.0 WITH LLVM-exception | compiler-rt is linked into learners' programs |
| wasi-libc, with parts of musl, cloudlibc, dlmalloc and fts | MIT, BSD-style, Apache-2.0 (with and without LLVM-exception), public domain | Linked into learners' programs |
| Planned: Monaco, xterm.js, Tauri, Astro | MIT; MIT; MIT OR Apache-2.0; MIT | Check again when each is adopted |

**Desktop native tools.** If the desktop app ever bundles a GPL tool, such as GCC or GDB, as a separate program, record its licence and source offer in the notices (F-07a).

**Task.** F-07 and F-07a.

### 2. Each file says its licence and owner

**Why.** Today the licence of a file follows from its repository and folder. One package, `@klisson/c23-compat`, mixed AGPL and MIT-0 files until REL-11 moved it to a repository of its own under MIT-0. The AGPL source offer, the third-party notices and every future move of a package depend on knowing which files are whose, under which licence. A short header added when a file is created is free; rebuilding that knowledge from the history of thousands of files is not.

**Proposal.** Adopt the [REUSE specification](https://reuse.software/spec/) from the Free Software Foundation Europe. Each file carries an `SPDX-License-Identifier` and an `SPDX-FileCopyrightText` line. Files that cannot hold a comment are covered by a `REUSE.toml` file instead. A check in CI fails when a file has no licence. Third-party files keep their own licence lines. Adding the tool is a dependency change that needs its own review.

**Task.** F-08b.

### 3. Every outside contribution stays under the agreement

**Why.** An outside contribution merged without the contributor agreement can never be moved to an association or opened under a more permissive licence without finding its author again.

**State on 2026-12-09.** Every commit on `main` of project-info, website_ide and desktop-ide is authored by the founder's account or by the AI assistant working for the founder. There is no outside contribution yet. CLA Assistant is active on the organization and reported `license/cla` as signed on project-info pull request #27.

**Rules for now:**

- Require the `license/cla` status check in the branch rules of every repository, so that no pull request can be merged without it (step 4 of the [bot setup](contributor-agreement.md#setting-up-the-signature-bot)).
- Have the agreement texts reviewed by a lawyer and update their status line (steps 2 and 4 of [before the agreement takes effect](contributor-agreement.md#before-the-agreement-takes-effect)).
- Keep third-party material marked "Not a Contribution" in its own pull request, as the agreement page already asks.

## Earning around Klisson

**Owner direction, 2026-12-09.** Income, if any, comes from offers around the software, never from the software itself. Nothing is planned yet, and each offer below is a separate decision. This section records what each would involve, so that none of it is a surprise. It is not legal or tax advice. An accountant and a lawyer confirm each point before the first sale.

### Offers that fit the pledge

| Offer | Fits the pledge when | Notes |
| --- | --- | --- |
| Certificates (LATER-04) | The courses, exercises and practice checks they cover stay free; only the assessment and the signed certificate are paid | See [certificates](#certificates) |
| Workshops and training for schools, teachers or companies | The material used stays CC BY-SA 4.0 and the software stays free | In France, selling training is a regulated activity ([below](#training)) |
| Donations and sponsorships | Nothing is given in exchange that others lose | Through GitHub Sponsors, Open Collective or Liberapay; see [donations](#donations-and-grants) |
| Grants for open source and education | Always | Many public programmes require an open source licence, which Klisson has |
| Merchandise with the logo | Always | Sales of goods, with their own VAT threshold and product-safety rules |

A paid hosted or "pro" version of the IDE, paid exercises or a paid feature would break the pledge and is excluded.

### What any sale involves

These apply to every offer above except donations and grants, from the first euro.

- **A business status.** Selling as an individual needs a registered status, such as micro-entrepreneur, with a SIRET number. A company or an association changes who signs, who is liable and who receives the money. Choose before the first sale. The contributor agreement already lets the rights move to an association or company later.
- **VAT.** Under the French VAT exemption for small businesses (*franchise en base*), services are invoiced without VAT while yearly turnover stays under a threshold, 37,500 € for services in 2026, with a higher one for goods ([Bpifrance Création](https://bpifrance-creation.fr/encyclopedie/fiscalite-lentreprise/tva/franchise-base-tva)). Online services sold to consumers in other EU countries can take the buyer's country's VAT once those sales pass 10,000 € a year across the EU, declared through the EU One-Stop Shop ([Your Europe](https://europa.eu/youreurope/business/taxation/vat/cross-border-vat/index_en.htm), [One-Stop Shop](https://vat-one-stop-shop.ec.europa.eu/one-stop-shop/declare-and-pay-oss_en)).
- **Electronic invoices.** Every French business must be able to receive electronic invoices since 1 September 2026. Small businesses, micro-entrepreneurs included, must issue them for sales to French businesses from 1 September 2027 ([calendar](https://www.cegid.com/fr/facture-electronique-obligatoire/calendrier-facture-electronique/)).
- **Consumer law.** Selling online to individuals needs general terms of sale (*conditions générales de vente*), clear information before purchase, and a 14-day right of withdrawal for distance sales, with narrow exceptions that require the buyer's express consent ([Your Europe](https://europa.eu/youreurope/citizens/consumers/shopping/guarantees-returns/index_en.htm)). Every French business selling to consumers must also offer a free consumer mediator and show its details on the site and in the terms; failing to do so can cost an individual up to 3,000 € ([LegalPlace guide](https://www.legalplace.fr/guides/mediateur-consommation/)).
- **Learners under 18.** Many learners are children. A paid offer aimed at them needs a parent to buy or agree, and must never use consent-based personal data processing without a parent's consent for children under 15 ([personal data](long-term-foundations.md#6-personal-data-show-it-export-it-erase-it)).
- **The website legal notice.** Once anything is sold, the publisher is acting professionally and must give their own name and contact details, not only the host's (SITE-07, [foundations page](long-term-foundations.md#decisions-for-the-founder)).
- **Personal data.** A paid offer collects at least the buyer's name, address and payment record, which adds a register of processing, a retention period and a privacy notice section. Payments go through a payment provider; Klisson never stores card details.

**EU product rules most likely do not apply.** The Cyber Resilience Act ([Regulation (EU) 2024/2847](https://eur-lex.europa.eu/eli/reg/2024/2847/oj)) and the new Product Liability Directive ([Directive (EU) 2024/2853](https://eur-lex.europa.eu/eli/dir/2024/2853/oj), for products placed on the market after 9 December 2026) cover products, including software, supplied in the course of a commercial activity. Both exempt free and open source software supplied outside one. The Commission's CRA guidance of 27 July 2026 treats unconditional donations and services around freely available code as non-commercial, and charging for the software itself as commercial ([summary of C(2026) 5252](https://cvdportal.com/cra-guidance/c-2026-5252), [plain-language reading](https://openresource.dev/articles/cyber-resilience-act-for-maintainers/)). Certificates, training and merchandise are not software products, and the pledge keeps the software free. A lawyer should still confirm this before the first paid offer, especially for a certificate exam taken inside the IDE.

### Certificates

A Klisson certificate is a long-term possibility, after the IDE, the courses and the exercise review are established ([curriculum](academy/curriculum.md#exercises-progress-and-certificates), LATER-04). If it is ever paid:

- **Learning stays free.** The pledge requires that every course, exercise, hint and practice check the certificate covers stays free. Only the assessment, its identity check and the signed, verifiable certificate are paid. A free or reduced-price route for learners who cannot pay is worth considering.
- **Credibility first.** LATER-04 already asks for a separate assessment, identity, accessibility and verification design. The companion never grades, and practice hints are never assessment evidence.
- **Words that are regulated.** In France, only certifications registered by France Compétences, in the national register (RNCP) or the specific register (*Répertoire spécifique*), can be funded by a learner's training account (CPF). A provider must also hold the Qualiopi quality certification to use public or employer training funds ([how a course becomes CPF-eligible](https://www.maformation.fr/droits/comment-rendre-formation-eligible-cpf-124207)). A Klisson certificate outside those registers is legal, but must not suggest state recognition.
- **Remote exams and privacy.** Checking identity and watching for cheating, for example by webcam, is heavy personal data processing, and many candidates are children. Prefer designs that need little data, such as supervised exams in schools. Any remote proctoring needs its own privacy review.
- **The name matters more.** Anyone may build their own certificate on Klisson's CC BY-SA courses. Only the name tells a genuine Klisson certificate from an imitation, which makes registering the Klisson trademark worth revisiting before the first certificate is sold. A guarantee mark (*marque de garantie*) is the French form designed for certification labels. [Name and trademark](source-and-permissions.md#name-and-trademark)

### Training

Selling professional training in France, for example a workshop for teachers paid by their school or a company, requires a declaration of activity to the regional labour authority (DREETS) within three months of the first training contract. The training number then appears on agreements, invoices and attendance certificates. Access to public or employer training funds also requires Qualiopi ([glossary](https://rncap.org/wp-content/uploads/2026/02/Glossaire-Formation-RNCAP-1.pdf)). A one-off talk or a workshop for the general public may fall outside these rules; the accountant confirms.

### Donations and grants

Donations to an individual are generally taxable income, and donors cannot deduct them from their own taxes. A donor can deduct part of a gift only when the recipient is an eligible organization, such as an association of general interest. This is one more reason to consider an association later. Grants usually require an open source licence and sometimes a legal entity. Donations and grants do not make the software commercial under the CRA guidance.

## Questions for a lawyer

Prepared so that one consultation can cover them. The lawyer should know French and EU software and consumer law. Questions 5 to 10 matter only before the first paid offer around Klisson.

1. Review the contributor agreement texts (Harmony 1.0, Option Five, French law). Confirm that they allow a transfer to an association or company bound by the pledge, and the relicensing of a part under MIT-0 (REL-11).
2. Should the open edition pledge be made legally binding, for example in the statutes of a future association?
3. Most code so far was written with an AI assistant under the founder's direction. Confirm that the founder holds whatever rights exist in it; the assistant's terms [assign the provider's rights in outputs to the user](https://www.anthropic.com/legal/consumer-terms). Also ask whether parts with little human creative input are protected by copyright at all, which affects the enforcement of the AGPL.
4. Confirm how to handle a contribution merged without the agreement, if one ever is.
5. Confirm that certificates, training and merchandise sold around a free AGPL program keep that program outside the Cyber Resilience Act and the Product Liability Directive. Check the case of a certificate exam taken inside the IDE in particular.
6. Which status suits the founder's first paid offer: micro-entrepreneur, company or association? How is that income taxed, and when should the rights move to an association?
7. VAT and electronic invoicing for sales to individuals and businesses in France, the EU and elsewhere. An accountant can answer this one.
8. Terms of sale, the right of withdrawal and its exceptions for an exam or a workshop, the consumer mediator, and selling to minors.
9. For a paid certificate: the wording that avoids suggesting state recognition, whether registration in the *Répertoire spécifique* is worth it, and the privacy rules for identity checks and remote proctoring of minors.
10. Whether to register Klisson, as an ordinary mark or as a guarantee mark for certificates, in which classes and countries, after checking CLISSON.

## What this page does not do

It grants no licence, sets no price, sells nothing and contains no binding text. It does not change the AGPL, CC BY-SA 4.0 or MIT-0 licences, the contributor agreement or the trademark policy. Nobody has been contacted about it.

[Licences and permissions](source-and-permissions.md) · [Contributor agreement](contributor-agreement.md) · [Trademark policy](trademark-policy.md) · [Foundations that are costly to add later](long-term-foundations.md) · [Implementation checklist](../TODO.md)
