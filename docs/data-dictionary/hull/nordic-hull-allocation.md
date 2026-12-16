# Nordic Hull Allocation

The nordic hull allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic hull allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
