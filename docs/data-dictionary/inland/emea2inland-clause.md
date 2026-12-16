# Emea2Inland Clause

The emea2inland clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2inland clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 10 |
| vessel name | str | 40 |
| country code | code | 2 |
| currency code | code | 3 |
| created ts | ts | 26 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
