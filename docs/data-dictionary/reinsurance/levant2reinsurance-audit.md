# Levant2Reinsurance Audit

Finance reconciles the levant2reinsurance audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2reinsurance audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
