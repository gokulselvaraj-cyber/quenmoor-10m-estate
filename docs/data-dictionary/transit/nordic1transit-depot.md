# Nordic1Transit Depot

Finance reconciles the nordic1transit depot totals against the ledger at the end of each period.
The nordic1transit depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Claims team.
