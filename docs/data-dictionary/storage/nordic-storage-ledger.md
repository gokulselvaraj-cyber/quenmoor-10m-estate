# Nordic Storage Ledger

The nordic storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic storage ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| container count | int | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| peril code | code | 4 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
