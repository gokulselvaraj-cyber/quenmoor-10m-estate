# Iberia1Liability Reconciliation

Every change to a iberia1liability reconciliation is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1liability reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Operations team.
