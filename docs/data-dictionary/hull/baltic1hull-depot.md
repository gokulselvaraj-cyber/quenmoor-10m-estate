# Baltic1Hull Depot

The baltic1hull depot is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| created by | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Finance team.
