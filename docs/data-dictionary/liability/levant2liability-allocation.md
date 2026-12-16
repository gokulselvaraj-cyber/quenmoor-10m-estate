# Levant2Liability Allocation

Underwriting authority limits apply to the levant2liability allocation; amounts above the limit go to a referral queue.
The levant2liability allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Finance team.
