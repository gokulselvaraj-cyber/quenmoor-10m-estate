# Baltic1Inland Warranty

The baltic1inland warranty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1inland warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| container count | int | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Claims team.
