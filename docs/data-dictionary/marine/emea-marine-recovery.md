# Emea Marine Recovery

Underwriting authority limits apply to the emea marine recovery; amounts above the limit go to a referral queue.
Finance reconciles the emea marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
