---
name: portfolio-third-party-audit
description: Third-party audit of this public portfolio repo, run like a supply-chain (vendor) audit in cybersecurity. Builds a bill of materials of everything someone else made (vendor code, datasheets and manuals, CAD models, fonts, CAN databases, standards, course material, employer and client work), then checks that each item's license lets it be published here and that its terms are met (notices kept, license text included). Use when asked for a third-party, license, copyright or supply-chain audit, or after adding downloaded files.
disable-model-invocation: true
---

This repo is public. Anything in it that someone else made is published under their terms, not the owner's. The root `LICENSE` says third-party material belongs to its owners, but saying so does not grant a right the owner does not have. For each outside item this audit answers two questions: may it be published here, and are its conditions being met?

It mirrors a third-party (supply-chain) audit in cybersecurity, where a company lists every vendor and outside component it depends on and checks each against its contract. Here the contract is each item's license. In the report, use the industry terms and say what each means in plain words the first time: bill of materials (the list of outside components), permissive license, copyleft, attribution, redistribution.

The other audits: `/portfolio-audit` for naming, formatting and consistency, and `/portfolio-risk-audit` for secrets, personal data and confidential material. This audit flags likely copyright, license and trademark problems; it is not legal advice. When a decision depends on a contract the owner signed (an employment agreement, an NDA, a purchase license), say so and leave the decision to the owner.

## 1. Inventory

```
python .claude/skills/portfolio-third-party-audit/inventory.py
```

Exit code 1 when there is a HIGH finding. It prints four things:

- **Bill of materials:** one row per outside owner and license, with the evidence it was found by, a file count and where. Evidence, strongest first: a `LICENSE` file above the files; an SPDX header (a standard one-line license tag in source files, such as `SPDX-License-Identifier: BSD-3-Clause`); a copyright line only; a byte-for-byte copy of a licensed file; a font's built-in name table; a folder convention (`Library/Parts/<part>_<Vendor>-...`, `Vendor-Docs/`).
- **Areas** the root `LICENSE` names as not the owner's: certificates, employer and client work, course and workshop work, with file counts.
- **PDFs to open:** PDFs with no recorded origin. Each is either the owner's own export or someone else's document.
- **Findings**, HIGH/CHECK, tagged `[pushed]` or `[untracked]` as in the risk audit. Kinds: `nolicense` (a copyright notice but no license, so all rights are reserved), `copyleft`, `noncommercial`, `proprietary`, `attribution` (a copy of a licensed file without its license), `vendorcad`, `standard` (a purchased standard, by name or publisher), `licensed` (a "licensed to" or "not for redistribution" stamp).

`approved-components.txt` in this folder lists findings the owner has reviewed and approved, as `<path glob> <kind>` with who, when and why.

## 2. Verify each component

Give every bill-of-materials row, every area and every PDF to open a verdict: **allowed**, **allowed with conditions** (say whether they are met), **not allowed**, or **unknown** (the owner must answer). Open the license file or the document; do not judge from the row alone.

- **Does the license allow redistribution?** Permissive licenses (MIT, BSD, Apache-2.0) do, with conditions. Copyleft licenses (GPL, LGPL, MPL, CC-BY-SA) do, but the license text must be included and changes stay under the same license. Non-commercial licenses (CC-BY-NC) allow non-commercial use only. No license means all rights reserved: not allowed without permission.
- **Are the conditions met?** MIT and BSD: the copyright notice and license text stay with every copy, including copies in other folders. Apache-2.0: the license and any `NOTICE` file are kept, and changed files say they were changed. Files generated from a licensed source count as copies: the Tesla and Flipper `.dbc` files that `Library/CAN-Messages/Tools/build_can_library.py` builds from opendbc and model3dbc (both MIT) should carry or point to those notices.
- **Vendor datasheets, manuals and application notes** are published freely by the vendor, who keeps the copyright. Hosting them is low risk; a link to the vendor's page is the no-risk alternative. Not allowed when the document says confidential, NDA or "for customer use only".
- **Vendor CAD models** (McMaster-Carr, manufacturer STEP files, ECAD libraries): download terms vary, and some allow using the model in your own design but not re-hosting the file. Check the vendor's terms; a model inside the owner's assembly is lower risk than a standalone copy.
- **Fonts:** the font's license (often OFL, or GPL with a font exception) must sit beside the font file.
- **Standards** (SAE, ISO, IEC, IPC, NFPA, UL, ASTM) are sold per user and may not be redistributed. Notes in the owner's own words that cite the standard's number are fine; copies, copied tables and scanned pages are not.
- **Course and workshop work:** the owner's work is theirs, but the files the course handed out (starter projects, practice-exam models, slides, libraries) belong to the course or vendor.
- **Employer and client work:** the root `LICENSE` disclaims ownership, but publishing still needs the employer's or client's permission, and an employment agreement usually assigns work done on the job to the employer. Check that the project README records that permission; if it does not, ask the owner.
- **Trademarks:** naming a product or vendor to describe it is fine. Using another company's logo, or using a name in a way that suggests endorsement or affiliation, is not.
- **What the script cannot see:** images and screenshots copied from datasheets or websites into READMEs, code copied from forums or tutorials (Stack Overflow posts are CC-BY-SA), vendor libraries inside binary design files, and outside files that carry no notice at all. Skim the READMEs and image folders for these.

Done when every row, area and PDF has a verdict.

## 3. Treatment

Never change anything in this audit on your own: every fix changes what is published or claims a right. Recommend one treatment per problem and ask first:
- **Comply:** add the missing license or notice file beside the copy, copied unchanged from upstream.
- **Link instead:** delete the copy and link to the vendor's or author's page.
- **Get permission:** written permission from whoever owns the work, recorded in the project README.
- **Remove:** delete it. If it was never allowed, history still holds it, so offer a history rewrite; that and the force push it needs are the owner's decision.
- **Approve:** add a line to `approved-components.txt`, only after the owner has looked, with who, when and why.

## 4. Report

1. **Bill of materials:** each row with its verdict and the conditions it carries.
2. **Problems:** each with its path, what is wrong, whether it is pushed, and the recommended treatment.
3. **Questions for the owner:** permissions and agreements only they can confirm.

Leave changes uncommitted unless the user asks for a commit.
