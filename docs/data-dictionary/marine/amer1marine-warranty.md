# Amer1Marine Warranty

Finance reconciles the amer1marine warranty totals against the ledger at the end of each period.
Every change to a amer1marine warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Operations team.
