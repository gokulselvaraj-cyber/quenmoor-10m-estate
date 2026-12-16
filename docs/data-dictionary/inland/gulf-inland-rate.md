# Gulf Inland Rate

The gulf inland rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf inland rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Underwriting team.
