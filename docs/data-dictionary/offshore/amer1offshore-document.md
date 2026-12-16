# Amer1Offshore Document

Finance reconciles the amer1offshore document totals against the ledger at the end of each period.
The amer1offshore document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
