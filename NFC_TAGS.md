# NFC Tags

A record carries several tags so one is always over the off-center reader. Name
its MP3 in the SD card's `/player` folder with all of its UIDs separated by
spaces, followed by `.mp3`, for example
`047D5D91E52A81 04955D91E52A81 04925D91E52A81.mp3`. A one-tag record is just
`047D5D91E52A81.mp3`. Order and letter case do not matter, but each UID may appear
in only one file name. The player reads the file names at startup and after each
wake, and logs every tag it reads on serial as `NFC tag <UID>`. An em dash means
the tag has not been assigned a song yet; *Broken* marks a tag that must not be
used.

To place a record's tags, open [TAG_TEMPLATE.html](TAG_TEMPLATE.html) in a browser
and print it at 100 % scale; every page has a 100 mm ruler to check. It prints the
four A4 pages of [TAG_TEMPLATE.svg](TAG_TEMPLATE.svg). Page 1 measures the read
window W: how far a stopped record can turn on the final stack while one tag,
centered 37 mm from the record's center, is still read. Its table turns W into a
tag count from 4 to 9, spaced at least 15° less than W, and pages 2–4 hold those
layouts, with tag centers on a 74 mm circle (75 mm for 9 tags).

## Record file names

Records 1–6 each carry six tags: their own and five extras. Paste the name in
front of `.mp3` when renaming the record's file.

| Record | Extra tags | MP3 name (before `.mp3`) |
|---:|---|---|
| 1 | 44, 43, 42, 41, 40 | `047D5D91E52A81 04392E91E52A81 04862E91E52A81 047E2E91E52A81 04693391E52A81 04643391E52A81` |
| 19 | 39, 38, 37, 36, 35 | `04895291E52A81 04B33391E52A81 04AF3391E52A81 044B3991E52A81 04483991E52A81 04953991E52A81` |
| 3 | 34, 33, 32, 31, 30 | `04925D91E52A81 048F3991E52A81 042F3F91E52A81 04283F91E52A81 046D3F91E52A81 046C3F91E52A81` |
| 4 | 29, 28, 27, 26, 25 | `04EA6391E52A81 04EF4591E52A81 04E84591E52A81 04354691E52A81 042F4691E52A81 04AD4B91E52A81` |
| 5 | 50, 49, 47, 46, 45 | `04E86391E52A81 04192391E52A81 04B72891E52A81 041E2991E52A81 04192991E52A81 043E2E91E52A81` |
| 6 | 24, 23, 22, 21, 20 | `04F16391E52A81 04A84B91E52A81 04E34B91E52A81 04E24B91E52A81 04645291E52A81 045C5291E52A81` |

## Tags

| Tag | UID | Artist | Track |
|---:|---|---|---|
| 1 | `047D5D91E52A81` | Mariah Carey | All I Want for Christmas Is You |
| 2 | `04955D91E52A81` | — | — |
| 3 | `04925D91E52A81` | Ariana Grande | Santa Tell Me |
| 4 | `04EA6391E52A81` | Bobby Helms | Jingle Bell Rock |
| 5 | `04E86391E52A81` | Andy Williams | It's the Most Wonderful Time of the Year |
| 6 | `04F16391E52A81` | Dean Martin | Let It Snow! Let It Snow! Let It Snow! |
| 7 | `04F26391E52A81` | Тодор Върбанов | Миг като вечност |
| 8 | `04E76391E52A81` | — | — |
| 9 | `04EB6391E52A81` | — | — |
| 10 | `04915D91E52A81` | — | — |
| 11 | `04965D91E52A81` | — | — |
| 12 | `047C5D91E52A81` | — | — |
| 13 | `04845D91E52A81` | — | — |
| 14 | `04235891E52A81` | — | — |
| 15 | `04245891E52A81` | — | — |
| 16 | `04EB5791E52A81` | — | — |
| 17 | `04F15791E52A81` | — | — |
| 18 | `04845291E52A81` | — | — |
| 19 | `04895291E52A81` | Wham! | Last Christmas |
| 20 | `045C5291E52A81` | Dean Martin | Let It Snow! Let It Snow! Let It Snow! |
| 21 | `04645291E52A81` | Dean Martin | Let It Snow! Let It Snow! Let It Snow! |
| 22 | `04E24B91E52A81` | Dean Martin | Let It Snow! Let It Snow! Let It Snow! |
| 23 | `04E34B91E52A81` | Dean Martin | Let It Snow! Let It Snow! Let It Snow! |
| 24 | `04A84B91E52A81` | Dean Martin | Let It Snow! Let It Snow! Let It Snow! |
| 25 | `04AD4B91E52A81` | Bobby Helms | Jingle Bell Rock |
| 26 | `042F4691E52A81` | Bobby Helms | Jingle Bell Rock |
| 27 | `04354691E52A81` | Bobby Helms | Jingle Bell Rock |
| 28 | `04E84591E52A81` | Bobby Helms | Jingle Bell Rock |
| 29 | `04EF4591E52A81` | Bobby Helms | Jingle Bell Rock |
| 30 | `046C3F91E52A81` | Ariana Grande | Santa Tell Me |
| 31 | `046D3F91E52A81` | Ariana Grande | Santa Tell Me |
| 32 | `04283F91E52A81` | Ariana Grande | Santa Tell Me |
| 33 | `042F3F91E52A81` | Ariana Grande | Santa Tell Me |
| 34 | `048F3991E52A81` | Ariana Grande | Santa Tell Me |
| 35 | `04953991E52A81` | Wham! | Last Christmas |
| 36 | `04483991E52A81` | Wham! | Last Christmas |
| 37 | `044B3991E52A81` | Wham! | Last Christmas |
| 38 | `04AF3391E52A81` | Wham! | Last Christmas |
| 39 | `04B33391E52A81` | Wham! | Last Christmas |
| 40 | `04643391E52A81` | Mariah Carey | All I Want for Christmas Is You |
| 41 | `04693391E52A81` | Mariah Carey | All I Want for Christmas Is You |
| 42 | `047E2E91E52A81` | Mariah Carey | All I Want for Christmas Is You |
| 43 | `04862E91E52A81` | Mariah Carey | All I Want for Christmas Is You |
| 44 | `04392E91E52A81` | Mariah Carey | All I Want for Christmas Is You |
| 45 | `043E2E91E52A81` | Andy Williams | It's the Most Wonderful Time of the Year |
| 46 | `04192991E52A81` | Andy Williams | It's the Most Wonderful Time of the Year |
| 47 | `041E2991E52A81` | Andy Williams | It's the Most Wonderful Time of the Year |
| 48 | `04A6B591E52A81` | *Broken* | *Do not use* |
| 49 | `04B72891E52A81` | Andy Williams | It's the Most Wonderful Time of the Year |
| 50 | `04192391E52A81` | Andy Williams | It's the Most Wonderful Time of the Year |
