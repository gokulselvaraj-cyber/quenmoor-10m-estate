# Amer1Project Salvage

Finance reconciles the amer1project salvage totals against the ledger at the end of each period.
Every change to a amer1project salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Finance team.
