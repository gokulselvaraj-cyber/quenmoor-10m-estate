# Iberia Marine Depot

The iberia marine depot is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia marine depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Claims team.
