# Nordic Cargo Audit

Finance reconciles the nordic cargo audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic cargo audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| effective date | date | 8 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
