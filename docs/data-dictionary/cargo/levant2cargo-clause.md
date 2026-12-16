# Levant2Cargo Clause

The levant2cargo clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2cargo clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
