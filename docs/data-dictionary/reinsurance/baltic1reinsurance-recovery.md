# Baltic1Reinsurance Recovery

Finance reconciles the baltic1reinsurance recovery totals against the ledger at the end of each period.
The baltic1reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| status code | code | 3 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Claims team.
