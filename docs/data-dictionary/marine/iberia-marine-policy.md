# Iberia Marine Policy

The iberia marine policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia marine policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
