# Levant Storage Rate

Finance reconciles the levant storage rate totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant storage rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| priority | int | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Underwriting team.
