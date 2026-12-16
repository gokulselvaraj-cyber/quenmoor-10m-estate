# Nordic Project Binder

Finance reconciles the nordic project binder totals against the ledger at the end of each period.
Every change to a nordic project binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| priority | int | 3 |
| vessel name | str | 40 |
| status code | code | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Operations team.
