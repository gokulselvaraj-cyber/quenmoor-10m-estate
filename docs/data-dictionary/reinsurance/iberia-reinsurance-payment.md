# Iberia Reinsurance Payment

Finance reconciles the iberia reinsurance payment totals against the ledger at the end of each period.
Every change to a iberia reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |

Owner: Claims team.
