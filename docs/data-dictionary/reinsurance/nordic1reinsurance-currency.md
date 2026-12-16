# Nordic1Reinsurance Currency

Finance reconciles the nordic1reinsurance currency totals against the ledger at the end of each period.
Every change to a nordic1reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
