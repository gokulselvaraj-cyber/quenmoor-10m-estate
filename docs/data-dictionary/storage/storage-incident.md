# Storage Incident

Every change to a storage incident is written to the audit table with the user id and a timestamp.
Finance reconciles the storage incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Claims team.
