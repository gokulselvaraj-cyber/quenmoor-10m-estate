# Apac Offshore Rate

Underwriting authority limits apply to the apac offshore rate; amounts above the limit go to a referral queue.
The apac offshore rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Operations team.
