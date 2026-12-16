# Iberia1Marine Reconciliation

Every change to a iberia1marine reconciliation is written to the audit table with the user id and a timestamp.
Every change to a iberia1marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| line count | int | 5 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Reinsurance team.
