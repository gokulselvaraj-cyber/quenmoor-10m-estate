# Amer1Broker Port

The amer1broker port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1broker port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Finance team.
