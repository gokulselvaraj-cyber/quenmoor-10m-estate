# Nordic1Storage Excess

The nordic1storage excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1storage excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Finance team.
