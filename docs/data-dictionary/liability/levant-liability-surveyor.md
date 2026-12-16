# Levant Liability Surveyor

Finance reconciles the levant liability surveyor totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant liability surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Operations team.
