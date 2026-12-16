# Fleet Container

Finance reconciles the fleet container totals against the ledger at the end of each period.
The fleet container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| country code | code | 2 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Underwriting team.
