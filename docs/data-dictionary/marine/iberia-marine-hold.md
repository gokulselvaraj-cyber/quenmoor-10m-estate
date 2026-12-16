# Iberia Marine Hold

Underwriting authority limits apply to the iberia marine hold; amounts above the limit go to a referral queue.
Every change to a iberia marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| priority | int | 3 |
| peril code | code | 4 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Finance team.
