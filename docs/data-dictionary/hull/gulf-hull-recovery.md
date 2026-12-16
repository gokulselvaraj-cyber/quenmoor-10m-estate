# Gulf Hull Recovery

Finance reconciles the gulf hull recovery totals against the ledger at the end of each period.
The gulf hull recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |

Owner: Underwriting team.
