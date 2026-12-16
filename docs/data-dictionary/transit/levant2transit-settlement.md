# Levant2Transit Settlement

Finance reconciles the levant2transit settlement totals against the ledger at the end of each period.
The levant2transit settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| quantity | int | 9 |
| container count | int | 5 |
| insured name | str | 60 |
| cargo class | code | 4 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Finance team.
