# Cargo Accumulation

The cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the cargo accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| settlement date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Claims team.
