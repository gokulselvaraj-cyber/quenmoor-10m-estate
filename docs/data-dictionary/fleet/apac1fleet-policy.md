# Apac1Fleet Policy

Finance reconciles the apac1fleet policy totals against the ledger at the end of each period.
The apac1fleet policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Underwriting team.
