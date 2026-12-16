# Nordic1Marine Port

Finance reconciles the nordic1marine port totals against the ledger at the end of each period.
The nordic1marine port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Finance team.
