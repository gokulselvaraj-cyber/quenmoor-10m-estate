# Nordic Cargo Limit

Finance reconciles the nordic cargo limit totals against the ledger at the end of each period.
Every change to a nordic cargo limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| settlement date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |

Owner: Finance team.
