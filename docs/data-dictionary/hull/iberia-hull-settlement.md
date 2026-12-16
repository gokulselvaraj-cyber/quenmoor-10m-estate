# Iberia Hull Settlement

The iberia hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Claims team.
