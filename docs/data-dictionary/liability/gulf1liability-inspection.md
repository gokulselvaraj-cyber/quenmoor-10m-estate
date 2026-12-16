# Gulf1Liability Inspection

Underwriting authority limits apply to the gulf1liability inspection; amounts above the limit go to a referral queue.
The gulf1liability inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Finance team.
