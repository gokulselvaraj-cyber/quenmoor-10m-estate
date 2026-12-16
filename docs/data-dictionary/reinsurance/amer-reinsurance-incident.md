# Amer Reinsurance Incident

Finance reconciles the amer reinsurance incident totals against the ledger at the end of each period.
Every change to a amer reinsurance incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Operations team.
