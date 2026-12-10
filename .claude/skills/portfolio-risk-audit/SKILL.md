---
name: portfolio-risk-audit
description: Security risk assessment of this public portfolio repo, run like a cybersecurity risk audit. A vulnerability scan for things that should not be public (secrets and keys, personal data, VINs, photo GPS, confidential client or employer material, deleted files still in git history), a penetration test on paper that chains findings the way an attacker would, and a risk register with likelihood, impact and treatment. Use before pushing, or when asked for a security, risk or exposure audit.
disable-model-invocation: true
---

This repo is public. Anything in it, and anything ever committed to it, can be read, cloned and cached by anyone, and deleting a file later does not take it back. This audit answers: what could someone do with what is here, how likely is it, and how bad would it be?

It follows the shape of a cybersecurity risk assessment: define the scope, scan for vulnerabilities, test how they chain together, rate each risk, choose a treatment, report. In the report, use those industry terms and say what each means in plain words the first time; the owner is learning them.

The other audits: `/portfolio-audit` for naming, formatting and consistency, and `/portfolio-third-party-audit` for other people's content and licenses. This audit flags likely privacy and confidentiality problems; it is not legal advice. When a decision depends on a contract the owner signed (an employment agreement, an NDA), say so and leave the decision to the owner.

## 1. Scope

The attack surface (everything an outsider can reach) is the remote's branches, every commit in their history, and whatever the next commit would add. Record the upstream, how far the local branch is ahead of or behind it (`git status -sb`), and any untracked files that are not ignored. Done when you know what is already public and what is about to be.

## 2. Vulnerability scan

```
python .claude/skills/portfolio-risk-audit/scan.py
```

Exit code 1 when there is a HIGH finding. HIGH is almost certainly sensitive; CHECK needs a person to look. Matched values are masked (first four characters and a length), so the output never republishes them. `[pushed]` means the path is already on the remote, so it is public now; `[untracked]` means it is not committed yet, but the next `git add -A` would publish it. What it checks:

- **Secrets:** private key blocks, AWS, GitHub, Slack, Google, Stripe, Anthropic and OpenAI key formats, JSON web tokens, passwords in URLs, and quoted values assigned to names like `password`, `token`, `api_key` or `WIFI_PASS` (placeholders such as `your_password` are skipped).
- **Key and credential files:** `.env`, `id_rsa`, `.pem`/`.key` holding a private key, `.p12`/`.pfx`/`.jks`/`.kdbx`/`.ppk`, `credentials*.json`, `.git-credentials`, `.netrc`, browser `.har` captures. Files that often hold secrets or captured data (`secrets.h`, `.pcap`, `.db`, `.log`, `settings.local.json`) are CHECK.
- **Personal data:** email addresses (role mailboxes like `info@` and noreply addresses are skipped), phone numbers, VINs that pass the check digit, and file names that look like résumés, transcripts, IDs, tax or bank papers, invoices or signed contracts.
- **Photo GPS:** JPEG and PNG files with latitude or longitude in their EXIF data (the metadata a camera writes into the photo).
- **Confidential material:** `CONFIDENTIAL`/`PROPRIETARY` and phrases like "internal use only", "under NDA" or "trade secret" in text, Office files and PDFs.
- **History:** deleted files that matched any of the above, deleted files that are now gitignored, and the key formats in every past commit.
- **Aozora material:** the company's brand kit, templates, references and company docs are the private `Aozora-EE/Aozora-Internal` repo, checked out at `~/Aozora-Internal` since 2026-12-08 (from 2026-12-07 it sat inside this tree at `Projects/Personal-Builds/01-Projects/Aozora/`, git-ignored, after being purged from this repo's history). Any such file git can see (tracked or untracked) is HIGH, any such file in git history is HIGH (the purge did not hold), and a document that links to the old in-tree path is CHECK (the folder is not on GitHub, so the link is dead and tells a reader what is there; scripts may name the path).

Renesas FSP and SEGGER sources are scanned for secrets only; their vendor emails and license text are not the owner's data. `accepted-risks.txt` in this folder is the risk acceptance register: findings the owner reviewed and chose to keep, as `<path glob> <kind>` with who, when and why.

