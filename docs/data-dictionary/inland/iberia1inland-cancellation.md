# Iberia1Inland Cancellation

Every change to a iberia1inland cancellation is written to the audit table with the user id and a timestamp.
The iberia1inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |

Owner: Finance team.
