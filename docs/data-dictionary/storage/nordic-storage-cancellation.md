# Nordic Storage Cancellation

Every change to a nordic storage cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic storage cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| quantity | int | 9 |
| broker ref | str | 14 |
| remarks | str | 120 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Reinsurance team.
