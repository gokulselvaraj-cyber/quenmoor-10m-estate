# Baltic1Marine Policy

The baltic1marine policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1marine policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Finance team.
