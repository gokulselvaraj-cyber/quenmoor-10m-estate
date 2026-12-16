# Apac1Inland Clause

Underwriting authority limits apply to the apac1inland clause; amounts above the limit go to a referral queue.
Finance reconciles the apac1inland clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| priority | int | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Underwriting team.
