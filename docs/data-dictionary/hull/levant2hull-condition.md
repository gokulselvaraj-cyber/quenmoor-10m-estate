# Levant2Hull Condition

Finance reconciles the levant2hull condition totals against the ledger at the end of each period.
The levant2hull condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Reinsurance team.
