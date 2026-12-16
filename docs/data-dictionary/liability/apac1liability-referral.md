# Apac1Liability Referral

Underwriting authority limits apply to the apac1liability referral; amounts above the limit go to a referral queue.
Finance reconciles the apac1liability referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| container count | int | 5 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Operations team.
