# Iberia1Fleet Bordereau

Finance reconciles the iberia1fleet bordereau totals against the ledger at the end of each period.
Every change to a iberia1fleet bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Finance team.
