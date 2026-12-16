# Gulf1Project Reconciliation

The gulf1project reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1project reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 10 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Claims team.
