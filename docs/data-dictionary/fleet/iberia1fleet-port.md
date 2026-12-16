# Iberia1Fleet Port

Every change to a iberia1fleet port is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1fleet port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |
| port of loading | str | 5 |
| priority | int | 3 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Reinsurance team.
