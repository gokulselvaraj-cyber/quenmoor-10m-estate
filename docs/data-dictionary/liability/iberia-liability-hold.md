# Iberia Liability Hold

Underwriting authority limits apply to the iberia liability hold; amounts above the limit go to a referral queue.
Every change to a iberia liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| status code | code | 3 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
