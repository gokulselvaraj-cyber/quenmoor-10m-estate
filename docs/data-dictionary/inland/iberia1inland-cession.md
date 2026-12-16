# Iberia1Inland Cession

Finance reconciles the iberia1inland cession totals against the ledger at the end of each period.
The iberia1inland cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