Give every line a verdict: **real** or **false positive** (say why). Open the file at the line given. Never quote the unmasked value in chat, a report or a commit message; refer to `path:line`.

Then do the checks the scanner cannot, and give each a verdict:
- **Photos and renders:** faces of other people, license plates, VIN plates, house numbers, screens or whiteboards in the background. GPS is read from JPEG and PNG only, not HEIC or video.
- **Firmware and config:** Wi-Fi network names and passwords, device keys and server addresses in sketches and headers, even when the value is not quoted.
- **Client and employer material** (`Projects/Professional-Projects/`): client and employee names and contact details, VINs, plates, addresses, supplier quotes and pricing, anything marked confidential. Confirm the client or employer agreed to publication.
- **Aozora content the scanner cannot see by path:** the company name, the LICENSE, the `AZR-` drawing numbers and the generated sketch sheets are public on purpose. Anything else from the company is not: copied text from its brand kit or references, internal document names (company outline, product list, future ideas, design principles), pricing or plans, the email signature's details. Read the files that mention Aozora (`git grep -il aozora`) and give each a verdict.
- **Binary design files**, which are not scanned: SolidWorks custom properties, Altium title blocks and variants, STEP file headers (they record an author and organization), spreadsheets other than `.xlsx`.

Done when every scan line and every item above has a verdict.

## 3. Penetration test, on paper

A penetration test asks whether an attacker can chain small weaknesses into real harm. Here it is a paper exercise: think like an attacker, never act like one. No logins, no network scans, no contacting anyone, and no looking people up outside the repo.

Start from what a stranger sees: the GitHub page, the root README, `git log`, and the real findings from step 2. Write each attack path as: starting point → steps → what the attacker gets. Examples of the pattern:
- A Wi-Fi password in firmware + a photo or note showing where the bench is → access to that network.
- A client's name + the car's VIN + build photos → which valuable car it is and whose; VIN cloning.
- An email address + the employer + project details → a convincing phishing email ("updated datasheet attached").
- A file deleted last month → `git log --all -- <path>` brings it back.

For each path, name the cheapest link to break; breaking one link breaks the chain. Done when every real finding is part of a path or marked standalone.

## 4. Risk rating

Rate each attack path and each standalone finding:
- **Likelihood**, how easily it is found and used. High: automated scanners find it (bots sweep public repos for keys within minutes of a push). Medium: a person reading the repo finds it. Low: it needs history digging plus outside information.
- **Impact**, what happens when it is used. High: money, access to accounts or networks, physical safety, or a client's or employer's trust or contract. Medium: a named person's privacy, spam, embarrassment. Low: a nuisance.
- **Risk:** High when one is High and the other at least Medium; Low when both are Low; otherwise Medium.

## 5. Treatment

Recommend one of the four standard treatments for each risk:
- **Mitigate:** remove, redact or rotate. A pushed secret must be rotated at its source first (the key, token or Wi-Fi password), because deleting the file does not unpublish it. Then remove it; only a history rewrite takes it out of past commits.
- **Avoid:** stop publishing that kind of file, with a `.gitignore` rule or by keeping that material in a private repo.
- **Transfer:** let someone else hold it, for example link to the client's or vendor's own copy.
- **Accept:** keep it public on purpose, and add it to `accepted-risks.txt` with who, when and why.

Never treat a risk on your own; ask the owner first for every one. Only the owner can rotate a credential, and a history rewrite (`git filter-repo`) and the force push it needs are the owner's decision. An untracked file only needs moving out of the repo or ignoring before the next commit; a committed but unpushed one can be fixed by amending or rewriting the local commits before pushing. Photo GPS can be stripped with `exiftool -gps:all= -overwrite_original <file>`.

## 6. Report

A risk register (the table of risks and decisions), highest risk first: ID, finding (`path:line`, masked), attack path, likelihood, impact, risk, recommended treatment, and the owner's decision (left blank). Then the false positives, one line each, as candidates for `accepted-risks.txt`, and the verdicts on the manual checks.

Give the register in chat. Do not save it in the repo, because it is a map of the weak spots; if the owner wants a file, write it to the OS temp directory. Leave changes uncommitted unless the user asks for a commit.
