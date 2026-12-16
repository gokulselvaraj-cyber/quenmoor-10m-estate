# Broker Route

Finance reconciles the broker route totals against the ledger at the end of each period.
Every change to a broker route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| settlement date | date | 8 |
| contact email | str | 80 |
| expiry date | date | 8 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| priority | int | 3 |
| created ts | ts | 26 |
| net amount | dec | 15 |

Owner: Claims team.
