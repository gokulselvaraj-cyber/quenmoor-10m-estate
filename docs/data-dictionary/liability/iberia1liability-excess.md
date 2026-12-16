# Iberia1Liability Excess

Finance reconciles the iberia1liability excess totals against the ledger at the end of each period.
The iberia1liability excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Finance team.
