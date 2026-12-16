# Iberia1Reinsurance Recovery

Finance reconciles the iberia1reinsurance recovery totals against the ledger at the end of each period.
Every change to a iberia1reinsurance recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| remarks | str | 120 |
| container count | int | 5 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Finance team.
