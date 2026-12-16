# Levant Cargo Accumulation

Finance reconciles the levant cargo accumulation totals against the ledger at the end of each period.
The levant cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| peril code | code | 4 |
| insured name | str | 60 |
| vessel name | str | 40 |
| created by | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
