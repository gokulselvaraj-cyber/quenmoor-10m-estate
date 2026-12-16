# Iberia1Storage Condition

The iberia1storage condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| gross amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| effective date | date | 8 |
| priority | int | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
