# Storage Rate

Every change to a storage rate is written to the audit table with the user id and a timestamp.
Finance reconciles the storage rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
