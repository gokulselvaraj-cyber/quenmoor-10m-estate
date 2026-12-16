# Nordic1Fleet Cancellation

Finance reconciles the nordic1fleet cancellation totals against the ledger at the end of each period.
Every change to a nordic1fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| net amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Operations team.
