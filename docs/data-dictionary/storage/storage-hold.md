# Storage Hold

The storage hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the storage hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Finance team.
