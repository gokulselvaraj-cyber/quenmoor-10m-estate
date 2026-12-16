# Iberia1Hull Incident

Every change to a iberia1hull incident is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| priority | int | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Claims team.
