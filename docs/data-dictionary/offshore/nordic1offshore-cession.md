# Nordic1Offshore Cession

Every change to a nordic1offshore cession is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1offshore cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| status code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Operations team.
