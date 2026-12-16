# Nordic Cargo Ledger

The nordic cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic cargo ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
