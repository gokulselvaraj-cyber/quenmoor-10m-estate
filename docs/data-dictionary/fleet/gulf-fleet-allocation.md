# Gulf Fleet Allocation

Every change to a gulf fleet allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf fleet allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Finance team.
