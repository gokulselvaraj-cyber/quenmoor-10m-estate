# Emea1Inland Excess

The emea1inland excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1inland excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| container count | int | 5 |
| status code | code | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Finance team.
