# Iberia Liability Insured

Underwriting authority limits apply to the iberia liability insured; amounts above the limit go to a referral queue.
Every change to a iberia liability insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| quantity | int | 9 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Finance team.
