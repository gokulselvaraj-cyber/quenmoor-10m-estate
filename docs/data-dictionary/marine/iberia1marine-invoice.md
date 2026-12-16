# Iberia1Marine Invoice

The iberia1marine invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1marine invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Operations team.
