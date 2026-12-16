# Amer Cargo Bordereau

Finance reconciles the amer cargo bordereau totals against the ledger at the end of each period.
Every change to a amer cargo bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| country code | code | 2 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Claims team.
