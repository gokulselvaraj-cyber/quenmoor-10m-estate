# Iberia Cargo Accumulation

Finance reconciles the iberia cargo accumulation totals against the ledger at the end of each period.
The iberia cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Reinsurance team.
