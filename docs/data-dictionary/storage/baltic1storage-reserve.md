# Baltic1Storage Reserve

The baltic1storage reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1storage reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Operations team.
