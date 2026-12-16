# Inland Policy

Finance reconciles the inland policy totals against the ledger at the end of each period.
The inland policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
