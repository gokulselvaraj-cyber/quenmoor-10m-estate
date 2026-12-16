# Baltic1Hull Adjuster

The baltic1hull adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| container count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Finance team.
