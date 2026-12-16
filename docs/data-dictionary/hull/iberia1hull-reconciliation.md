# Iberia1Hull Reconciliation

Every change to a iberia1hull reconciliation is written to the audit table with the user id and a timestamp.
Every change to a iberia1hull reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| insured name | str | 60 |
| priority | int | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| remarks | str | 120 |
| quantity | int | 9 |
| broker ref | str | 14 |

Owner: Operations team.
