# Nordic Cargo Currency

Finance reconciles the nordic cargo currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic cargo currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created by | str | 12 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Reinsurance team.
