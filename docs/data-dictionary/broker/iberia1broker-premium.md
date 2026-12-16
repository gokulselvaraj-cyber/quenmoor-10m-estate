# Iberia1Broker Premium

Finance reconciles the iberia1broker premium totals against the ledger at the end of each period.
Every change to a iberia1broker premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| status code | code | 3 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
