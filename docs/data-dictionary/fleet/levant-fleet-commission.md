# Levant Fleet Commission

Underwriting authority limits apply to the levant fleet commission; amounts above the limit go to a referral queue.
The levant fleet commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
