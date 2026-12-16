# Cargo Recovery

Finance reconciles the cargo recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the cargo recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| status code | code | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Claims team.
