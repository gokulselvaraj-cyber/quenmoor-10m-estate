# Emea2Liability Salvage

The emea2liability salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2liability salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
