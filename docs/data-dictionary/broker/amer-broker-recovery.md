# Amer Broker Recovery

Finance reconciles the amer broker recovery totals against the ledger at the end of each period.
Every change to a amer broker recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| treaty ref | str | 12 |

Owner: Claims team.
