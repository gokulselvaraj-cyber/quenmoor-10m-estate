# Apac Offshore Excess

Finance reconciles the apac offshore excess totals against the ledger at the end of each period.
The apac offshore excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Finance team.
