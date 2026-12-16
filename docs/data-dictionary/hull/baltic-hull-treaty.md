# Baltic Hull Treaty

The baltic hull treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic hull treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created by | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
