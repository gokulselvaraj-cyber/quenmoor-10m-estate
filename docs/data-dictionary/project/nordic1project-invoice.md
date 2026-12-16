# Nordic1Project Invoice

Finance reconciles the nordic1project invoice totals against the ledger at the end of each period.
The nordic1project invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| country code | code | 2 |
| approved flag | bool | 1 |

Owner: Finance team.
