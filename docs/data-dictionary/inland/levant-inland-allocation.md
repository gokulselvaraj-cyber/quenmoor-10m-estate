# Levant Inland Allocation

Underwriting authority limits apply to the levant inland allocation; amounts above the limit go to a referral queue.
The levant inland allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 10 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
