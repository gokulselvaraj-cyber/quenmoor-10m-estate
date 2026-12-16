# Amer1Offshore Inspection

Finance reconciles the amer1offshore inspection totals against the ledger at the end of each period.
The amer1offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| currency code | code | 3 |
| container count | int | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Claims team.
