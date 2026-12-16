# Iberia Cargo Insured

Underwriting authority limits apply to the iberia cargo insured; amounts above the limit go to a referral queue.
Every change to a iberia cargo insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Finance team.
