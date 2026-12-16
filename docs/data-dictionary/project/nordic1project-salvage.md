# Nordic1Project Salvage

Finance reconciles the nordic1project salvage totals against the ledger at the end of each period.
Every change to a nordic1project salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| currency code | code | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| created by | str | 12 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.
