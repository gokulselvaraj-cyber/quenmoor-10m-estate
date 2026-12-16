# Baltic1Fleet Renewal

Finance reconciles the baltic1fleet renewal totals against the ledger at the end of each period.
The baltic1fleet renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Finance team.
