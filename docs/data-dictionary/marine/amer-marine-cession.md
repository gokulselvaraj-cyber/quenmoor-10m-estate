# Amer Marine Cession

Underwriting authority limits apply to the amer marine cession; amounts above the limit go to a referral queue.
Every change to a amer marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| quantity | int | 9 |
| currency code | code | 3 |
| country code | code | 2 |
| net amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |

Owner: Finance team.
