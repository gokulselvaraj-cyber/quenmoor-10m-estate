# Amer1Fleet Limit

Finance reconciles the amer1fleet limit totals against the ledger at the end of each period.
The amer1fleet limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
