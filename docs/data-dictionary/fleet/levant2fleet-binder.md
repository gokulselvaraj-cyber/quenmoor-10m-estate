# Levant2Fleet Binder

The levant2fleet binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2fleet binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |
| effective date | date | 8 |
| created by | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Finance team.
