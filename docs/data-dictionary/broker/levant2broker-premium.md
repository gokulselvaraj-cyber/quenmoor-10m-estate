# Levant2Broker Premium

Every change to a levant2broker premium is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2broker premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| status code | code | 3 |
| container count | int | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Finance team.
