# Baltic1Reinsurance Inspection

Finance reconciles the baltic1reinsurance inspection totals against the ledger at the end of each period.
The baltic1reinsurance inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
