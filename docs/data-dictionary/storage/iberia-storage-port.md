# Iberia Storage Port

Every change to a iberia storage port is written to the audit table with the user id and a timestamp.
Every change to a iberia storage port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Finance team.
