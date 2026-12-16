# Emea1Storage Condition

Finance reconciles the emea1storage condition totals against the ledger at the end of each period.
Every change to a emea1storage condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| expiry date | date | 8 |
| container count | int | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
