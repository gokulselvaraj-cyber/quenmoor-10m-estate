# Emea2Cargo Lineslip

Finance reconciles the emea2cargo lineslip totals against the ledger at the end of each period.
The emea2cargo lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
