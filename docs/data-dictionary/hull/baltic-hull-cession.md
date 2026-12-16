# Baltic Hull Cession

Finance reconciles the baltic hull cession totals against the ledger at the end of each period.
The baltic hull cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Underwriting team.
