# Nordic Fleet Warranty

Finance reconciles the nordic fleet warranty totals against the ledger at the end of each period.
Every change to a nordic fleet warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Operations team.
