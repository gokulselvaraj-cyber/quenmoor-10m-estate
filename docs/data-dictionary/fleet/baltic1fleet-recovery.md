# Baltic1Fleet Recovery

Finance reconciles the baltic1fleet recovery totals against the ledger at the end of each period.
Every change to a baltic1fleet recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
