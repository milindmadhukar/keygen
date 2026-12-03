#!/usr/bin/env python3
"""Render bom/bom.csv into plan/bom.html and the vault's BOM note."""
import csv, html, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rows = list(csv.DictReader(open(ROOT / "bom" / "bom.csv", newline="")))
md_link = re.compile(r"\[([^\]]+)\]\(([^)]+)\)")

def to_html(s):
    out, last = [], 0
    for m in md_link.finditer(s):
        out.append(html.escape(s[last:m.start()]))
        out.append(f'<a href="{html.escape(m[2])}" target="_blank" rel="noopener">{html.escape(m[1])}</a>')
        last = m.end()
    out.append(html.escape(s[last:]))
    return "".join(out)

sections = []
for r in rows:
    if not sections or sections[-1][0] != r["section"]:
        sections.append((r["section"], []))
    sections[-1][1].append(r)

# ---- HTML -------------------------------------------------------------------
head = (ROOT / "plan" / "index.html").read_text()
style = head[head.index("<style>"):head.index("</style>") + len("</style>")]
fonts = "\n".join(l for l in head.splitlines() if "fonts.g" in l)
body = []
for name, items in sections:
    body.append(f"<h2>{html.escape(name)}</h2>\n<div class=\"tablewrap\"><table>\n<thead><tr><th>Part</th><th>Spec</th><th>Per keyboard</th><th>Buy</th><th>India</th><th>Import</th><th>Price</th><th>Status</th></tr></thead><tbody>")
    for r in items:
        st = r["status"]
        pill = "ok" if st == "decided" else "flag"
        note = f'<br><span class="muted">{to_html(r["notes"])}</span>' if r["notes"] else ""
        body.append(f'<tr><td>{to_html(r["part"])}</td><td>{to_html(r["spec"])}{note}</td><td class="num">{to_html(r["per_kb"])}</td><td class="num">{to_html(r["buy"])}</td><td>{to_html(r["india"])}</td><td>{to_html(r["import"])}</td><td class="num">{to_html(r["price"])}</td><td><span class="pill {pill}">{html.escape(st)}</span></td></tr>')
    body.append("</tbody></table></div>")
page = f"""<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Keygen BOM</title>
{fonts}
{style}
</head>
<body>
<div class="wrap">
  <p class="eyebrow">Keygen · bill of materials · generated from bom/bom.csv</p>
  <h1>Bill of materials</h1>
  <p class="lede prose">Everything needed for the keyboard, with spares, and where to get it in India or from abroad. Prices are what the listings showed on 20–22 Oct 2026, or rough guides where marked with ~. <a href="index.html">Back to the build plan</a>.</p>
  <div class="note prose"><strong>Buying strategy:</strong> one AliExpress order, shipped to Australia and brought to India by hand, for the SK6812MINI-E LEDs (not stocked in India), the controllers, the knobs, the switch pads, the gaskets and the keycaps; Makerbazaar for the LiPo cells, their protection boards and battery plugs; StacksKB for the switches and puller, Robu.in for the encoders, diodes, small parts and the case print, Amazon.in for the polycarbonate sheet, the EVA foam, the feet, flux and Kapton tape, and JLCPCB for the boards. The shopping checklist (<code>bom/CHECKLIST.md</code>) has the exact listings.</div>
  {"".join(body)}
</div>
</body>
</html>
"""
(ROOT / "plan" / "bom.html").write_text(page)

# ---- Markdown (vault) -------------------------------------------------------
def md(s): return s.replace("|", "\\|")
lines = ["---", "created: 2026-10-19", "updated: 2026-12-03T18:00",
         "name: 13 - bill of materials", "tags:", "  - keyboards", "---",
         "# Bill of materials", "",
         "Parts and quantities for both halves. The **Buy** column includes spares; source links are a starting point for ordering.",
         "",
         "![The populated underside of both boards](https://github.com/milindmadhukar/keygen/releases/download/media/render-bottom.png)",
         "*Controllers, sockets, LEDs and power components on the two boards (render).*", "",
         "For current orders, prices and alternatives, see the [shopping checklist](https://github.com/milindmadhukar/keygen/blob/main/bom/CHECKLIST.md). "
         "The full source table is [bom.csv](https://github.com/milindmadhukar/keygen/blob/main/bom/bom.csv).", ""]
for name, items in sections:
    lines += [f"## {name}", "", "| Part | Specification | Need | Buy | Source |", "|---|---|---:|---:|---|"]
    for r in items:
        source = r["india"]
        if not source or source.startswith("Not stocked") or source == "—":
            source = r["import"]
        lines.append(f"| {md(r['part'])} | {md(r['spec'])} | {md(r['per_kb'])} | {md(r['buy'])} | {md(source)} |")
    lines.append("")
# notes/ is the source; tools/sync_notes.sh mirrors it into the vault
note = ROOT / "notes" / "13 - bill of materials.md"
note.write_text("\n".join(lines))
print(f"rendered {len(rows)} rows -> plan/bom.html and notes/{note.name}")
