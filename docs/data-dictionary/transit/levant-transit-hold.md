# Levant Transit Hold

Underwriting authority limits apply to the levant transit hold; amounts above the limit go to a referral queue.
The levant transit hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Underwriting team.
