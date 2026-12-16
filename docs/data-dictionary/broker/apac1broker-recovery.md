# Apac1Broker Recovery

Every change to a apac1broker recovery is written to the audit table with the user id and a timestamp.
Every change to a apac1broker recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| effective date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Operations team.
