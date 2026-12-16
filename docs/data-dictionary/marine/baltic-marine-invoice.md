# Baltic Marine Invoice

The baltic marine invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic marine invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Reinsurance team.
