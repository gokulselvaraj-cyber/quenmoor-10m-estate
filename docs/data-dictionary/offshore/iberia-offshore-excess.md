# Iberia Offshore Excess

Finance reconciles the iberia offshore excess totals against the ledger at the end of each period.
The iberia offshore excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Finance team.
