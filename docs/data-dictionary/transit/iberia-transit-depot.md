# Iberia Transit Depot

Finance reconciles the iberia transit depot totals against the ledger at the end of each period.
Every change to a iberia transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| container count | int | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Operations team.
