# Levant Liability Binder

The levant liability binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant liability binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
