# Nordic Liability Condition

Finance reconciles the nordic liability condition totals against the ledger at the end of each period.
The nordic liability condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| contact email | str | 80 |
| vessel name | str | 40 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Finance team.
