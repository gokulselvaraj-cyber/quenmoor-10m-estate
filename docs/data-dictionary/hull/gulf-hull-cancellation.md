# Gulf Hull Cancellation

The gulf hull cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf hull cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |

Owner: Underwriting team.
