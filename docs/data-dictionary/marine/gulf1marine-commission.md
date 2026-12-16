# Gulf1Marine Commission

The gulf1marine commission is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1marine commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| line count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
