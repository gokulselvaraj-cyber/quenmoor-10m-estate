# Levant Storage Cancellation

The levant storage cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant storage cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| created by | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Finance team.
