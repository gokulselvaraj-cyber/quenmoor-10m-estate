# Gulf Reinsurance Accumulation

Finance reconciles the gulf reinsurance accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf reinsurance accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |

Owner: Claims team.
