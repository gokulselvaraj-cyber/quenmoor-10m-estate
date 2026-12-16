# Nordic Liability Reconciliation

The nordic liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic liability reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
