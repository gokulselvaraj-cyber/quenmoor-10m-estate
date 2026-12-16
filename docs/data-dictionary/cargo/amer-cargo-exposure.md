# Amer Cargo Exposure

Finance reconciles the amer cargo exposure totals against the ledger at the end of each period.
The amer cargo exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Finance team.
