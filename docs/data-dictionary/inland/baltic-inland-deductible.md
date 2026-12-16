# Baltic Inland Deductible

Finance reconciles the baltic inland deductible totals against the ledger at the end of each period.
The baltic inland deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| priority | int | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Claims team.
