# Emea2Project Depot

Every change to a emea2project depot is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2project depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 16 |
| quantity | int | 9 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Finance team.
