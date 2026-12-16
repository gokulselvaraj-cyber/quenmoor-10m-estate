# Amer Liability Inspection

Finance reconciles the amer liability inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer liability inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
