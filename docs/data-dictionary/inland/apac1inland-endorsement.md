# Apac1Inland Endorsement

Underwriting authority limits apply to the apac1inland endorsement; amounts above the limit go to a referral queue.
Every change to a apac1inland endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Operations team.
