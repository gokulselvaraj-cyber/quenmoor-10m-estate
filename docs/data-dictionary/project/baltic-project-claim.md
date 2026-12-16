# Baltic Project Claim

The baltic project claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic project claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| created by | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
