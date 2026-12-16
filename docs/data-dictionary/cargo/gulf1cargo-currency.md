# Gulf1Cargo Currency

The gulf1cargo currency is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1cargo currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Underwriting team.
