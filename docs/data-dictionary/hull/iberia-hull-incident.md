# Iberia Hull Incident

Every change to a iberia hull incident is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 10 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
