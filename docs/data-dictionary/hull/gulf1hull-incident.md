# Gulf1Hull Incident

The gulf1hull incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| insured name | str | 60 |
| priority | int | 3 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Claims team.
