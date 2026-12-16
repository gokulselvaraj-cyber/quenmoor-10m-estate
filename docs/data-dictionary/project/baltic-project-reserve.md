# Baltic Project Reserve

The baltic project reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic project reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.
