# Levant2Cargo Reserve

Finance reconciles the levant2cargo reserve totals against the ledger at the end of each period.
The levant2cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| priority | int | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
