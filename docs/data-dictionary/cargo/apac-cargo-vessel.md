# Apac Cargo Vessel

The apac cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac cargo vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
