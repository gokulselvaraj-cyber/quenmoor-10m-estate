# Baltic1Hull Recovery

Finance reconciles the baltic1hull recovery totals against the ledger at the end of each period.
The baltic1hull recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Finance team.
