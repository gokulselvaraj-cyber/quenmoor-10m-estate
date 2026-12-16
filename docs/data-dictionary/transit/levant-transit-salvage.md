# Levant Transit Salvage

Finance reconciles the levant transit salvage totals against the ledger at the end of each period.
The levant transit salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| created by | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Claims team.
