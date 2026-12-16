# Emea Inland Vessel

Finance reconciles the emea inland vessel totals against the ledger at the end of each period.
The emea inland vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
