# Emea Storage Port

Every change to a emea storage port is written to the audit table with the user id and a timestamp.
Every change to a emea storage port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| priority | int | 3 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
