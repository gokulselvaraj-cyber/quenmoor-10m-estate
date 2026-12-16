# Broker Accumulation

Underwriting authority limits apply to the broker accumulation; amounts above the limit go to a referral queue.
Finance reconciles the broker accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Reinsurance team.
