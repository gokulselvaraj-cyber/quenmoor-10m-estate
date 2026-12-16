# Gulf1Broker Port

Finance reconciles the gulf1broker port totals against the ledger at the end of each period.
The gulf1broker port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| remarks | str | 120 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| container count | int | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
