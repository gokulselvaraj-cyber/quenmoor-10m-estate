# Cargo Ledger

Every change to a cargo ledger is written to the audit table with the user id and a timestamp.
The cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| status code | code | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| settlement date | date | 8 |

Owner: Operations team.
