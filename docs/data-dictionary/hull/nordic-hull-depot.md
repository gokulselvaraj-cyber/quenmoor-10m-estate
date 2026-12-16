# Nordic Hull Depot

Finance reconciles the nordic hull depot totals against the ledger at the end of each period.
The nordic hull depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Operations team.
