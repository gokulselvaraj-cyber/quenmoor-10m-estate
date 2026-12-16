# Levant Reinsurance Container

Underwriting authority limits apply to the levant reinsurance container; amounts above the limit go to a referral queue.
Finance reconciles the levant reinsurance container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| created by | str | 12 |

Owner: Reinsurance team.
