# Amer Cargo Certificate

Every change to a amer cargo certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer cargo certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
