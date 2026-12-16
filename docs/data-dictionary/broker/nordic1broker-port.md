# Nordic1Broker Port

Finance reconciles the nordic1broker port totals against the ledger at the end of each period.
The nordic1broker port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| effective date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Finance team.
