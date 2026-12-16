# Hull Incident

Every change to a hull incident is written to the audit table with the user id and a timestamp.
Finance reconciles the hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| created by | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Reinsurance team.
