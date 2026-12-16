# Nordic Fleet Carrier

Finance reconciles the nordic fleet carrier totals against the ledger at the end of each period.
The nordic fleet carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| status code | code | 3 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Finance team.
