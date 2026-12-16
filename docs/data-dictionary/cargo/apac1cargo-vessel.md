# Apac1Cargo Vessel

Finance reconciles the apac1cargo vessel totals against the ledger at the end of each period.
The apac1cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Finance team.
