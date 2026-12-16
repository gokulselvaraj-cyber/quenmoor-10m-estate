# Baltic1Storage Condition

The baltic1storage condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| country code | code | 2 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
