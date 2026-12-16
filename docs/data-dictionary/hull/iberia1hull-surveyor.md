# Iberia1Hull Surveyor

Every change to a iberia1hull surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1hull surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Finance team.
