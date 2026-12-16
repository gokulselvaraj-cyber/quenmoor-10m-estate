# Amer Offshore Bordereau

Finance reconciles the amer offshore bordereau totals against the ledger at the end of each period.
The amer offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
