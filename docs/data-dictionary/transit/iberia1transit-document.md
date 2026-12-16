# Iberia1Transit Document

The iberia1transit document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1transit document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| quantity | int | 9 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |

Owner: Finance team.
