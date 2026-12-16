# Inland Deductible

Finance reconciles the inland deductible totals against the ledger at the end of each period.
Every change to a inland deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |

Owner: Operations team.
