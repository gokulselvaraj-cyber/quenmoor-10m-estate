# Emea Liability Warranty

Finance reconciles the emea liability warranty totals against the ledger at the end of each period.
The emea liability warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Claims team.
