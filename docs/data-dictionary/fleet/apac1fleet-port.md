# Apac1Fleet Port

Every change to a apac1fleet port is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1fleet port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| created by | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| vessel name | str | 40 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Underwriting team.
