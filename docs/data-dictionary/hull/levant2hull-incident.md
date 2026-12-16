# Levant2Hull Incident

The levant2hull incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Claims team.
