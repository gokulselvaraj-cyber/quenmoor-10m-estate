# Nordic Marine Exposure

Finance reconciles the nordic marine exposure totals against the ledger at the end of each period.
The nordic marine exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Finance team.
