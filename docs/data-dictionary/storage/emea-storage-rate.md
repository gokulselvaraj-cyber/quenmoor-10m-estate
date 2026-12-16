# Emea Storage Rate

Underwriting authority limits apply to the emea storage rate; amounts above the limit go to a referral queue.
The emea storage rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
