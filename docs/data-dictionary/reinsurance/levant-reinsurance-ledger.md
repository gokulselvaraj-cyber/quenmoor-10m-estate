# Levant Reinsurance Ledger

Finance reconciles the levant reinsurance ledger totals against the ledger at the end of each period.
The levant reinsurance ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| peril code | code | 4 |
| status code | code | 3 |
| net amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Finance team.
