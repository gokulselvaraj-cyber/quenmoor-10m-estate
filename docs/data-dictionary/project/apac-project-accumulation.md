# Apac Project Accumulation

Underwriting authority limits apply to the apac project accumulation; amounts above the limit go to a referral queue.
Finance reconciles the apac project accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Operations team.
