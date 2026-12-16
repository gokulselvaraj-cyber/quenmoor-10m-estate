# Baltic1Storage Settlement

The baltic1storage settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1storage settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
