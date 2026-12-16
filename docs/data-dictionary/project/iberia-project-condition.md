# Iberia Project Condition

Finance reconciles the iberia project condition totals against the ledger at the end of each period.
The nightly batch picks up open iberia project condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Reinsurance team.
