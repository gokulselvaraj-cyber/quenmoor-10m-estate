# Nordic Hull Recovery

The nordic hull recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Finance team.
