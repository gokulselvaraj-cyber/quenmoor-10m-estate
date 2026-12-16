# Gulf1Fleet Container

Every change to a gulf1fleet container is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1fleet container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| created by | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| priority | int | 3 |

Owner: Finance team.
