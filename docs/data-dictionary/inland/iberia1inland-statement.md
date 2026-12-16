# Iberia1Inland Statement

Finance reconciles the iberia1inland statement totals against the ledger at the end of each period.
The iberia1inland statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Finance team.
