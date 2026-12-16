# Iberia Transit Payment

The iberia transit payment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia transit payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| insured name | str | 60 |
| effective date | date | 8 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Claims team.
