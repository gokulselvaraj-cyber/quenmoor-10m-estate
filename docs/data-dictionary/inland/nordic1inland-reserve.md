# Nordic1Inland Reserve

The nordic1inland reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1inland reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
